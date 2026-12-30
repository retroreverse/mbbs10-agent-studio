"""Core Universal Zero-IP 2-Stage Token-Matrix + Humanization Codec (`byo_replay.codec`).

Supports:
  - Stage 1 (`*.tmpatch`): Plaintext pure-ASCII token-coordinate patch with
    0 encryption, 0 hidden bits, 0 raw string literals, 0 arbitrary numbers,
    0 human identifiers, and 0 comments.
  - Stage 2a: Automatic binary debug-symbol (TD16) + header pass.
  - Stage 2b (`*.sym` + `*.cmt`): Clean-room identifier-scoped rename map and
    line-anchored pure-comment map (0 lines of C code).
  - Binary formats: 16-bit NE DLL/EXE, 16-bit DOS MZ (raw or PKLITE 1.15
    packed, with optional Borland TD16 FB52 tail), Win32 PE32, and flat images.
"""
from __future__ import annotations

import hashlib
import math
import re
import string
import struct
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Set, Tuple

from . import __version__
from .pklite import is_pklite115, unpack_pklite115
from .td16 import build_stage2a_sym_map, has_borland_td16, parse_borland_td16

# ---------------------------------------------------------------------------
# Strict Closed-Vocabulary C-Syntax Glue Sets
# ---------------------------------------------------------------------------

GLUE_OPS: Set[str] = {
    "{", "}", "(", ")", "[", "]", ";", ",", ".", "->", "::", "?", ":", "...",
    "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=",
    "+", "-", "*", "/", "%", "&", "|", "^", "~", "!",
    "<", ">", "<=", ">=", "==", "!=", "&&", "||", "++", "--", "<<", ">>",
}

GLUE_TYPES: Set[str] = {
    "int", "char", "short", "long", "unsigned", "signed", "void",
    "float", "double", "bool", "true", "false",
    "far", "near", "huge", "_seg", "register", "static", "extern", "const",
    "volatile", "struct", "union", "enum", "sizeof", "typedef", "auto",
    "class", "public", "private", "protected", "virtual", "new", "delete",
    "this", "operator", "friend", "namespace", "using", "template", "typename",
    "const_cast", "static_cast", "reinterpret_cast", "dynamic_cast",
    "interrupt", "cdecl", "pascal",
    "__declspec", "dllexport", "dllimport", "noinline", "naked", "noreturn",
    "__stdcall", "__cdecl", "__fastcall", "__forceinline", "__inline", "inline",
    "__int8", "__int16", "__int32", "__int64", "__asm",
    "__export", "__import", "_export", "_stdcall", "_cdecl", "_fastcall",
}

GLUE_CTRL: Set[str] = {
    "if", "else", "for", "while", "do", "switch", "case", "default",
    "break", "continue", "return", "goto", "try", "catch", "throw",
}

GLUE_ALL: Set[str] = GLUE_OPS | GLUE_TYPES | GLUE_CTRL

_INT_FMTS = {"dec", "hex", "char", "long", "ulong"}
VALID_FMTS = _INT_FMTS | {"flt"}
_IMM_STRUCTS = {
    "u8": struct.Struct("<B"),
    "i8": struct.Struct("<b"),
    "u16": struct.Struct("<H"),
    "i16": struct.Struct("<h"),
    "u32": struct.Struct("<I"),
    "i32": struct.Struct("<i"),
    "u64": struct.Struct("<Q"),
    "i64": struct.Struct("<q"),
    "f32": struct.Struct("<f"),
    "f64": struct.Struct("<d"),
}
VALID_IMM_TYPES = set(_IMM_STRUCTS)
_FLOAT_IMM_TYPES = {"f32", "f64"}
_NEW_IMM_TYPES = _FLOAT_IMM_TYPES | {"u64", "i64"}

_MAX_STRING_CHUNKS = 8
_MAX_CHUNKED_BYTES = 512
_TRAILING_SINGLE_BYTES = b"\x00\n" + string.punctuation.encode("ascii")
_STRING_CHUNK_RE = re.compile(r"([0-9a-f]+):([0-9]+)")
_FLOAT_TOKEN_RE = re.compile(r"[0-9]+(?:\.[0-9]*(?:[eE][+-]?[0-9]+)?|[eE][+-]?[0-9]+)[fF]?")

_IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
_WORD_RE = re.compile(r"^[A-Za-z0-9_]+$")
_NL_MARKER_PREFIX = "\x00NL:"

# Closed grammar for preprocessor glue. The only pack value is byte alignment.
_NEW_PP_PATTERNS = (
    re.compile(r"#pragma +inline_depth *\( *[012]? *\)"),
    re.compile(r"#pragma +loop *\( *no_vector *\)"),
    re.compile(r"#pragma +(?:startup|exit) +[A-Za-z_][A-Za-z0-9_]*"),
)
_SAFE_PP_PATTERNS = (
    re.compile(r'^#include\s+<[A-Za-z0-9_./\\-]+>$'),
    re.compile(r'^#include\s+"[A-Za-z0-9_./\\-]+"$'),
    re.compile(r"^#(?:ifndef|ifdef|define|undef)\s+[A-Za-z_][A-Za-z0-9_]*$"),
    re.compile(r"^#endif$"),
    re.compile(r"#pragma +pack *\( *(?:push *, *[1248]|pop) *\)"),
    re.compile(r'#pragma +optimize *\( *"[sgtyp]*" *, *(?:on|off) *\)'),
    re.compile(r"#pragma +auto_inline *\( *(?:on|off) *\)"),
    re.compile(r"#pragma +function *\( *[A-Za-z_][A-Za-z0-9_ ,]* *\)"),
    re.compile(r"#pragma +intrinsic *\( *[A-Za-z_][A-Za-z0-9_ ,]* *\)"),
    re.compile(r"#pragma +option +-[A-Za-z0-9_.+-]+"),
    re.compile(r"#pragma +argsused"),
) + _NEW_PP_PATTERNS

_SLOT_FORMATS = {
    "v": ("v", 1023),
    "fn": ("fn_", 4095),
    "st": ("s", 1023),
    "fld": ("f", 4095),
    "lbl": ("L", 1023),
}
_DECIMAL_SLOT_RE = re.compile(r"(?:v|fn|st|fld|lbl):[0-9]+")
_GLOBAL_SLOT_RE = re.compile(r"[0-9a-f]{4,8}")


def slot_ident(op: str) -> Optional[str]:
    """Resolve a generic slot op shared by the decoder and auditor."""
    kind, _, value = op.partition(":")
    if kind == "glb" and _GLOBAL_SLOT_RE.fullmatch(value):
        return f"g_{value}"
    if _DECIMAL_SLOT_RE.fullmatch(op):
        prefix, limit = _SLOT_FORMATS[kind]
        digits = value.lstrip("0") or "0"
        if len(digits) <= 4 and int(digits) <= limit:
            return f"{prefix}{digits}"
    return None


def is_safe_pp_directive(directive: str, pp_allowed: Optional[Set[str]] = None) -> bool:
    """Validate that a `pp:` directive is strictly whitelisted and carries no IP/literals."""
    if pp_allowed is not None:
        return directive in pp_allowed
    if ".." in directive:
        return False
    return any(p.fullmatch(directive) for p in _SAFE_PP_PATTERNS)


# ---------------------------------------------------------------------------
# Exceptions
# ---------------------------------------------------------------------------


class CodecError(Exception):
    """Base error for BYO Replay codec."""


class TokenDriftError(CodecError):
    """Raised when binary SHA-256 or Ghidra's canonical token stream SHA-256 drifts."""


class UnencodableTokenError(CodecError):
    """Raised when a target token cannot be encoded under strict Zero-IP rules."""


# ---------------------------------------------------------------------------
# Canonical C Tokenizer & String/Numeric Utilities
# ---------------------------------------------------------------------------

_C_TOKEN_RE = re.compile(
    r"""
    (?P<comment> /\*[\s\S]*?\*/ | //[^\n]* )
    | (?P<string> "(?:\\.|[^"\\])*" )
    | (?P<char>   '(?:\\.|[^'\\])*' )
    | (?P<hex>    0[xX][0-9a-fA-F]+[uUlL]* )
    | (?P<num>    [0-9]+(?:\.[0-9]*)?(?:[eE][+-]?[0-9]+)?[uUlLfF]* )
    | (?P<ident>  [A-Za-z_][A-Za-z0-9_]* )
    | (?P<op>     <<=|>>=|\.\.\.|->|::|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\|
                |\+=|-=|\*=|/=|%=|&=|\|=|\^=
                |[{}()\[\];,.\?:=+\-*/%&|^~!<>] )
    | (?P<ws>     \s+ )
    """,
    re.VERBOSE,
)

_C_LEX_WITH_PP_RE = re.compile(
    r"""
      (?P<comment> /\*[\s\S]*?\*/ | //[^\n]* )
    | (?P<pp>      ^[ \t]*\#[^\n]* )
    | (?P<string>  "(?:\\.|[^"\\])*" )
    | (?P<char>    '(?:\\.|[^'\\])*' )
    | (?P<hex>     0[xX][0-9a-fA-F]+[uUlL]* )
    | (?P<num>     [0-9]+(?:\.[0-9]*)?(?:[eE][+-]?[0-9]+)?[uUlLfF]* )
    | (?P<ident>   [A-Za-z_][A-Za-z0-9_]* )
    | (?P<op>      <<=|>>=|\.\.\.|->|::|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\|
                  |\+=|-=|\*=|/=|%=|&=|\|=|\^=
                  |[{}()\[\];,.\?:=+\-*/%&|^~!<>] )
    | (?P<nl>      \r?\n )
    | (?P<ws>      [ \t\f\v]+ )
    """,
    re.VERBOSE | re.MULTILINE,
)


def tokenize_c(src: str) -> List[str]:
    """Deterministic canonical C tokenizer returning a flat token list."""
    tokens: List[str] = []
    pos = 0
    n = len(src)
    while pos < n:
        m = _C_TOKEN_RE.match(src, pos)
        if not m:
            raise CodecError(f"Unexpected character {src[pos]!r} at offset {pos} in C source")
        pos = m.end()
        if m.lastgroup in ("ws", "comment"):
            continue
        tokens.append(m.group(0))
    return tokens


