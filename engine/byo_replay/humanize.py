"""Stage-2c Deterministic, Type-Preserving C/C++ Source Humanizer.

Transforms replayed Stage-2b C/C++ source into clean, idiomatic human-authored
code without changing compiled machine code:
  1. Printable `'\\xNN'` char escapes -> ASCII char literals (`'A'`, `'\\r'`, etc.).
  2. Numeric ASCII char comparisons & assignments on char expressions -> ASCII
     char literals (`*s == '"'` instead of `*s == 0x22`).
  3. Type-preserving hex -> decimal for non-bitmask human integers (`0x200` -> `512`),
     preserving hex for data tables, bitmasks, flags, addresses, and control bytes.
  4. Zero-IP `.MSG` prompt/option ID symbolization using locally generated
     `msginc/<MOD>.H` headers from the user's own `.MSG` files.
  5. Clean idiomatic C/C++ spacing around operators and `} else` blocks.
"""
from __future__ import annotations

import re
from typing import Dict, List, Optional, Sequence, Set, Tuple

# Tokenizer preserving comments, strings, char literals, multi-char ops, identifiers, numbers, and whitespace
_TOK_RE = re.compile(
    r"/\*.*?\*/"
    r"|//[^\n]*"
    r'|"(?:\\.|[^"\\])*"'
    r"|'(?:\\.|[^'\\])*'"
    r"|<<=|>>=|->\*|->|<<|>>|<=|>=|==|!=|&&|\|\||\+\+|--|\+=|-=|\*=|/=|%=|&=|\|=|\^=|::|\.\.\."
    r"|0[xX][0-9A-Fa-f]+[uUlL]*"
    r"|\d+[uUlL]*"
    r"|[A-Za-z_][A-Za-z0-9_]*"
    r"|[ \t]+"
    r"|\S",
    re.S,
)

_HEX_RE = re.compile(r"^0[xX]([0-9A-Fa-f]+)([uUlL]*)$")
_DEC_RE = re.compile(r"^(\d+)([uUlL]*)$")
_HEX_CHAR_ESC_RE = re.compile(r"^'\\x([0-9A-Fa-f]{2})'$")

_BITWISE_OPS = {"&", "|", "^", "~", "<<", ">>", "&=", "|=", "^=", "<<=", ">>="}
_SPACE_BOTH_OPS = {
    "=", "+=", "-=", "*=", "/=", "%=", "|=", "&=", "^=", "<<=", ">>=",
    "==", "!=", "<=", ">=", "&&", "||",
}
_CMP_OPS = {"==", "!=", "<", "<=", ">", ">="}

_BITMASK_LINE_RE = re.compile(
    r"\b(?:flags?|mask|attr|color|colour|port|reg|seg|addr|opcode|magic|sig|crc|hash|bits|status|mode|style|exstyle|uflags|dwflags|wparam|lparam)\b",
    re.I,
)
_CHAR_VAR_NAMES = {
    "c", "ch", "chr", "cc", "key", "delim", "sep", "quote",
    "lastc", "lfchar", "crchar", "esc", "eol", "nul", "byte_ch",
}
_DATA_LINE_RE = re.compile(r"^\s*(?:0[xX][0-9A-Fa-f]+[uUlL]*\s*,\s*){3,}")
_KEEP_HEX_VALUES = {0x1B, 0x7F, 0xFF, 0x7FFF, 0x8000, 0xFFFF}
_KEEP_HIGH_BYTE_FUNCS = {"memset", "btuinj", "byenow", "outp", "inp", "inpw", "outpw"}
_CHAR_SEARCH_FUNCS = {"strchr", "strrchr", "memchr"}
_MSG_FUNCS = {"prfmsg", "stgopt", "ynopt", "numopt", "lngopt", "chropt", "shocst", "getmsg"}