def tokens_sha256(tokens: Sequence[str], prefix_hex: int = 16) -> str:
    """Return lowercase hex SHA-256 prefix (default 8 bytes = 16 hex chars)."""
    h = hashlib.sha256()
    h.update("\0".join(tokens).encode("utf-8"))
    return h.hexdigest()[:prefix_hex]


def escape_c_string_bytes(raw: bytes, split_width: Optional[int] = 120) -> str:
    """Escape raw bytes into a valid C string literal (optionally splitting long lines)."""
    parts: List[str] = []
    cur: List[str] = []
    cur_len = 0
    for idx, byte in enumerate(raw):
        if byte == 10:
            esc = "\\n"
        elif byte == 13:
            esc = "\\r"
        elif byte == 9:
            esc = "\\t"
        elif byte == 8:
            esc = "\\b"
        elif byte == 12:
            esc = "\\f"
        elif byte == 7:
            esc = "\\a"
        elif byte == 11:
            esc = "\\v"
        elif byte == 92:
            esc = "\\\\"
        elif byte == 34:
            esc = '\\"'
        elif byte == 0:
            nxt = raw[idx + 1] if idx + 1 < len(raw) else None
            esc = "\\000" if (nxt is not None and ord("0") <= nxt <= ord("7")) else "\\0"
        elif 32 <= byte <= 126:
            esc = chr(byte)
        else:
            nxt = raw[idx + 1] if idx + 1 < len(raw) else None
            if nxt is not None and chr(nxt) in "0123456789abcdefABCDEF":
                esc = f"\\{byte:03o}"
            else:
                esc = f"\\x{byte:02x}"
        if split_width is not None and cur_len + len(esc) > split_width:
            parts.append('"' + "".join(cur) + '"')
            cur = []
            cur_len = 0
        cur.append(esc)
        cur_len += len(esc)
    parts.append('"' + "".join(cur) + '"')
    return " ".join(parts)


def unescape_c_string_literal(lit: str) -> bytes:
    """Unescape a C string literal into raw bytes."""
    s = lit[1:-1]
    out = bytearray()
    i = 0
    while i < len(s):
        if s[i] == "\\":
            i += 1
            c = s[i]
            esc = {
                "n": 10, "r": 13, "t": 9, "\\": 92, '"': 34, "'": 39,
                "b": 8, "f": 12, "a": 7, "v": 11,
            }
            if c in esc:
                out.append(esc[c])
                i += 1
            elif c == "x":
                i += 1
                hx = ""
                while i < len(s) and len(hx) < 2 and s[i] in "0123456789abcdefABCDEF":
                    hx += s[i]
                    i += 1
                out.append(int(hx, 16))
            elif c in "01234567":
                oc = c
                i += 1
                while i < len(s) and len(oc) < 3 and s[i] in "01234567":
                    oc += s[i]
                    i += 1
                out.append(int(oc, 8))
            else:
                out.append(ord(c))
                i += 1
        else:
            out.append(ord(s[i]))
            i += 1
    return bytes(out)


def format_const(val: int, fmt: str) -> str:
    if fmt == "dec":
        return str(val)
    if fmt == "hex":
        return hex(val) if val >= 0 else f"-{hex(-val)}"
    if fmt == "long":
        return f"{val}L"
    if fmt == "ulong":
        return f"{val}UL"
    if fmt == "char":
        if val == 10:
            return "'\\n'"
        if val == 13:
            return "'\\r'"
        if val == 9:
            return "'\\t'"
        if val == 0:
            return "'\\0'"
        if val == 92:
            return "'\\\\'"
        if val == 39:
            return "'\\''"
        if val == 8:
            return "'\\b'"
        if val == 12:
            return "'\\f'"
        if 32 <= val <= 126:
            return f"'{chr(val)}'"
        return f"'\\x{val:02x}'"
    raise CodecError(f"Unknown format specifier: {fmt!r}")


def valid_imm_format(itype: str, fmt: str) -> bool:
    if itype in _FLOAT_IMM_TYPES:
        return fmt == "flt"
    return itype in VALID_IMM_TYPES and fmt in _INT_FMTS


def _format_imm(val: int | float, itype: str, fmt: str) -> str:
    if isinstance(val, float):
        if not math.isfinite(val):
            raise CodecError(f"Non-finite {itype} immediate")
        if itype == "f64":
            return repr(val)
        # Use the fewest significant digits that round-trip to the stored f32.
        for precision in range(1, 10):
            text = format(val, f".{precision}g")
            if _rounds_to_f32(text, val):
                break
        if "." not in text and "e" not in text:
            text += ".0"
        return text + "f"
    if itype in {"i64", "u64"} and fmt in {"long", "ulong"}:
        return f"{val}{'ULL' if fmt == 'ulong' else 'LL'}"
    return format_const(val, fmt)


def _rounds_to_f32(text: str, val: float) -> bool:
    f32 = _IMM_STRUCTS["f32"]
    try:
        return f32.unpack(f32.pack(float(text)))[0] == val
    except OverflowError:
        return False


def parse_float_token(tok: str) -> Optional[Tuple[float, str]]:
    neg = tok.startswith("-")
    body = tok[1:] if neg else tok
    if _FLOAT_TOKEN_RE.fullmatch(body):
        val = float(body.rstrip("fF"))
        return (-val if neg else val), ("f32" if body.endswith(("f", "F")) else "f64")
    return None


def parse_int_token(tok: str) -> Optional[Tuple[int, str]]:
    """Parse an integer or char literal token into `(int_value, fmt)`."""
    if re.fullmatch(r"-?(?:0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*", tok):
        neg = tok.startswith("-")
        body = tok[1:] if neg else tok
        low = body.lower()
        if low.endswith("ul") or low.endswith("lu"):
            fmt = "ulong"
        elif low.endswith("l"):
            fmt = "long"
        elif low.startswith("0x"):
            fmt = "hex"
        else:
            fmt = "dec"
        stripped = body.rstrip("uUlL")
        try:
            if stripped.startswith(("0x", "0X")):
                val = int(stripped, 16)
            elif stripped.startswith("0") and len(stripped) > 1:
                val = int(stripped, 8)
            else:
                val = int(stripped, 10)
            return (-val if neg else val), fmt
        except ValueError:
            return None
    if len(tok) >= 3 and tok[0] == "'" and tok[-1] == "'":
        inner = tok[1:-1]
        if len(inner) == 1 and inner != "\\":
            return ord(inner), "char"
        esc = {
            "\\n": 10, "\\r": 13, "\\t": 9, "\\0": 0,
            "\\\\": 92, "\\'": 39, "\\b": 8, "\\f": 12,
        }
        if inner in esc:
            return esc[inner], "char"
        if inner.startswith("\\x"):
            return int(inner[2:], 16), "char"
        if inner.startswith("\\") and len(inner) >= 2 and all(c in "01234567" for c in inner[1:]):
            return int(inner[1:], 8), "char"
    return None


# ---------------------------------------------------------------------------
# Binary Abstraction (NE, DOS MZ / PKLITE 1.15, Flat)
# ---------------------------------------------------------------------------


@dataclass
class BinaryImage:
    """Normalized view of a user's binary for Zero-IP string/immediate/export/TD16 lookup."""

    path: Path
    kind: str  # "pe32", "ne", "mz", "flat"
    raw_bytes: bytes
    raw_sha256: str
    segments: Dict[int, bytes] = field(default_factory=dict)
    exports: Dict[int, str] = field(default_factory=dict)
    unpacked_img: bytes = b""
    unpacked_img_sha256: str = ""
    tail: bytes = b""
    pklite_info: Optional[Dict[str, Any]] = None
    td16: Optional[Dict[str, Any]] = None

    @classmethod
    def load(cls, path: Path, parse_td16: bool = True) -> "BinaryImage":
        raw = path.read_bytes()
        raw_sha = hashlib.sha256(raw).hexdigest()

        # Check extended executable formats before using the DOS stub as an image.
        if len(raw) >= 64 and raw[:2] == b"MZ":
            header_off = struct.unpack_from("<I", raw, 0x3C)[0]
            if raw[header_off : header_off + 4] == b"PE\x00\x00":
                kind = "pe32"
                segs, exports = _parse_pe32_binary(raw, header_off)
            elif header_off + 0x40 <= len(raw) and raw[header_off : header_off + 2] == b"NE":
                kind = "ne"
                segs, exports = _parse_ne_binary(raw, header_off)
            else:
                kind = None
            if kind is not None:
                return cls(
                    path=path,
                    kind=kind,
                    raw_bytes=raw,
                    raw_sha256=raw_sha,
                    segments=segs,
                    exports=exports,
                    unpacked_img=raw,
                    unpacked_img_sha256=raw_sha,
                )

        # Check PKLITE v1.15 packed DOS MZ
        if is_pklite115(raw):
            u = unpack_pklite115(raw)
            img = u["img"]
            tail = u["tail"]
            td = parse_borland_td16(tail) if (parse_td16 and has_borland_td16(tail)) else None
            return cls(
                path=path,
                kind="mz",
                raw_bytes=raw,
                raw_sha256=raw_sha,
                unpacked_img=img,
                unpacked_img_sha256=hashlib.sha256(img).hexdigest(),
                tail=tail,
                pklite_info={k: v for k, v in u.items() if k not in ("img", "tail")},
                td16=td,
            )

        # Check standard unpacked DOS MZ
        if len(raw) >= 28 and raw[:2] == b"MZ":
            mz = struct.unpack_from("<14H", raw, 0)
            mz_len = mz[2] * 512 - (512 - mz[1] if mz[1] else 0)
            hdr_end = mz[4] * 16
            if hdr_end <= mz_len <= len(raw):
                img = raw[hdr_end:mz_len]
                tail = raw[mz_len:]
                td = parse_borland_td16(tail) if (parse_td16 and has_borland_td16(tail)) else None
                return cls(
                    path=path,
                    kind="mz",
                    raw_bytes=raw,
                    raw_sha256=raw_sha,
                    unpacked_img=img,
                    unpacked_img_sha256=hashlib.sha256(img).hexdigest(),
                    tail=tail,
                    td16=td,
                )

        # Generic flat binary
        return cls(
            path=path,
            kind="flat",
            raw_bytes=raw,
            raw_sha256=raw_sha,
            unpacked_img=raw,
            unpacked_img_sha256=raw_sha,
        )

    def read_c_string(self, off: int, seg_n: Optional[int] = None) -> bytes:
        data = self.segments.get(seg_n) if seg_n is not None else self.unpacked_img
        if data is None or off < 0 or off >= len(data):
            raise CodecError(f"str offset out of range (seg={seg_n}, off={off:#x})")
        end = data.find(b"\x00", off)
        if end < 0:
            raise CodecError(f"str missing NUL terminator (seg={seg_n}, off={off:#x})")
        return data[off:end]

    def read_slice(self, off: int, length: int, seg_n: Optional[int] = None) -> bytes:
        data = self.segments.get(seg_n) if seg_n is not None else self.unpacked_img
        if data is None or off < 0 or off + length > len(data):
            raise CodecError(f"strn slice out of range (seg={seg_n}, off={off:#x}, len={length})")
        return data[off : off + length]

    def read_wide_string(self, off: int, length: Optional[int] = None) -> bytes:
        if length is not None:
            return self._decode_wide_string(self.read_slice(off, length * 2), off)
        data = self.unpacked_img
        if off % 2 or not 0 <= off <= len(data) - 2:
            raise CodecError(f"wstr offset unaligned or out of range ({off:#x})")
        for end in range(off, len(data) - 1, 2):
            if data[end:end + 2] == b"\x00\x00":
                return self._decode_wide_string(data[off:end], off)
        raise CodecError(f"wstr missing NUL terminator (off={off:#x})")

    @staticmethod
    def _decode_wide_string(raw: bytes, off: int) -> bytes:
        try:
            value = raw.decode("utf-16le")
        except UnicodeDecodeError as exc:
            raise CodecError(f"Invalid UTF-16LE at wide string offset {off:#x}") from exc
        return value.encode("latin1" if all(ord(ch) <= 255 for ch in value) else "utf-8")

    def read_imm(self, off: int, imm_type: str, seg_n: Optional[int] = None) -> int | float:
        layout = _IMM_STRUCTS.get(imm_type)
        if layout is None:
            raise CodecError(f"Unknown imm type: {imm_type!r}")
        data = self.segments.get(seg_n) if seg_n is not None else self.unpacked_img
        if data is None or off < 0 or off + layout.size > len(data):
            raise CodecError(f"imm out of range (seg={seg_n}, off={off:#x}, type={imm_type})")
        return layout.unpack_from(data, off)[0]


def _parse_pe32_binary(raw: bytes, pe_off: int) -> Tuple[Dict[int, bytes], Dict[int, str]]:
    opt_off = pe_off + 24  # Signature and COFF file header
    if opt_off > len(raw):
        raise CodecError("Truncated PE file header")
    section_count = struct.unpack_from("<H", raw, pe_off + 6)[0]
    opt_size = struct.unpack_from("<H", raw, pe_off + 20)[0]
    section_off = opt_off + opt_size
    if opt_size < 2 or section_off > len(raw):
        raise CodecError("Truncated PE optional header")
    magic = struct.unpack_from("<H", raw, opt_off)[0]
    if magic != 0x10B:
        raise CodecError(f"Unsupported PE optional header magic {magic:#x}; expected PE32")
    if opt_size < 96 or section_off + 40 * section_count > len(raw):
        raise CodecError("Truncated PE32 optional header or section table")

    segments: Dict[int, bytes] = {}
    regions: List[Tuple[int, int, int]] = []
    for i in range(section_count):
        rva, size, offset = struct.unpack_from("<III", raw, section_off + 40 * i + 12)
        if size and (not offset or offset + size > len(raw)):
            raise CodecError(f"PE32 section {i + 1} raw data is out of range")
        segments[i + 1] = raw[offset : offset + size]
        if size:
            regions.append((rva, offset, size))

    exports: Dict[int, str] = {}
    directory_count = struct.unpack_from("<I", raw, opt_off + 92)[0]
    if directory_count == 0:
        return segments, exports
    if opt_size < 104:
        raise CodecError("Truncated PE32 export data directory")
    export_rva, export_size = struct.unpack_from("<II", raw, opt_off + 96)
    if export_rva == 0:
        return segments, exports
    if export_size < 40:
        raise CodecError("Truncated PE32 export directory")

    header_size = struct.unpack_from("<I", raw, opt_off + 60)[0]
    regions.append((0, 0, min(header_size, len(raw))))

    def file_range(rva: int, size: int) -> Tuple[int, int]:
        if rva == 0:
            raise CodecError("Missing PE32 export table RVA")
        for start, offset, raw_size in regions:
            delta = rva - start
            if 0 <= delta and delta + size <= raw_size:
                return offset + delta, offset + raw_size
        raise CodecError(f"PE32 export RVA {rva:#x} is outside file-backed data")

    export_off, _ = file_range(export_rva, 40)
    base, function_count, name_count, _, names_rva, ordinals_rva = struct.unpack_from(
        "<6I", raw, export_off + 16
    )
    if name_count == 0:
        return segments, exports
    names_off, _ = file_range(names_rva, 4 * name_count)
    ordinals_off, _ = file_range(ordinals_rva, 2 * name_count)
    for i in range(name_count):
        name_rva = struct.unpack_from("<I", raw, names_off + 4 * i)[0]
        ordinal_index = struct.unpack_from("<H", raw, ordinals_off + 2 * i)[0]
        if ordinal_index >= function_count:
            raise CodecError(f"PE32 export ordinal index {ordinal_index} is out of range")
        name_off, limit = file_range(name_rva, 1)
        end = raw.find(b"\x00", name_off, limit)
        if end <= name_off:
            raise CodecError(f"Invalid PE32 export name at RVA {name_rva:#x}")
        # The table can contain aliases for one ordinal. Keep its first name.
        exports.setdefault(base + ordinal_index, raw[name_off:end].decode("latin1"))
    return segments, exports


def _parse_ne_binary(raw: bytes, h: int) -> Tuple[Dict[int, bytes], Dict[int, str]]:
    u16 = lambda p: struct.unpack_from("<H", raw, p)[0]
    w = lambda p: u16(h + p)
    shift = w(0x32)
    nsegs = w(0x1C)
    segs: Dict[int, bytes] = {}
    for i in range(nsegs):
        sector, length, _flags, _alloc = struct.unpack_from("<4H", raw, h + w(0x22) + 8 * i)
        start = sector << shift
        size = (length or 65536) if sector else 0
        segs[i + 1] = raw[start : start + size] if sector else b""

    exports: Dict[int, str] = {}
    p = h + w(0x26)
    while p < len(raw) and raw[p]:
        nlen = raw[p]
        s = raw[p + 1 : p + 1 + nlen].decode("latin1")
        ordinal = u16(p + 1 + nlen)
        if ordinal != 0:
            exports[ordinal] = s
        p += 1 + nlen + 2
    return segs, exports


# ---------------------------------------------------------------------------
# Deterministic C Detokenizers (Auto-Formatted & Line-Exact)
# ---------------------------------------------------------------------------


def _needs_space(prev: str, cur: str) -> bool:
    if prev.startswith("#") or cur.startswith("#"):
        return False
    if _WORD_RE.match(prev) and _WORD_RE.match(cur):
        return True
    if (prev + cur) in GLUE_OPS or (prev == "/" and cur in ("*", "/")):
        return True
    if prev == "->" and cur == "*":
        return False
    if prev[-1] in "+-*/%&|^=!<>." and cur[0] in "+-=&|<>.*":
        return True
    if prev in (",", "return", "else", "case", "goto", "struct", "union", "enum"):
        return True
    if prev == "extern" and cur.startswith('"'):
        return True
    if prev.endswith('"') and _WORD_RE.match(cur):
        return True
    if prev in ("if", "for", "while", "switch") and cur == "(":
        return True
    return False


def detokenize_auto(tokens: Sequence[str]) -> Tuple[List[str], List[int]]:
    """Deterministically format a flat token list into indented C lines."""
    lines: List[str] = []
    cur: List[str] = []
    tok_lines: List[int] = [0] * len(tokens)
    indent = 0
    in_for_paren = 0
    saw_for = False

    def flush_line() -> None:
        if cur:
            lines.append("".join(cur))
            cur.clear()

    for i, tok in enumerate(tokens):
        if tok.startswith("#"):
            flush_line()
            tok_lines[i] = len(lines)
            lines.append(tok)
            continue
        if tok == "}":
            flush_line()
            indent = max(0, indent - 1)
            tok_lines[i] = len(lines)
            cur.append("  " * indent + "}")
            nxt = tokens[i + 1] if i + 1 < len(tokens) else ""
            if nxt not in (";", ",", ")", "else"):
                flush_line()
            continue
        if tok == "{":
            if cur and not cur[-1].endswith(" "):
                cur.append(" ")
            tok_lines[i] = len(lines)
            cur.append("{")
            flush_line()
            indent += 1
            continue

        if not cur:
            cur.append("  " * indent)
        elif i > 0 and _needs_space(tokens[i - 1], tok):
            cur.append(" ")

        tok_lines[i] = len(lines)
        cur.append(tok)

        if tok == "for":
            saw_for = True
        elif saw_for and tok == "(":
            in_for_paren += 1
        elif in_for_paren > 0:
            if tok == "(":
                in_for_paren += 1
            elif tok == ")":
                in_for_paren -= 1
                if in_for_paren == 0:
                    saw_for = False

        if tok == ";" and in_for_paren == 0:
            flush_line()
        elif tok == ":" and i > 0 and tokens[i - 1] != "?":
            if tokens[i - 1] == "default":
                flush_line()
            elif i >= 2 and tokens[i - 2] == "case":
                flush_line()
            elif i >= 1 and re.fullmatch(r"L\d+", tokens[i - 1]):
                flush_line()

    flush_line()
    return lines, tok_lines


def detokenize_line_exact(tokens: Sequence[str]) -> List[str]:
    """Deterministically render tokens into exact source lines using `\\x00NL:<k>` markers."""
    lines: List[str] = []
    cur: List[str] = []
    prev_tok: Optional[str] = None

    for tok in tokens:
        if tok.startswith(_NL_MARKER_PREFIX):
            k = int(tok[len(_NL_MARKER_PREFIX) :])
            lines.append("".join(cur))
            cur.clear()
            for _ in range(k - 1):
                lines.append("")
            prev_tok = None
            continue
        if prev_tok is not None and _needs_space(prev_tok, tok):
            cur.append(" ")
        cur.append(tok)
        prev_tok = tok

    lines.append("".join(cur))
    return lines