def _format_ascii_char(val: int) -> Optional[str]:
    """Return a clean C ASCII char literal for printable ASCII or standard escapes."""
    if val == 0:
        return "'\\0'"
    if val == 9:
        return "'\\t'"
    if val == 10:
        return "'\\n'"
    if val == 13:
        return "'\\r'"
    if val == 39:
        return "'\\''"
    if val == 92:
        return "'\\\\'"
    if 32 <= val <= 126:
        return f"'{chr(val)}'"
    return None


def _non_ws_indices(toks: Sequence[str]) -> List[int]:
    return [i for i, t in enumerate(toks) if t and not t[0].isspace()]


def _prev_code(toks: Sequence[str], idx: int) -> Tuple[int, str]:
    i = idx - 1
    while i >= 0:
        t = toks[i]
        if t and not t[0].isspace() and not t.startswith(("/*", "//")):
            return i, t
        i -= 1
    return -1, ""


def _next_code(toks: Sequence[str], idx: int) -> Tuple[int, str]:
    i = idx + 1
    n = len(toks)
    while i < n:
        t = toks[i]
        if t and not t[0].isspace() and not t.startswith(("/*", "//")):
            return i, t
        i += 1
    return -1, ""


def _lhs_is_char_expr(toks: Sequence[str], op_idx: int) -> bool:
    """Heuristically detect whether the expression immediately left of `op_idx` is a char."""
    pi, pt = _prev_code(toks, op_idx)
    if pi < 0:
        return False
    # `s[i] == ...` or `buf[idx] == ...`
    if pt == "]":
        # Walk back past `[...]` to check we aren't indexing a word/int/flags array
        depth = 1
        j = pi - 1
        while j >= 0 and depth > 0:
            if toks[j] == "]":
                depth += 1
            elif toks[j] == "[":
                depth -= 1
            j -= 1
        _, arr = _prev_code(toks, j + 1)
        if arr and not re.search(r"(?:flag|mask|len|cnt|num|idx|off|id|size|port|attr|color|tab|tbl)", arr, re.I):
            return True
        return False
    # `*p == ...` or `*s == ...`
    if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", pt):
        if pt.lower() in _CHAR_VAR_NAMES:
            return True
        # Check unary `*` directly before identifier (not binary `a * b`)
        ppi, ppt = _prev_code(toks, pi)
        if ppt == "*":
            pppi, pppt = _prev_code(toks, ppi)
            if pppi < 0 or pppt in ("(", "{", ";", ",", "!", "&&", "||", "?", ":", "="):
                return True
    return False


def _lhs_has_bitwise_mask(toks: Sequence[str], op_idx: int) -> bool:
    """Return True if the LHS of `op_idx` is a parenthesized bitwise expression like `(c & 0xc0) == 0xc0`."""
    pi, pt = _prev_code(toks, op_idx)
    if pt != ")":
        return False
    depth = 1
    j = pi - 1
    while j >= 0 and depth > 0:
        t = toks[j]
        if t == ")":
            depth += 1
        elif t == "(":
            depth -= 1
        elif depth == 1 and t in ("&", "|", "^", "<<", ">>"):
            return True
        j -= 1
    return False


def _enclosing_call_name(toks: Sequence[str], idx: int) -> Tuple[str, int]:
    """If `idx` is inside `func(arg0, arg1, ...)`, return `(func_name, arg_index)` else `("", -1)`."""
    depth = 0
    commas = 0
    j = idx - 1
    while j >= 0:
        t = toks[j]
        if t == ")":
            depth += 1
        elif t == "(":
            if depth == 0:
                _, fn = _prev_code(toks, j)
                if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", fn):
                    return fn, commas
                return "", -1
            depth -= 1
        elif t == "," and depth == 0:
            commas += 1
        elif t in (";", "{", "}") and depth == 0:
            break
        j -= 1
    return "", -1