# ---------------------------------------------------------------------------
# Patch Datastructures & Serialization (`*.tmpatch`)
# ---------------------------------------------------------------------------


@dataclass
class PatchBlock:
    kind: str  # "preamble" or "func"
    name: str  # "preamble" or "fn_<n>"
    addr: str = ""
    ghidra_tokens_sha256: str = ""
    ops: List[str] = field(default_factory=list)


@dataclass
class UnitPatch:
    filename: str
    blocks: List[PatchBlock] = field(default_factory=list)


@dataclass
class Patch:
    lifter: str
    sleigh: str
    decompiler_opts: str
    binary_sha256: str
    unpacked_img_sha256: str = ""
    header_comment: str = "# byo-token-matrix-patch v1"
    units: List[UnitPatch] = field(default_factory=list)
    min_engine_version: str = ""

    def is_line_exact(self) -> bool:
        if self.unpacked_img_sha256:
            return True
        for u in self.units:
            for b in u.blocks:
                for op in b.ops:
                    if op == "nl" or op.startswith("nl:"):
                        return True
        return False

    def to_text(self, line_width: int = 100) -> str:
        out = [
            self.header_comment,
            f"lifter {self.lifter}",
            f"sleigh {self.sleigh}",
            f"decompiler_opts {self.decompiler_opts}",
            f"binary_sha256 {self.binary_sha256}",
        ]
        if self.unpacked_img_sha256:
            out.append(f"unpacked_img_sha256 {self.unpacked_img_sha256}")
        if self.min_engine_version:
            out.append(f"min_engine_version {self.min_engine_version}")
        for u in self.units:
            out.append(f"unit {u.filename}")
            for b in u.blocks:
                if b.kind == "preamble":
                    out.append("preamble")
                else:
                    out.append(
                        f"func {b.name} addr {b.addr} ghidra_tokens_sha256 {b.ghidra_tokens_sha256}"
                    )
                cur = ""
                for op in b.ops:
                    if not cur:
                        cur = op
                    elif len(cur) + 1 + len(op) <= line_width:
                        cur = cur + " " + op
                    else:
                        out.append(cur)
                        cur = op
                if cur:
                    out.append(cur)
                out.append("endpreamble" if b.kind == "preamble" else "endfunc")
            out.append("endunit")
        out.append("end")
        return "\n".join(out) + "\n"


def _preamble_name(index: int) -> str:
    return f"preamble_{index}" if index else "preamble"


def parse_patch(text: str) -> Patch:
    """Strictly parse a plaintext `*.tmpatch` file."""
    headers: Dict[str, str] = {}
    units: List[UnitPatch] = []
    cur_unit: Optional[UnitPatch] = None
    cur_block: Optional[PatchBlock] = None
    preamble_index = 0
    done = False
    header_comment = "# byo-token-matrix-patch v1"

    for lineno, raw in enumerate(text.splitlines(), 1):
        line = raw.strip()
        if not line:
            continue
        if line.startswith("#"):
            if lineno == 1:
                header_comment = line
            continue
        if done:
            raise CodecError(f"Line {lineno}: unexpected content after 'end'")
        if cur_block is not None:
            if (cur_block.kind == "preamble" and line == "endpreamble") or (
                cur_block.kind == "func" and line == "endfunc"
            ):
                assert cur_unit is not None
                cur_unit.blocks.append(cur_block)
                cur_block = None
                continue
            cur_block.ops.extend(line.split())
            continue
        if cur_unit is not None:
            if line == "endunit":
                units.append(cur_unit)
                cur_unit = None
                continue
            if line == "preamble":
                cur_block = PatchBlock(kind="preamble", name=_preamble_name(preamble_index))
                preamble_index += 1
                continue
            if line.startswith("func "):
                parts = line.split()
                if len(parts) != 6 or parts[2] != "addr" or parts[4] != "ghidra_tokens_sha256":
                    raise CodecError(f"Line {lineno}: malformed func header: {line!r}")
                cur_block = PatchBlock(
                    kind="func",
                    name=parts[1],
                    addr=parts[3].lower(),
                    ghidra_tokens_sha256=parts[5],
                )
                continue
            raise CodecError(f"Line {lineno}: unexpected line inside unit: {line!r}")
        if line == "end":
            done = True
            continue
        if line.startswith("unit "):
            cur_unit = UnitPatch(filename=line.split(" ", 1)[1].strip())
            preamble_index = 0
            continue
        parts = line.split(" ", 1)
        if len(parts) != 2:
            raise CodecError(f"Line {lineno}: malformed header: {line!r}")
        headers[parts[0]] = parts[1].strip()

    if not done:
        raise CodecError("Patch missing terminating 'end'")
    for req in ("lifter", "sleigh", "decompiler_opts", "binary_sha256"):
        if req not in headers:
            raise CodecError(f"Patch missing required header {req!r}")
    minimum = headers.get("min_engine_version", "")
    if "min_engine_version" in headers:
        version = re.fullmatch(r"byo-replay>=([0-9]{1,6}\.[0-9]{1,6}\.[0-9]{1,6})", minimum)
        if version is None:
            raise CodecError(f"Invalid min_engine_version {minimum!r}")
        required = version.group(1)
        if tuple(map(int, required.split("."))) > tuple(map(int, __version__.split("."))):
            raise CodecError(f"Upgrade byo-replay to >= {required} to replay this patch")
    return Patch(
        lifter=headers["lifter"],
        sleigh=headers["sleigh"],
        decompiler_opts=headers["decompiler_opts"],
        binary_sha256=headers["binary_sha256"],
        unpacked_img_sha256=headers.get("unpacked_img_sha256", ""),
        header_comment=header_comment,
        units=units,
        min_engine_version=minimum,
    )


# ---------------------------------------------------------------------------
# Pure-Python Zero-Compiler Stage 1 Decoder (`decode_patch`)
# ---------------------------------------------------------------------------


def real_mode_linear(addr_str: str) -> Optional[int]:
    """Convert 16-bit Real Mode `seg:off` to a 20-bit linear address, or None if not `seg:off`."""
    if ":" not in addr_str:
        return None
    parts = addr_str.lower().split(":")
    if len(parts) != 2:
        return None
    try:
        return (int(parts[0], 16) << 4) + int(parts[1], 16)
    except ValueError:
        return None


def _export_name(binary_kind: str, name: str) -> str:
    return name if binary_kind == "pe32" else name.removeprefix("_").lower()


def parse_string_chunks(op: str) -> List[Tuple[int, int]]:
    parts = op[5:].split("+", _MAX_STRING_CHUNKS)
    if not 2 <= len(parts) <= _MAX_STRING_CHUNKS:
        raise CodecError(f"Invalid strc chunk count in {op!r}")
    chunks = []
    total = 0
    for part in parts:
        match = _STRING_CHUNK_RE.fullmatch(part)
        if not match:
            raise CodecError(f"Malformed strc chunk {part!r}")
        off, size = match.groups()
        size = size.lstrip("0")
        if not 1 <= len(size) <= 3:
            raise CodecError(f"Invalid strc chunk length in {part!r}")
        length = int(size)
        total += length
        if total > _MAX_CHUNKED_BYTES:
            raise CodecError(f"strc exceeds {_MAX_CHUNKED_BYTES} bytes")
        chunks.append((int(off, 16), length))
    return chunks


def parse_wide_string_offset(op: str) -> int:
    if not re.fullmatch(r"wstr:[0-9a-f]+", op):
        raise CodecError(f"Malformed wstr op {op!r}")
    off = int(op[5:], 16)
    if off % 2:
        raise CodecError(f"Unaligned wstr offset {off:#x}")
    return off


def parse_wide_string_slice(op: str) -> Tuple[int, int]:
    match = re.fullmatch(r"wstrn:([0-9a-f]+):([0-9]+)", op)
    if not match:
        raise CodecError(f"Malformed wstrn op {op!r}")
    off, length = match.groups()
    try:
        return int(off, 16), int(length)
    except ValueError as exc:
        raise CodecError(f"Invalid wstrn length {length!r}") from exc


def decode_op(
    op: str,
    gtoks: Sequence[str],
    binary: BinaryImage,
    abi_syms: Optional[Set[str]] = None,
    pp_allowed: Optional[Set[str]] = None,
    split_strings: Optional[int] = 120,
) -> List[str]:
    """Decode a single Zero-IP patch op into 1+ C tokens."""
    if op == "nl":
        return [f"{_NL_MARKER_PREFIX}1"]
    if op.startswith("nl:"):
        k = int(op[3:])
        if not (1 <= k <= 64):
            raise CodecError(f"Invalid newline count {op!r}")
        return [f"{_NL_MARKER_PREFIX}{k}"]
    if op.startswith("r:"):
        s_str, l_str = op[2:].split(",")
        start, length = int(s_str), int(l_str)
        if start < 0 or length < 2 or start + length > len(gtoks):
            raise CodecError(f"Run {op!r} out of range (gtoks={len(gtoks)})")
        return list(gtoks[start : start + length])
    if op.startswith("c:"):
        idx = int(op[2:])
        if idx < 0 or idx >= len(gtoks):
            raise CodecError(f"Copy {op!r} out of range (gtoks={len(gtoks)})")
        return [gtoks[idx]]
    if op.startswith("f:"):
        idx_s, fmt = op[2:].split(":")
        idx = int(idx_s)
        if idx < 0 or idx >= len(gtoks) or fmt not in _INT_FMTS:
            raise CodecError(f"Invalid fmt op {op!r}")
        parsed = parse_int_token(gtoks[idx])
        if parsed is None:
            raise CodecError(f"gtoks[{idx}]={gtoks[idx]!r} is not numeric")
        return [format_const(parsed[0], fmt)]
    if op.startswith("str:"):
        parts = op[4:].split(":")
        if len(parts) == 2:
            raw = binary.read_c_string(int(parts[1], 16), seg_n=int(parts[0]))
        elif len(parts) == 1:
            raw = binary.read_c_string(int(parts[0], 16))
        else:
            raise CodecError(f"Malformed str op {op!r}")
        return [escape_c_string_bytes(raw, split_width=split_strings)]
    if op.startswith("strn:"):
        parts = op[5:].split(":")
        if len(parts) == 3:
            raw = binary.read_slice(int(parts[1], 16), int(parts[2]), seg_n=int(parts[0]))
        elif len(parts) == 2:
            raw = binary.read_slice(int(parts[0], 16), int(parts[1]))
        else:
            raise CodecError(f"Malformed strn op {op!r}")
        return [escape_c_string_bytes(raw, split_width=split_strings)]
    if op.startswith("strc:"):
        raw = b"".join(binary.read_slice(off, length) for off, length in parse_string_chunks(op))
        return [escape_c_string_bytes(raw, split_width=split_strings)]
    if op.startswith("wstr:"):
        raw = binary.read_wide_string(parse_wide_string_offset(op))
        return [escape_c_string_bytes(raw, split_width=split_strings)]
    if op.startswith("wstrn:"):
        raw = binary.read_wide_string(*parse_wide_string_slice(op))
        return [escape_c_string_bytes(raw, split_width=split_strings)]
    if op.startswith("imm:"):
        parts = op[4:].split(":")
        if len(parts) == 4:
            seg_n, parts = int(parts[0]), parts[1:]
        elif len(parts) == 3:
            seg_n = None
        else:
            raise CodecError(f"Malformed imm op {op!r}")
        off, itype, fmt = parts
        if not valid_imm_format(itype, fmt):
            raise CodecError(f"Invalid imm op {op!r}")
        return [_format_imm(binary.read_imm(int(off, 16), itype, seg_n=seg_n), itype, fmt)]
    if op.startswith("imm32:"):
        seg_s, lo_s, hi_s, fmt = op[6:].split(":")
        if fmt not in _INT_FMTS:
            raise CodecError(f"Invalid imm32 op {op!r}")
        seg_n = int(seg_s)
        lo = binary.read_imm(int(lo_s, 16), "u16", seg_n=seg_n)
        hi = binary.read_imm(int(hi_s, 16), "u16", seg_n=seg_n)
        return [format_const((hi << 16) | lo, fmt)]
    if op.startswith("arr:"):
        off_s, cnt_s, itype, fmt = op[4:].split(":")
        cnt = int(cnt_s)
        if not valid_imm_format(itype, fmt) or not (1 <= cnt <= 1024):
            raise CodecError(f"Invalid arr op {op!r}")
        sz = _IMM_STRUCTS[itype].size
        base = int(off_s, 16)
        toks: List[str] = []
        for i in range(cnt):
            if i > 0:
                toks.append(",")
            val = binary.read_imm(base + i * sz, itype)
            toks.append(_format_imm(val, itype, fmt))
        return toks
    if op.startswith("exp:"):
        ord_n = int(op[4:])
        if ord_n not in binary.exports:
            raise CodecError(f"Export ordinal {ord_n} not in binary export table")
        return [_export_name(binary.kind, binary.exports[ord_n])]
    ident = slot_ident(op)
    if ident is not None:
        return [ident]
    if op.startswith("abi:"):
        sym = op[4:]
        if not _IDENT_RE.fullmatch(sym):
            raise CodecError(f"Invalid ABI identifier {sym!r}")
        if abi_syms is not None and sym not in abi_syms:
            raise CodecError(f"Unapproved external ABI symbol {sym!r}")
        return [sym]
    if op.startswith("g:"):
        tok = op[2:]
        if tok not in GLUE_ALL:
            raise CodecError(f"Forbidden glue token {tok!r}")
        return [tok]
    if op.startswith("pp:"):
        directive = op[3:].replace("%20", " ")
        if not is_safe_pp_directive(directive, pp_allowed=pp_allowed):
            raise CodecError(f"Forbidden preprocessor directive {directive!r}")
        return [directive]
    raise CodecError(f"Unknown patch op {op!r}")


def decode_patch(
    patch_text: str,
    ghidra_lift: Dict[str, Any],
    binary: BinaryImage,
    abi_syms: Optional[Set[str]] = None,
    pp_allowed: Optional[Set[str]] = None,
) -> Tuple[Patch, Dict[str, Dict[str, List[str]]]]:
    """Deterministically decode Stage 1 `*.tmpatch` into `(patch, {filename: {block: [lines]}})`.

    Verifies binary SHA-256, unpacked MZ image SHA-256 (when present), and EVERY
    function's `ghidra_tokens_sha256` FIRST, raising `TokenDriftError` on any drift.
    """
    patch = parse_patch(patch_text)

    if binary.raw_sha256 != patch.binary_sha256:
        raise TokenDriftError(
            f"Binary SHA-256 mismatch: patch expects {patch.binary_sha256}, "
            f"user binary has {binary.raw_sha256}"
        )
    if patch.unpacked_img_sha256 and binary.unpacked_img_sha256 != patch.unpacked_img_sha256:
        raise TokenDriftError(
            f"Unpacked image SHA-256 mismatch: patch expects {patch.unpacked_img_sha256}, "
            f"user binary has {binary.unpacked_img_sha256}"
        )

    use_real_mode_linear = ("Real Mode" in patch.sleigh) or (binary.kind == "mz")
    gh_by_addr: Dict[str, List[str]] = {}
    gh_by_lin: Dict[int, List[str]] = {}
    for f in ghidra_lift.get("functions", []):
        entry = str(f["entry"]).lower()
        toks = tokenize_c(f["c"])
        gh_by_addr[entry] = toks
        if use_real_mode_linear:
            lin = real_mode_linear(entry)
            if lin is not None:
                gh_by_lin[lin] = toks

    line_exact = patch.is_line_exact()
    split_strings = None if line_exact else 120

    decoded: Dict[str, Dict[str, List[str]]] = {}
    for u in patch.units:
        file_blocks: Dict[str, List[str]] = {}
        for b in u.blocks:
            gtoks: List[str] = []
            if b.kind == "func":
                found = gh_by_addr.get(b.addr)
                if found is None and use_real_mode_linear:
                    lin = real_mode_linear(b.addr)
                    if lin is not None:
                        found = gh_by_lin.get(lin)
                if found is None:
                    raise TokenDriftError(f"Missing Ghidra function at {b.addr} for {b.name}")
                gtoks = found
                actual_sha = tokens_sha256(gtoks)
                if actual_sha != b.ghidra_tokens_sha256:
                    raise TokenDriftError(
                        f"Ghidra token stream drift for {b.name} ({b.addr}): "
                        f"expected ghidra_tokens_sha256={b.ghidra_tokens_sha256}, "
                        f"got {actual_sha} (len={len(gtoks)} tokens)"
                    )
            out_toks: List[str] = []
            for op in b.ops:
                out_toks.extend(
                    decode_op(
                        op,
                        gtoks,
                        binary,
                        abi_syms=abi_syms,
                        pp_allowed=pp_allowed,
                        split_strings=split_strings,
                    )
                )
            key = b.name
            if key in file_blocks:
                suffix = 2
                while f"{key}__{suffix}" in file_blocks:
                    suffix += 1
                key = f"{key}__{suffix}"
            if line_exact:
                file_blocks[key] = detokenize_line_exact(out_toks)
            else:
                lines, _ = detokenize_auto(out_toks)
                file_blocks[key] = lines
        decoded[u.filename] = file_blocks

    return patch, decoded


def render_decoded_files(
    decoded: Dict[str, Dict[str, List[str]]],
    line_exact: bool = False,
) -> Dict[str, str]:
    """Flatten `{filename: {block_name: [lines...]}}` into `{filename: text}`."""
    out: Dict[str, str] = {}
    for fname, blocks in decoded.items():
        if line_exact:
            all_lines: List[str] = []
            for _bname, lines in blocks.items():
                all_lines.extend(lines)
            out[fname] = "\n".join(all_lines) + "\n"
        else:
            chunks = ["\n".join(lines) for lines in blocks.values()]
            out[fname] = "\n\n".join(chunks) + "\n"
    return out


# ---------------------------------------------------------------------------
# Stage 2 Humanization Engine (Stage 2a TD16/Headers + Stage 2b `.sym`/`.cmt`)
# ---------------------------------------------------------------------------

_C_LINE_TOK_RE = re.compile(
    r'"(?:\\.|[^"\\])*"'
    r"|'(?:\\.|[^'\\])*'"
    r"|[A-Za-z_][A-Za-z0-9_]*"
    r"|[^A-Za-z_\"']+"
)


def _rename_line_identifiers(line: str, rename_map: Dict[str, str]) -> str:
    """Rename C identifiers on a single line without touching string/char literals or `#` lines."""
    if line.lstrip().startswith("#"):
        return line
    parts: List[str] = []
    for m in _C_LINE_TOK_RE.finditer(line):
        tok = m.group(0)
        if tok[0] in ('"', "'"):
            parts.append(tok)
        elif tok in rename_map:
            parts.append(rename_map[tok])
        else:
            parts.append(tok)
    return "".join(parts)