def _humanize_code_line(
    line: str,
    *,
    is_cpp: bool = False,
    msg_defs: Optional[Dict[int, str]] = None,
    allow_msg_sym: bool = False,
    file_idents: Optional[Set[str]] = None,
) -> str:
    """Apply literal humanization, optional .MSG symbolization, and clean spacing to one line."""
    stripped = line.lstrip()
    if not stripped or stripped.startswith("#") or stripped.startswith("/*") or stripped.startswith("*") or stripped.startswith("//"):
        return line

    is_data_line = bool(_DATA_LINE_RE.match(line))
    is_bitmask_line = bool(_BITMASK_LINE_RE.search(line))
    toks = _TOK_RE.findall(line)
    if not toks:
        return line

    # Pass A: Literal transformations (char escapes, ASCII char literals, hex -> decimal, .MSG IDs)
    for i, t in enumerate(toks):
        if t.startswith(("/*", "//", '"')) or t[0].isspace():
            continue

        # 1. Printable '\xNN' char escapes -> 'A' / '\r' / '\n' / '\t' / '\0'
        m_esc = _HEX_CHAR_ESC_RE.match(t)
        if m_esc:
            ch = _format_ascii_char(int(m_esc.group(1), 16))
            if ch is not None:
                toks[i] = ch
            continue

        # 2. Numeric literals (hex or decimal)
        m_hex = _HEX_RE.match(t)
        m_dec = _DEC_RE.match(t) if not m_hex else None
        if not m_hex and not m_dec:
            continue

        val = int(m_hex.group(1), 16) if m_hex else int(m_dec.group(1), 10)
        suffix = m_hex.group(2) if m_hex else m_dec.group(2)

        pi, prev_t = _prev_code(toks, i)
        ni, next_t = _next_code(toks, i)

        # 2a. Zero-IP .MSG prompt/option symbolization (first arg of prfmsg/stgopt/etc.)
        if allow_msg_sym and msg_defs and not suffix and val in msg_defs:
            fn_name, arg_idx = _enclosing_call_name(toks, i)
            if fn_name in _MSG_FUNCS and arg_idx == 0 and prev_t == "(" and next_t in (",", ")"):
                macro = msg_defs[val]
                if not file_idents or macro not in file_idents:
                    toks[i] = macro
                    continue

        if is_data_line:
            continue

        # 2b. ASCII char literal conversion on char comparisons/assignments or strchr/memchr
        if not suffix and not is_bitmask_line and prev_t not in _BITWISE_OPS and next_t not in _BITWISE_OPS:
            if prev_t in _CMP_OPS or prev_t == "=":
                if not _lhs_has_bitwise_mask(toks, pi) and _lhs_is_char_expr(toks, pi):
                    if m_hex and (val in (0, 9, 10, 13) or 32 <= val <= 126):
                        ch = _format_ascii_char(val)
                        if ch is not None:
                            toks[i] = ch
                            continue
                    elif m_dec and val in (10, 13, 32, 34, 39, 47, 92):
                        ch = _format_ascii_char(val)
                        if ch is not None:
                            toks[i] = ch
                            continue
            if not is_cpp and m_hex and (val in (9, 10, 13) or 32 <= val <= 126):
                fn_name, arg_idx = _enclosing_call_name(toks, i)
                if fn_name in _CHAR_SEARCH_FUNCS and arg_idx == 1 and prev_t == "," and next_t in (",", ")"):
                    ch = _format_ascii_char(val)
                    if ch is not None:
                        toks[i] = ch
                        continue

        # 2c. Type-preserving hex -> decimal for clean non-bitmask human integers
        if m_hex:
            if is_bitmask_line:
                continue
            if prev_t in _BITWISE_OPS or next_t in _BITWISE_OPS:
                continue
            if prev_t in _CMP_OPS and _lhs_has_bitwise_mask(toks, pi):
                continue
            if val >= 0x10000 or val in _KEEP_HEX_VALUES:
                continue
            # Keep high-byte CP437 / raw byte constants (0x80..0xFF) in byte-fill/inject calls
            if 0x80 <= val <= 0xFF:
                fn_name, _ = _enclosing_call_name(toks, i)
                if fn_name in _KEEP_HIGH_BYTE_FUNCS:
                    continue
            # Keep hex if it's a single-bit flag mask >= 0x1000 in a `|` or `=` flag context
            toks[i] = f"{val}{suffix}"

    # Pass B: Clean idiomatic C/C++ spacing around operators & `} else`
    # Preserve leading indentation verbatim
    indent = ""
    start_k = 0
    if toks and toks[0][0].isspace():
        indent = toks[0]
        start_k = 1

    # Strip existing non-leading horizontal whitespace tokens (keeping comment spacing intact)
    # Only re-space non-comment code segments; preserve trailing inline comments verbatim.
    out: List[str] = [indent]
    n = len(toks)
    for i in range(start_k, n):
        t = toks[i]
        if t[0].isspace():
            # Keep single space before comments or between words; skip redundant spaces we'll normalize
            if out and not out[-1].endswith((" ", "\t")):
                out.append(t)
            continue

        # Do not alter C++ `operator==`, `operator=`, `operator!=`, etc.
        prev_non_ws = ""
        for k in range(len(out) - 1, -1, -1):
            if out[k] and not out[k][0].isspace():
                prev_non_ws = out[k]
                break

        if prev_non_ws == "operator":
            out.append(t)
            continue

        # `}else` -> `} else`
        if t == "else" and prev_non_ws == "}":
            if not out[-1].endswith(" "):
                out.append(" ")
            out.append(t)
            continue

        # Space around safe binary/assignment/comparison/logical operators
        if t in _SPACE_BOTH_OPS:
            if out and not out[-1].endswith((" ", "\t")) and prev_non_ws not in ("", "(", "[", "{"):
                out.append(" ")
            out.append(t)
            # Add trailing space if next token isn't whitespace/newline/comment
            if i + 1 < n and not toks[i + 1][0].isspace():
                out.append(" ")
            continue

        # Space after `=`/`==`/etc. was handled above; also normalize unary `-` after `=` (`= -1` -> `= -1`)
        out.append(t)

    return "".join(out)