def apply_stage2(
    decoded: Dict[str, Dict[str, List[str]]],
    s2a_map: Optional[Dict[str, Any]] = None,
    sym_data: Optional[Dict[str, Any]] = None,
    cmt_data: Optional[Dict[str, Any]] = None,
    line_exact: bool = False,
) -> Tuple[Dict[str, str], int]:
    """Apply Stage 2a (TD16 + Headers) FIRST, then Stage 2b (`.sym` + `.cmt`).

    Returns `(humanized_files_by_name, comments_applied_count)`.
    """
    s2a = s2a_map or {}
    sym = sym_data or {}
    cmt = cmt_data or {}

    global_renames: Dict[str, str] = {}
    for section in ("functions", "globals", "structs", "fields"):
        global_renames.update(s2a.get(section, {}))
        global_renames.update(sym.get(section, {}))

    merged_locals: Dict[str, Dict[str, str]] = {}
    for fn, lmap in s2a.get("locals", {}).items():
        merged_locals[fn] = dict(lmap)
    for fn, lmap in sym.get("locals", {}).items():
        merged_locals.setdefault(fn, {}).update(lmap)

    # Unambiguous module-wide local fallback for overloaded C++ blocks (e.g. fn_61__2)
    _loc_candidates: Dict[str, Set[str]] = {}
    for _lmap in merged_locals.values():
        for _k, _v in _lmap.items():
            _loc_candidates.setdefault(_k, set()).add(_v)
    unambiguous_locals: Dict[str, str] = {
        _k: next(iter(_vs)) for _k, _vs in _loc_candidates.items() if len(_vs) == 1
    }

    merged_labels: Dict[str, Dict[str, str]] = {}
    for fn, lmap in s2a.get("labels", {}).items():
        merged_labels[fn] = dict(lmap)
    for fn, lmap in sym.get("labels", {}).items():
        merged_labels.setdefault(fn, {}).update(lmap)

    header_proto_params: Dict[str, List[str]] = s2a.get("header_proto_params", {})

    cmts_by_key: Dict[Tuple[str, str, int], List[Tuple[str, str]]] = {}
    for entry in cmt.get("comments", []):
        key = (entry["file"], entry["fn"], int(entry["line_offset"]))
        cmts_by_key.setdefault(key, []).append((entry["pos"], entry["text"]))

    applied_cmts = 0
    out_files: Dict[str, str] = {}

    for fname, blocks in decoded.items():
        chunks: List[str] = []
        all_lines: List[str] = []

        for bname, lines in blocks.items():
            rmap = dict(unambiguous_locals)
            rmap.update(global_renames)
            base_bname = bname.split("__", 1)[0] if "__" in bname else bname
            if base_bname in merged_locals:
                rmap.update(merged_locals[base_bname])
            if bname in merged_locals:
                rmap.update(merged_locals[bname])
            if base_bname in merged_labels:
                rmap.update(merged_labels[base_bname])
            if bname in merged_labels:
                rmap.update(merged_labels[bname])

            block_out: List[str] = []
            for idx, line in enumerate(lines):
                renamed = _rename_line_identifiers(line, rmap)
                if (
                    fname.upper().endswith(".H")
                    and bname == "preamble"
                    and header_proto_params
                ):
                    m_proto = re.search(
                        r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(([^)]*)\)\s*;", renamed
                    )
                    if m_proto and m_proto.group(1) in header_proto_params:
                        pnames = header_proto_params[m_proto.group(1)]
                        pmap = {f"v{i}": nm for i, nm in enumerate(pnames)}
                        renamed = _rename_line_identifiers(renamed, pmap)

                c_list = cmts_by_key.get((fname, bname, idx), [])
                above = [txt for pos, txt in c_list if pos == "above"]
                eol = [txt for pos, txt in c_list if pos == "eol"]
                if line_exact and above and renamed == "" and not eol:
                    for a_txt in above:
                        block_out.append(a_txt)
                        applied_cmts += 1
                    continue
                for a_txt in above:
                    block_out.append(a_txt)
                    applied_cmts += 1
                if eol:
                    renamed = renamed + " " + " ".join(eol)
                    applied_cmts += len(eol)
                block_out.append(renamed)

            tail = cmts_by_key.get((fname, bname, len(lines)), [])
            for _pos, txt in tail:
                block_out.append(txt)
                applied_cmts += 1

            if line_exact:
                all_lines.extend(block_out)
            else:
                chunks.append("\n".join(block_out))

        if line_exact:
            out_files[fname] = "\n".join(all_lines) + "\n"
        else:
            out_files[fname] = "\n\n".join(chunks) + "\n"

    return out_files, applied_cmts


# ---------------------------------------------------------------------------
# Optimal DP Token-Matrix Encoder (`encode_function_ops` & `encode_recipe`)
# ---------------------------------------------------------------------------


class _BinaryLookup:
    """Fast lookup of strings and immediates inside a BinaryImage."""

    def __init__(self, binary: BinaryImage) -> None:
        self.binary = binary
        self.export_by_name = {
            _export_name(binary.kind, name): ordinal for ordinal, name in binary.exports.items()
        }
        self._str_cache: Dict[bytes, str] = {}
        self._imm_cache: Dict[Tuple[int, str], str] = {}
        self._packed_imm_cache: Dict[Tuple[str, bytes, str], str] = {}
        self._u8_pos: Dict[int, Tuple[Optional[int], int]] = {}
        self._u16_pos: Dict[int, Tuple[Optional[int], int]] = {}
        self._u32_pos: Dict[int, Tuple[Optional[int], int]] = {}

        if binary.kind == "ne" and binary.segments:
            search_regions: List[Tuple[Optional[int], bytes]] = [
                (seg_n, data) for seg_n, data in sorted(binary.segments.items()) if data
            ]
        else:
            search_regions = [(None, binary.unpacked_img)]

        self._regions = search_regions
        for seg_n, data in search_regions:
            n = len(data)
            for i in range(n):
                b = data[i]
                if b not in self._u8_pos:
                    self._u8_pos[b] = (seg_n, i)
            for i in range(n - 1):
                v = struct.unpack_from("<H", data, i)[0]
                if v not in self._u16_pos:
                    self._u16_pos[v] = (seg_n, i)
            for i in range(n - 3):
                v = struct.unpack_from("<I", data, i)[0]
                if v not in self._u32_pos:
                    self._u32_pos[v] = (seg_n, i)

    def find_string(self, raw: bytes) -> str:
        if raw in self._str_cache:
            return self._str_cache[raw]
        if b"\x00" not in raw:
            needle = raw + b"\x00"
            for seg_n, data in self._regions:
                pos = data.find(needle)
                if pos >= 0:
                    op = f"str:{seg_n}:{pos:x}" if seg_n is not None else f"str:{pos:x}"
                    self._str_cache[raw] = op
                    return op
        for seg_n, data in self._regions:
            pos = data.find(raw)
            if pos >= 0:
                op = (
                    f"strn:{seg_n}:{pos:x}:{len(raw)}"
                    if seg_n is not None
                    else f"strn:{pos:x}:{len(raw)}"
                )
                self._str_cache[raw] = op
                return op
        data = self.binary.unpacked_img
        wide = raw.decode("latin1").encode("utf-16le")
        if b"\x00" not in raw:
            terminated = wide + b"\x00\x00"
            pos = data.find(terminated)
            while pos >= 0 and pos % 2:
                pos = data.find(terminated, pos + 1)
            if pos >= 0:
                op = f"wstr:{pos:x}"
                self._str_cache[raw] = op
                return op
        pos = data.find(wide)
        if pos >= 0:
            op = f"wstrn:{pos:x}:{len(raw)}"
            self._str_cache[raw] = op
            return op
        op = self._find_chunked_string(raw)
        if op is not None:
            self._str_cache[raw] = op
            return op
        raise UnencodableTokenError(f"String literal not found in binary: {raw!r}")

    def _find_chunked_string(self, raw: bytes) -> Optional[str]:
        if len(raw) > _MAX_CHUNKED_BYTES:
            return None
        data = self.binary.unpacked_img
        chunks = []
        while raw and len(chunks) < _MAX_STRING_CHUNKS:
            minimum = 1 if len(raw) == 1 and raw[0] in _TRAILING_SINGLE_BYTES else 2
            if len(raw) < minimum:
                return None
            pos = data.find(raw[:minimum])
            if pos < 0:
                return None
            # If a prefix exists, every shorter prefix exists too.
            length, upper = minimum, len(raw)
            while length < upper:
                mid = (length + upper + 1) // 2
                candidate = data.find(raw[:mid])
                if candidate < 0:
                    upper = mid - 1
                else:
                    length, pos = mid, candidate
            chunks.append(f"{pos:x}:{length}")
            raw = raw[length:]
        if not raw and len(chunks) >= 2:
            return "strc:" + "+".join(chunks)
        return None

    def find_imm(self, val: int | float, fmt: str, itype: Optional[str] = None) -> str:
        if isinstance(val, float):
            return self._find_packed_imm(val, itype or "f64", fmt)
        if itype is not None or not -0x80000000 <= val <= 0xFFFFFFFF:
            if itype is None:
                itype = "u64" if fmt == "ulong" or val > 0x7FFFFFFFFFFFFFFF else "i64"
            return self._find_packed_imm(val, itype, "ulong" if itype == "u64" else "long")
        key = (val, fmt)
        if key in self._imm_cache:
            return self._imm_cache[key]
        candidates: List[Tuple[str, Optional[Tuple[Optional[int], int]]]] = []
        if 0 <= val <= 0xFF:
            candidates.append(("u8", self._u8_pos.get(val)))
        if -128 <= val <= 127:
            candidates.append(("i8", self._u8_pos.get(val & 0xFF)))
        if 0 <= val <= 0xFFFF:
            candidates.append(("u16", self._u16_pos.get(val)))
        if -32768 <= val <= 32767:
            candidates.append(("i16", self._u16_pos.get(val & 0xFFFF)))
        if 0 <= val <= 0xFFFFFFFF:
            candidates.append(("u32", self._u32_pos.get(val)))
        if -0x80000000 <= val <= 0x7FFFFFFF:
            candidates.append(("i32", self._u32_pos.get(val & 0xFFFFFFFF)))
        for itype, found in candidates:
            if found is not None:
                seg_n, pos = found
                op = (
                    f"imm:{seg_n}:{pos:x}:{itype}:{fmt}"
                    if seg_n is not None
                    else f"imm:{pos:x}:{itype}:{fmt}"
                )
                self._imm_cache[key] = op
                return op
        raise UnencodableTokenError(f"Immediate {val} (fmt={fmt}) not found in binary")

    def _find_packed_imm(self, val: int | float, itype: str, fmt: str) -> str:
        try:
            raw = _IMM_STRUCTS[itype].pack(val)
        except (OverflowError, struct.error) as exc:
            raise UnencodableTokenError(f"Immediate {val} does not fit {itype}") from exc
        if isinstance(val, float) and not math.isfinite(_IMM_STRUCTS[itype].unpack(raw)[0]):
            raise UnencodableTokenError(f"Non-finite {itype} immediate {val}")
        key = (itype, raw, fmt)
        if key in self._packed_imm_cache:
            return self._packed_imm_cache[key]
        pos = self.binary.unpacked_img.find(raw)
        if pos < 0:
            raise UnencodableTokenError(f"Immediate {val} ({itype}) not found in binary")
        op = f"imm:{pos:x}:{itype}:{fmt}"
        self._packed_imm_cache[key] = op
        return op


def _slot_op_for_ident(tok: str) -> Optional[str]:
    if tok.startswith("g_") and _GLOBAL_SLOT_RE.fullmatch(tok[2:]):
        return f"glb:{tok[2:]}"
    for kind, (prefix, _) in _SLOT_FORMATS.items():
        if tok.startswith(prefix):
            op = f"{kind}:{tok[len(prefix):]}"
            ident = slot_ident(op)
            if ident is not None:
                return f"{kind}:{ident[len(prefix):]}"
    return None


def encode_function_ops(
    gtoks: Sequence[str],
    target_toks: Sequence[str],
    binary: BinaryImage,
    abi_syms: Optional[Set[str]] = None,
    pp_allowed: Optional[Set[str]] = None,
    lookup: Optional[_BinaryLookup] = None,
) -> List[str]:
    """Build a minimal, Zero-IP, run-length-encoded op sequence via exact DP."""
    if lookup is None:
        lookup = _BinaryLookup(binary)

    exact_pos: Dict[str, List[int]] = {}
    num_val_pos: Dict[int, List[int]] = {}
    for idx, tok in enumerate(gtoks):
        exact_pos.setdefault(tok, []).append(idx)
        parsed = parse_int_token(tok)
        if parsed is not None:
            num_val_pos.setdefault(parsed[0], []).append(idx)

    # Collapse unary '-' + numeric literal into a single signed token when only -val is in binary
    merged_toks: List[str] = []
    idx_m = 0
    while idx_m < len(target_toks):
        if (
            target_toks[idx_m] == "-"
            and idx_m + 1 < len(target_toks)
            and (idx_m == 0 or target_toks[idx_m - 1] in ("(", "[", ",", "=", "+", "-", "*", "/", "%", "&", "|", "^", "!", "~", "<", ">", "?", ":", ";", "{", "}", "return", "case", "==", "!=", "<=", ">=", "&&", "||", "+=", "-=", "*=", "/=", "%=", "<<", ">>"))
        ):
            nxt = target_toks[idx_m + 1]
            pf = parse_float_token(nxt)
            pi = parse_int_token(nxt)
            if pf is not None:
                try:
                    lookup.find_imm(pf[0], "flt", pf[1])
                except UnencodableTokenError:
                    try:
                        lookup.find_imm(-pf[0], "flt", pf[1])
                        merged_toks.append("-" + nxt)
                        idx_m += 2
                        continue
                    except UnencodableTokenError:
                        pass
            elif pi is not None and nxt not in exact_pos:
                try:
                    lookup.find_imm(pi[0], pi[1])
                except UnencodableTokenError:
                    try:
                        lookup.find_imm(-pi[0], pi[1])
                        merged_toks.append("-" + nxt)
                        idx_m += 2
                        continue
                    except UnencodableTokenError:
                        pass
        merged_toks.append(target_toks[idx_m])
        idx_m += 1
    target_toks = merged_toks

    n = len(target_toks)
    single_op: List[Tuple[Tuple[int, int, int], str]] = []
    for pos, tok in enumerate(target_toks):
        if tok.startswith(_NL_MARKER_PREFIX):
            k = int(tok[len(_NL_MARKER_PREFIX) :])
            op = "nl" if k == 1 else f"nl:{k}"
            single_op.append(((0, 1, len(op) + 1), op))
            continue
        if tok.startswith("#"):
            if not is_safe_pp_directive(tok, pp_allowed=pp_allowed):
                raise UnencodableTokenError(f"Forbidden preprocessor directive {tok!r} at {pos}")
            op = "pp:" + tok.replace(" ", "%20")
            single_op.append(((1, 1, len(op) + 1), op))
            continue
        if tok.startswith('"') and tok.endswith('"'):
            raw = unescape_c_string_literal(tok)
            op = lookup.find_string(raw)
            single_op.append(((0, 1, len(op) + 1), op))
            continue
        if tok in exact_pos:
            op = f"c:{exact_pos[tok][0]}"
            single_op.append(((0, 1, len(op) + 1), op))
            continue
        parsed = parse_int_token(tok)
        if parsed is not None:
            val, fmt = parsed
            # Explicit LL suffixes must retain their width even for small values.
            suffix = re.search(r"[uUlL]+$", tok)
            wide_type = None
            if suffix and "ll" in suffix[0].lower():
                wide_type = "u64" if "u" in suffix[0].lower() or val > 0x7FFFFFFFFFFFFFFF else "i64"
            elif suffix and "u" in suffix[0].lower() and val > 0xFFFFFFFF:
                fmt = "ulong"
            if wide_type is None and val in num_val_pos and format_const(val, fmt) == tok:
                op = f"f:{num_val_pos[val][0]}:{fmt}"
                single_op.append(((0, 1, len(op) + 1), op))
                continue
            op = lookup.find_imm(val, fmt, wide_type)
            single_op.append(((0, 1, len(op) + 1), op))
            continue
        parsed_float = parse_float_token(tok)
        if parsed_float is not None:
            value, itype = parsed_float
            op = lookup.find_imm(value, "flt", itype)
            single_op.append(((0, 1, len(op) + 1), op))
            continue
        if tok in lookup.export_by_name:
            op = f"exp:{lookup.export_by_name[tok]}"
            single_op.append(((0, 1, len(op) + 1), op))
            continue
        slot_op = _slot_op_for_ident(tok)
        if slot_op is not None:
            single_op.append(((1, 1, len(slot_op) + 1), slot_op))
            continue
        if tok in GLUE_ALL:
            op = f"g:{tok}"
            non_gh = 2 if tok in GLUE_CTRL else 1
            single_op.append(((non_gh, 1, len(op) + 1), op))
            continue
        if _IDENT_RE.fullmatch(tok) and (abi_syms is None or tok in abi_syms):
            op = f"abi:{tok}"
            single_op.append(((1, 1, len(op) + 1), op))
            continue
        raise UnencodableTokenError(
            f"Target token {tok!r} at index {pos} cannot be encoded under strict Zero-IP rules"
        )

    INF = (10**9, 10**9, 10**9)
    dp: List[Tuple[int, int, int]] = [INF] * (n + 1)
    choice: List[Tuple[int, str]] = [(0, "")] * n
    dp[n] = (0, 0, 0)
    g_len = len(gtoks)

    for i in range(n - 1, -1, -1):
        c1, op1 = single_op[i]
        nxt = dp[i + 1]
        best_cost = (c1[0] + nxt[0], c1[1] + nxt[1], c1[2] + nxt[2])
        best_choice = (i + 1, op1)

        tok_i = target_toks[i]
        if tok_i in exact_pos:
            for start in exact_pos[tok_i]:
                L = 1
                while (
                    i + L < n
                    and start + L < g_len
                    and target_toks[i + L] == gtoks[start + L]
                ):
                    L += 1
                if L >= 2:
                    op_r = f"r:{start},{L}"
                    nx = dp[i + L]
                    cand_cost = (nx[0], 1 + nx[1], len(op_r) + 1 + nx[2])
                    if cand_cost < best_cost:
                        best_cost = cand_cost
                        best_choice = (i + L, op_r)

        dp[i] = best_cost
        choice[i] = best_choice

    ops: List[str] = []
    idx = 0
    while idx < n:
        nxt_idx, op = choice[idx]
        ops.append(op)
        idx = nxt_idx
    return ops


def _lex_c_with_comments(src: str) -> Tuple[List[str], List[Tuple[int, str, str]]]:
    """Tokenize C source (with `#...` lines), merging adjacent string literals and anchoring comments."""
    tokens: List[str] = []
    comments: List[Tuple[int, str, str]] = []
    pending_above: List[str] = []
    line_has_code = False
    pos = 0
    n = len(src)

    while pos < n:
        m = _C_LEX_WITH_PP_RE.match(src, pos)
        if not m:
            raise CodecError(f"Unexpected char {src[pos]!r} at offset {pos}")
        pos = m.end()
        kind = m.lastgroup
        val = m.group(0)

        if kind == "ws":
            continue
        if kind == "nl":
            line_has_code = False
            continue
        if kind == "comment":
            c_norm = val.replace("\r\n", "\n")
            if line_has_code and tokens:
                comments.append((len(tokens) - 1, "eol", c_norm))
            else:
                pending_above.append(c_norm)
            continue
        if kind == "string" and tokens and tokens[-1].startswith('"') and not pending_above:
            b1 = unescape_c_string_literal(tokens[-1])
            b2 = unescape_c_string_literal(val)
            tokens[-1] = escape_c_string_bytes(b1 + b2, split_width=None)
            line_has_code = True
            continue
        if kind == "pp":
            pp_clean = val.strip()
            cm = re.search(r"(/\*[\s\S]*?\*/|//[^\n]*)$", pp_clean)
            if cm:
                pp_clean = pp_clean[: cm.start()].strip()
            for c_txt in pending_above:
                comments.append((len(tokens), "above", c_txt))
            pending_above.clear()
            tokens.append(pp_clean)
            if cm:
                comments.append((len(tokens) - 1, "eol", cm.group(1).replace("\r\n", "\n")))
            line_has_code = True
            continue

        for c_txt in pending_above:
            comments.append((len(tokens), "above", c_txt))
        pending_above.clear()
        tokens.append(val)
        line_has_code = True

    for c_txt in pending_above:
        comments.append((len(tokens), "above", c_txt))
    return tokens, comments