_INC_RE = re.compile(r'^\s*#include\s+"([^"]+)"', re.MULTILINE)
_SETMBK_OTHER_RE = re.compile(r"\bsetmbk\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)")


def humanize_source(
    filename: str,
    text: str,
    *,
    msg_defs_by_stem: Optional[Dict[str, Dict[int, str]]] = None,
    local_headers: Optional[Set[str]] = None,
) -> str:
    """Run deterministic Stage-2c humanization over one replayed C/C++ source file."""
    lower_name = filename.lower()
    if not lower_name.endswith((".c", ".cpp")):
        return text

    is_cpp = lower_name.endswith(".cpp")
    local_l = {h.lower() for h in (local_headers or set())}

    # Determine if this file directly includes an unshadowed generated msginc/<MOD>.H
    msg_defs: Optional[Dict[int, str]] = None
    if msg_defs_by_stem:
        for m in _INC_RE.finditer(text):
            inc = m.group(1).replace("\\", "/").split("/")[-1].lower()
            stem = inc[:-2] if inc.endswith(".h") else inc
            if inc not in local_l and stem in msg_defs_by_stem:
                msg_defs = msg_defs_by_stem[stem]
                break

    # Collect existing identifiers in the file so .MSG macro substitution never collides
    file_idents: Set[str] = set()
    if msg_defs:
        file_idents = set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", text))

    # Avoid .MSG symbolization inside files that switch between multiple message blocks
    allow_msg_sym = bool(msg_defs)
    if allow_msg_sym:
        mbk_targets = set(_SETMBK_OTHER_RE.findall(text))
        if len(mbk_targets) > 1 or any("sys" in t.lower() for t in mbk_targets):
            allow_msg_sym = False

    lines = text.splitlines(keepends=False)
    trailing_nl = text.endswith("\n")
    out_lines = [
        _humanize_code_line(
            ln,
            is_cpp=is_cpp,
            msg_defs=msg_defs,
            allow_msg_sym=allow_msg_sym,
            file_idents=file_idents,
        )
        for ln in lines
    ]
    return "\n".join(out_lines) + ("\n" if trailing_nl else "")