def _split_unit_blocks(
    tokens: Sequence[str],
    comments: Sequence[Tuple[int, str, str]],
) -> List[Tuple[str, List[str], List[Tuple[int, str, str]]]]:
    """Split a C unit's tokens into `(block_name, block_tokens, block_comments)`.

    Detects top-level C functions and qualified C++ methods and destructors.
    Everything before the first function goes into `"preamble"`.
    """
    n = len(tokens)
    blocks: List[Tuple[str, List[str], List[Tuple[int, str, str]]]] = []
    cur_start = 0
    depth = 0
    i = 0

    def slice_comments(lo: int, hi: int) -> List[Tuple[int, str, str]]:
        res = []
        for idx, pos, txt in comments:
            if lo <= idx < hi or (hi == n and idx == n):
                res.append((idx - lo, pos, txt))
        return res

    # Find top-level function spans: scan for `{` at depth 0 preceded by `)`
    func_spans: List[Tuple[int, int, str]] = []
    stmt_start = 0
    while i < n:
        tok = tokens[i]
        if depth == 0:
            if tok == "{":
                # Check if preceded by `)` -> function definition!
                if i > 0 and tokens[i - 1] == ")":
                    # Find function name before matching `(`
                    pdepth = 0
                    j = i - 1
                    while j >= stmt_start:
                        if tokens[j] == ")":
                            pdepth += 1
                        elif tokens[j] == "(":
                            pdepth -= 1
                            if pdepth == 0:
                                break
                        j -= 1
                    fn_name = tokens[j - 1] if j > stmt_start and _IDENT_RE.fullmatch(tokens[j - 1]) else ""
                    if fn_name and fn_name not in GLUE_ALL:
                        name_start = j - 1
                        if name_start > stmt_start and tokens[name_start - 1] == "~":
                            name_start -= 1
                        while (
                            name_start - 2 >= stmt_start
                            and tokens[name_start - 1] == "::"
                            and _IDENT_RE.fullmatch(tokens[name_start - 2])
                        ):
                            name_start -= 2
                        fn_name = "".join(tokens[name_start:j])
                        # Scan to matching `}`
                        end_i = i
                        d = 0
                        while end_i < n:
                            if tokens[end_i] == "{":
                                d += 1
                            elif tokens[end_i] == "}":
                                d -= 1
                                if d == 0:
                                    end_i += 1
                                    break
                            end_i += 1
                        func_spans.append((stmt_start, end_i, fn_name))
                        i = end_i
                        stmt_start = i
                        continue
                depth += 1
            elif tok == ";" or tok.startswith("#"):
                stmt_start = i + 1
        else:
            if tok == "{":
                depth += 1
            elif tok == "}":
                depth -= 1
                if depth == 0:
                    # e.g. struct { ... } x; wait for `;`
                    pass
        i += 1

    if not func_spans:
        blocks.append(("preamble", list(tokens), slice_comments(0, n)))
        return blocks

    first_fn_start = func_spans[0][0]
    if first_fn_start > 0:
        blocks.append(("preamble", list(tokens[0:first_fn_start]), slice_comments(0, first_fn_start)))
    cur_start = first_fn_start
    for f_lo, f_hi, fn_name in func_spans:
        if f_lo > cur_start:
            # Attach inter-function declarations to preamble or previous block
            if blocks and blocks[0][0] == "preamble":
                pass
            blocks.append((f"preamble_{cur_start}", list(tokens[cur_start:f_lo]), slice_comments(cur_start, f_lo)))
        blocks.append((fn_name, list(tokens[f_lo:f_hi]), slice_comments(f_lo, f_hi)))
        cur_start = f_hi
    if cur_start < n:
        blocks.append((f"preamble_{cur_start}", list(tokens[cur_start:n]), slice_comments(cur_start, n)))
    return blocks


def encode_recipe(
    binary: BinaryImage,
    ghidra_lift: Dict[str, Any],
    pre_dir: Path,
    *,
    human_dir: Optional[Path] = None,
    units: Optional[Sequence[str]] = None,
    func_addr_map: Optional[Dict[str, str]] = None,
    abi_syms: Optional[Set[str]] = None,
    pp_allowed: Optional[Set[str]] = None,
    use_td16: bool = False,
    header_paths: Optional[Sequence[Path]] = None,
) -> Tuple[Patch, Dict[str, Any], Dict[str, Any]]:
    """Encode a Stage 1 `Patch` + Stage 2b `sym` + `cmt` from a pre-humanized (and optional humanized) C tree."""
    lookup = _BinaryLookup(binary)
    use_real_mode_linear = (binary.kind == "mz") or ("Real Mode" in str(ghidra_lift.get("language", "")))

    gh_by_addr: Dict[str, Tuple[str, List[str]]] = {}
    gh_by_lin: Dict[int, Tuple[str, List[str]]] = {}
    for f in ghidra_lift.get("functions", []):
        entry = str(f["entry"]).lower()
        toks = tokenize_c(f["c"])
        gh_by_addr[entry] = (entry, toks)
        if use_real_mode_linear:
            lin = real_mode_linear(entry)
            if lin is not None:
                gh_by_lin[lin] = (entry, toks)

    if units is None:
        files = sorted(
            p.name for p in pre_dir.iterdir()
            if p.is_file() and p.suffix.lower() in (".h", ".c", ".cc", ".cpp", ".cxx", ".hpp")
        )
    else:
        files = list(units)

    addr_map = {k: v.lower() for k, v in (func_addr_map or {}).items()}
    patch_units: List[UnitPatch] = []
    block_tok_lines: Dict[Tuple[str, str], Tuple[List[str], List[int]]] = {}

    for fname in files:
        pre_path = pre_dir / fname
        pre_src = pre_path.read_text("latin1")
        pre_toks, _ = _lex_c_with_comments(pre_src)
        blocks = _split_unit_blocks(pre_toks, [])

        u_blocks: List[PatchBlock] = []
        preamble_index = 0
        for bname, btoks, _ in blocks:
            addr = addr_map.get(bname, addr_map.get(bname.rsplit("::", 1)[-1]))
            if bname == "preamble" or bname.startswith("preamble_") or addr is None:
                ops = encode_function_ops([], btoks, binary, abi_syms=abi_syms, pp_allowed=pp_allowed, lookup=lookup)
                pb = PatchBlock(kind="preamble", name=_preamble_name(preamble_index), ops=ops)
                preamble_index += 1
            else:
                found = gh_by_addr.get(addr)
                if found is None and use_real_mode_linear:
                    lin = real_mode_linear(addr)
                    if lin is not None:
                        found = gh_by_lin.get(lin)
                if found is None:
                    raise TokenDriftError(f"Ghidra lift missing function {bname} at {addr}")
                canon_addr, gtoks = found
                gsha = tokens_sha256(gtoks)
                ops = encode_function_ops(gtoks, btoks, binary, abi_syms=abi_syms, pp_allowed=pp_allowed, lookup=lookup)
                # Keep qualified names and PE32 export names out of function anchors.
                block_name = bname
                if "::" in bname or (
                    binary.kind == "pe32" and not (bname.startswith("fn_") and _slot_op_for_ident(bname))
                ):
                    block_name = f"addr:{canon_addr}"
                pb = PatchBlock(kind="func", name=block_name, addr=canon_addr, ghidra_tokens_sha256=gsha, ops=ops)
            u_blocks.append(pb)
            _, tlines = detokenize_auto(btoks)
            block_tok_lines[(fname, pb.name)] = (btoks, tlines)

        patch_units.append(UnitPatch(filename=fname, blocks=u_blocks))

    minimum_version = "byo-replay>=1.1.0" if binary.kind == "pe32" else ""
    for unit in patch_units:
        for block in unit.blocks:
            for op in block.ops:
                if (
                    op.startswith("wstrn:")
                    or (op.startswith("imm:") and op.split(":")[-2] in _NEW_IMM_TYPES)
                    or (op.startswith("pp:") and any(
                        pattern.fullmatch(op[3:].replace("%20", " ")) for pattern in _NEW_PP_PATTERNS
                    ))
                ):
                    minimum_version = "byo-replay>=1.3.0"
                elif minimum_version != "byo-replay>=1.3.0" and op.startswith(("strc:", "wstr:")):
                    minimum_version = "byo-replay>=1.2.0"
    patch = Patch(
        lifter=str(ghidra_lift.get("lifter", "ghidra-12.2-PUBLIC")),
        sleigh=str(ghidra_lift.get("language", "x86:LE:16:Protected Mode:default")),
        decompiler_opts=f"style=decompile;preset={ghidra_lift.get('cspec', 'default')}",
        binary_sha256=binary.raw_sha256,
        unpacked_img_sha256=binary.unpacked_img_sha256 if binary.kind == "mz" and binary.pklite_info else "",
        units=patch_units,
        min_engine_version=minimum_version,
    )

    # Stage 2a baseline (to ensure 0 Stage-2a duplicates in Stage 2b .sym)
    s2a_map: Dict[str, Any] = {}
    if use_td16 or header_paths:
        s2a_map, _ = build_stage2a_sym_map(
            patch,
            td16=binary.td16 if use_td16 else None,
            header_paths=header_paths,
        )

    sym_out: Dict[str, Any] = {
        "schema": "byo-sym-v1",
        "functions": {},
        "globals": {},
        "structs": {},
        "fields": {},
        "locals": {},
        "labels": {},
    }
    comments_out: List[Dict[str, Any]] = []

    if human_dir is not None:
        for fname in files:
            hpath = human_dir / fname
            if not hpath.exists():
                continue
            htoks, hcmts = _lex_c_with_comments(hpath.read_text("latin1"))
            hblocks = _split_unit_blocks(htoks, hcmts)
            p_unit = next(u for u in patch_units if u.filename == fname)
            if len(hblocks) != len(p_unit.blocks):
                continue
            for pb, (_hname, hbtoks, hbcmts) in zip(p_unit.blocks, hblocks):
                pbtoks, tlines = block_tok_lines[(fname, pb.name)]
                if len(pbtoks) == len(hbtoks):
                    for pt, ht in zip(pbtoks, hbtoks):
                        if pt == ht or not _IDENT_RE.fullmatch(pt) or not _IDENT_RE.fullmatch(ht):
                            continue
                        if re.fullmatch(r"fn_\d+", pt):
                            if s2a_map.get("functions", {}).get(pt) != ht:
                                sym_out["functions"][pt] = ht
                        elif re.fullmatch(r"g_[0-9a-f]{4,8}", pt):
                            if s2a_map.get("globals", {}).get(pt) != ht:
                                sym_out["globals"][pt] = ht
                        elif re.fullmatch(r"s\d+", pt):
                            if s2a_map.get("structs", {}).get(pt) != ht:
                                sym_out["structs"][pt] = ht
                        elif re.fullmatch(r"f\d+", pt):
                            if s2a_map.get("fields", {}).get(pt) != ht:
                                sym_out["fields"][pt] = ht
                        elif re.fullmatch(r"v\d+", pt):
                            if s2a_map.get("locals", {}).get(pb.name, {}).get(pt) != ht:
                                sym_out["locals"].setdefault(pb.name, {})[pt] = ht
                        elif re.fullmatch(r"L\d+", pt):
                            if s2a_map.get("labels", {}).get(pb.name, {}).get(pt) != ht:
                                sym_out["labels"].setdefault(pb.name, {})[pt] = ht

                max_line = (max(tlines) + 1) if tlines else 0
                for tok_idx, cpos, ctxt in hbcmts:
                    if tok_idx < len(tlines):
                        loff = tlines[tok_idx]
                    else:
                        loff = max_line
                    comments_out.append(
                        {
                            "file": fname,
                            "fn": pb.name,
                            "line_offset": loff,
                            "pos": cpos,
                            "text": ctxt,
                        }
                    )

    cmt_out = {
        "schema": "byo-cmt-v1",
        "total_comments": len(comments_out),
        "comments": comments_out,
    }
    return patch, sym_out, cmt_out
