"""Strict Zero-IP / Zero-Encryption Auditor, Canary Suite, and Drift Tester (`byo_replay.inspector`).

Audits `*.tmpatch`, `*.sym`, and `*.cmt` recipes for:
  - 0 encryption (pure printable ASCII only)
  - 0 hidden bits (every op strictly matches the closed grammar)
  - 0 raw string literals in `*.tmpatch`
  - 0 arbitrary numeric constants in `*.tmpatch`
  - 0 unapproved identifiers in `*.tmpatch`
  - 0 code lines in `*.sym` and `*.cmt`
  - Warnings if `*.cmt` contains suspiciously long verbatim quoted/game strings
"""
from __future__ import annotations

import copy
import gzip
import json
import re
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Set, Tuple

from .codec import (
    BinaryImage,
    CodecError,
    GLUE_CTRL,
    GLUE_OPS,
    GLUE_TYPES,
    TokenDriftError,
    decode_op,
    decode_patch,
    is_safe_pp_directive,
    parse_float_token,
    parse_int_token,
    parse_patch,
    parse_string_chunks,
    parse_wide_string_offset,
    parse_wide_string_slice,
    real_mode_linear,
    slot_ident,
    tokenize_c,
    valid_imm_format,
)

_IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
_PURE_CMT_RE = re.compile(r"^(?:/\*[\s\S]*?\*/|//[^\n]*)$")
_QUOTED_LIT_RE = re.compile(r'"(?:\\.|[^"\\]){40,}"')


def audit_tmpatch(
    patch_text: str,
    ghidra_lift: Optional[Dict[str, Any]] = None,
    abi_syms: Optional[Set[str]] = None,
    pp_allowed: Optional[Set[str]] = None,
    orig_c_bytes: Optional[int] = None,
    binary: Optional[BinaryImage] = None,
) -> Dict[str, Any]:
    """Audit a `*.tmpatch` file for strict Zero-IP and Zero-Encryption compliance."""
    errors: List[str] = []
    warnings: List[str] = []
    raw_bytes = patch_text.encode("utf-8")
    gzip_bytes = len(gzip.compress(raw_bytes, compresslevel=9))

    # 1. Pure printable ASCII check (zero encryption / zero binary blobs)
    non_ascii = 0
    for idx, ch in enumerate(patch_text):
        oc = ord(ch)
        if ch not in ("\n", "\r", "\t") and not (32 <= oc <= 126):
            non_ascii += 1
            errors.append(f"Non-ASCII byte 0x{oc:02x} at char offset {idx}")
            break

    try:
        patch = parse_patch(patch_text)
    except CodecError as exc:
        return {
            "ok": False,
            "encrypted": non_ascii > 0,
            "hidden_bits": 0,
            "errors": errors + [str(exc)],
            "warnings": warnings,
            "raw_bytes": len(raw_bytes),
            "gzip_bytes": gzip_bytes,
        }

    if not re.fullmatch(r"[0-9a-f]{64}", patch.binary_sha256):
        errors.append(f"Invalid binary_sha256: {patch.binary_sha256!r}")
    if patch.unpacked_img_sha256 and not re.fullmatch(r"[0-9a-f]{64}", patch.unpacked_img_sha256):
        errors.append(f"Invalid unpacked_img_sha256: {patch.unpacked_img_sha256!r}")

    gh_by_addr: Dict[str, List[str]] = {}
    gh_by_lin: Dict[int, List[str]] = {}
    use_lin = "Real Mode" in patch.sleigh
    if ghidra_lift is not None:
        for f in ghidra_lift.get("functions", []):
            entry = str(f["entry"]).lower()
            toks = tokenize_c(f["c"])
            gh_by_addr[entry] = toks
            if use_lin:
                lin = real_mode_linear(entry)
                if lin is not None:
                    gh_by_lin[lin] = toks

    counts = {
        "total_out_tokens": 0,
        "num_ops": 0,
        "tok_ghidra_runs": 0,
        "tok_ghidra_copies": 0,
        "tok_ghidra_fmt": 0,
        "tok_binary_str": 0,
        "tok_binary_imm": 0,
        "tok_binary_exp": 0,
        "tok_slots": 0,
        "tok_abi": 0,
        "tok_glue_ops": 0,
        "tok_glue_types": 0,
        "tok_glue_ctrl": 0,
        "tok_glue_pp": 0,
        "tok_nl": 0,
        "string_literals": 0,
        "arbitrary_nums": 0,
        "unapproved_ids": 0,
        "hidden_bits": 0,
        "func_blocks": 0,
        "ctrl_from_ghidra": 0,
    }

    for u in patch.units:
        for b in u.blocks:
            gtoks: List[str] = []
            if b.kind == "func":
                counts["func_blocks"] += 1
                if not re.fullmatch(r"[0-9a-f]{16}", b.ghidra_tokens_sha256):
                    errors.append(
                        f"{b.name}: invalid ghidra_tokens_sha256 {b.ghidra_tokens_sha256!r}"
                    )
                gtoks = gh_by_addr.get(b.addr, [])
                if not gtoks and use_lin:
                    lin = real_mode_linear(b.addr)
                    if lin is not None:
                        gtoks = gh_by_lin.get(lin, [])

            for pos, op in enumerate(b.ops):
                counts["num_ops"] += 1
                if op == "nl":
                    counts["tok_nl"] += 1
                    continue
                if op.startswith("nl:"):
                    if not re.fullmatch(r"nl:[1-9][0-9]?", op) or not (1 <= int(op[3:]) <= 64):
                        errors.append(f"{b.name}[{pos}]: invalid nl op {op!r}")
                    counts["tok_nl"] += 1
                    continue
                if op.startswith("r:"):
                    m = re.fullmatch(r"r:(\d+),(\d+)", op)
                    if not m or int(m.group(2)) < 2:
                        errors.append(f"{b.name}[{pos}]: malformed run {op!r}")
                        continue
                    s, L = int(m.group(1)), int(m.group(2))
                    counts["tok_ghidra_runs"] += L
                    counts["total_out_tokens"] += L
                    if gtoks and s + L <= len(gtoks):
                        counts["ctrl_from_ghidra"] += sum(
                            1 for t in gtoks[s : s + L] if t in GLUE_CTRL
                        )
                    continue
                if op.startswith("c:"):
                    m = re.fullmatch(r"c:(\d+)", op)
                    if not m:
                        errors.append(f"{b.name}[{pos}]: malformed copy {op!r}")
                        continue
                    idx = int(m.group(1))
                    counts["tok_ghidra_copies"] += 1
                    counts["total_out_tokens"] += 1
                    if gtoks and idx < len(gtoks) and gtoks[idx] in GLUE_CTRL:
                        counts["ctrl_from_ghidra"] += 1
                    continue
                if op.startswith("f:"):
                    m = re.fullmatch(r"f:(\d+):(dec|hex|char|long|ulong)", op)
                    if not m:
                        errors.append(f"{b.name}[{pos}]: malformed fmt {op!r}")
                        continue
                    counts["tok_ghidra_fmt"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if op.startswith("str:"):
                    if not re.fullmatch(r"str:(?:\d+:)?[0-9a-f]+", op):
                        errors.append(f"{b.name}[{pos}]: malformed str {op!r}")
                        continue
                    counts["tok_binary_str"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if op.startswith("strn:"):
                    if not re.fullmatch(r"strn:(?:\d+:)?[0-9a-f]+:\d+", op):
                        errors.append(f"{b.name}[{pos}]: malformed strn {op!r}")
                        continue
                    counts["tok_binary_str"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if op.startswith(("strc:", "wstr:", "wstrn:")):
                    try:
                        if binary is not None:
                            decode_op(op, [], binary)
                        elif op.startswith("strc:"):
                            parse_string_chunks(op)
                        elif op.startswith("wstrn:"):
                            parse_wide_string_slice(op)
                        else:
                            parse_wide_string_offset(op)
                    except CodecError as exc:
                        errors.append(f"{b.name}[{pos}]: {exc}")
                        continue
                    counts["tok_binary_str"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if op.startswith("imm:"):
                    parts = op[4:].split(":")
                    valid_seg = (
                        len(parts) == 4
                        and parts[0].isdigit()
                        and re.fullmatch(r"[0-9a-f]+", parts[1])
                        and valid_imm_format(parts[2], parts[3])
                    )
                    valid_flat = (
                        len(parts) == 3
                        and re.fullmatch(r"[0-9a-f]+", parts[0])
                        and valid_imm_format(parts[1], parts[2])
                    )
                    if not (valid_seg or valid_flat):
                        errors.append(f"{b.name}[{pos}]: malformed imm {op!r}")
                        continue
                    if binary is not None:
                        try:
                            decode_op(op, [], binary)
                        except CodecError as exc:
                            errors.append(f"{b.name}[{pos}]: {exc}")
                            continue
                    counts["tok_binary_imm"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if op.startswith("imm32:"):
                    if not re.fullmatch(
                        r"imm32:\d+:[0-9a-f]+:[0-9a-f]+:(dec|hex|char|long|ulong)", op
                    ):
                        errors.append(f"{b.name}[{pos}]: malformed imm32 {op!r}")
                        continue
                    counts["tok_binary_imm"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if op.startswith("arr:"):
                    parts = op[4:].split(":")
                    if (
                        len(parts) != 4
                        or not re.fullmatch(r"[0-9a-f]+", parts[0])
                        or not parts[1].isdigit()
                        or not valid_imm_format(parts[2], parts[3])
                    ):
                        errors.append(f"{b.name}[{pos}]: malformed arr {op!r}")
                        continue
                    cnt = int(parts[1])
                    counts["tok_binary_imm"] += cnt
                    counts["total_out_tokens"] += cnt
                    continue
                if op.startswith("exp:"):
                    if not re.fullmatch(r"exp:\d+", op):
                        errors.append(f"{b.name}[{pos}]: malformed exp {op!r}")
                        continue
                    counts["tok_binary_exp"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if slot_ident(op) is not None:
                    counts["tok_slots"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if op.startswith("abi:"):
                    sym = op[4:]
                    if not _IDENT_RE.fullmatch(sym):
                        counts["unapproved_ids"] += 1
                        errors.append(f"{b.name}[{pos}]: invalid ABI identifier {sym!r}")
                    elif abi_syms is not None and sym not in abi_syms:
                        counts["unapproved_ids"] += 1
                        errors.append(f"{b.name}[{pos}]: unapproved ABI symbol {sym!r}")
                    counts["tok_abi"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                if op.startswith("g:"):
                    tok = op[2:]
                    counts["total_out_tokens"] += 1
                    if tok in GLUE_OPS:
                        counts["tok_glue_ops"] += 1
                    elif tok in GLUE_TYPES:
                        counts["tok_glue_types"] += 1
                    elif tok in GLUE_CTRL:
                        counts["tok_glue_ctrl"] += 1
                    else:
                        if tok.startswith(('"', "'")):
                            counts["string_literals"] += 1
                        elif parse_int_token(tok) is not None or parse_float_token(tok) is not None:
                            counts["arbitrary_nums"] += 1
                        else:
                            counts["unapproved_ids"] += 1
                        errors.append(f"{b.name}[{pos}]: forbidden glue token {tok!r}")
                    continue
                if op.startswith("pp:"):
                    d = op[3:].replace("%20", " ")
                    if not is_safe_pp_directive(d, pp_allowed=pp_allowed):
                        errors.append(f"{b.name}[{pos}]: forbidden pp directive {d!r}")
                    counts["tok_glue_pp"] += 1
                    counts["total_out_tokens"] += 1
                    continue
                counts["hidden_bits"] += 1
                errors.append(f"{b.name}[{pos}]: unknown op {op!r}")

    if abi_syms is None and counts["tok_abi"] > 0:
        warnings.append(
            "No SDK/CRT ABI allowlist provided (--abi-cache / --abi-headers); "
            "verified abi: identifier syntax only."
        )

    tot = counts["total_out_tokens"]
    tok_ghidra = counts["tok_ghidra_runs"] + counts["tok_ghidra_copies"] + counts["tok_ghidra_fmt"]
    tok_binary = counts["tok_binary_str"] + counts["tok_binary_imm"] + counts["tok_binary_exp"]
    tok_gh_bin = tok_ghidra + tok_binary
    tok_glue = (
        counts["tok_glue_ops"]
        + counts["tok_glue_types"]
        + counts["tok_glue_ctrl"]
        + counts["tok_glue_pp"]
    )
    pct = lambda k: round(100.0 * k / tot, 2) if tot else 0.0
    total_ctrl = counts["ctrl_from_ghidra"] + counts["tok_glue_ctrl"]

    return {
        "ok": len(errors) == 0,
        "errors": errors[:20],
        "warnings": warnings,
        "encrypted": non_ascii > 0,
        "hidden_bits": counts["hidden_bits"],
        "string_literals": counts["string_literals"],
        "arbitrary_nums": counts["arbitrary_nums"],
        "unapproved_ids": counts["unapproved_ids"],
        "raw_bytes": len(raw_bytes),
        "gzip_bytes": gzip_bytes,
        "bits_per_c_byte": round((len(raw_bytes) * 8.0) / orig_c_bytes, 3) if orig_c_bytes else None,
        "gzip_bits_per_c_byte": (
            round((gzip_bytes * 8.0) / orig_c_bytes, 3) if orig_c_bytes else None
        ),
        "tok_ghidra": tok_ghidra,
        "tok_binary": tok_binary,
        "tok_ghidra_plus_binary": tok_gh_bin,
        "tok_glue_total": tok_glue,
        "pct_from_ghidra": pct(tok_ghidra),
        "pct_from_binary": pct(tok_binary),
        "pct_from_ghidra_plus_binary": pct(tok_gh_bin),
        "pct_slots": pct(counts["tok_slots"]),
        "pct_abi": pct(counts["tok_abi"]),
        "pct_glue": pct(tok_glue),
        "pct_ctrl_from_ghidra": (
            round(100.0 * counts["ctrl_from_ghidra"] / total_ctrl, 2) if total_ctrl else 100.0
        ),
        "counts": counts,
    }


def audit_sym(sym_text: str) -> Dict[str, Any]:
    """Audit a `*.sym` file: must be pure identifier-to-identifier mappings (0 code lines)."""
    errors: List[str] = []
    raw_bytes = sym_text.encode("utf-8")
    gzip_bytes = len(gzip.compress(raw_bytes, compresslevel=9))
    try:
        data = json.loads(sym_text)
    except json.JSONDecodeError as exc:
        return {
            "ok": False,
            "errors": [f"Invalid JSON in .sym: {exc}"],
            "code_lines": 1,
            "raw_bytes": len(raw_bytes),
            "gzip_bytes": gzip_bytes,
        }

    for sec in ("functions", "globals", "structs", "fields"):
        for k, v in data.get(sec, {}).items():
            if not _IDENT_RE.fullmatch(str(k)) or not _IDENT_RE.fullmatch(str(v)):
                errors.append(f"sym.{sec}: non-identifier entry {k!r} -> {v!r}")

    _fn_key_re = re.compile(r"^(?:[A-Za-z_][A-Za-z0-9_]*|addr:[0-9a-fA-F:]+)$")

    local_count = 0
    for fn, mp in data.get("locals", {}).items():
        if not _fn_key_re.fullmatch(str(fn)):
            errors.append(f"sym.locals: invalid fn {fn!r}")
        for k, v in mp.items():
            local_count += 1
            if not _IDENT_RE.fullmatch(str(k)) or not _IDENT_RE.fullmatch(str(v)):
                errors.append(f"sym.locals.{fn}: non-identifier {k!r} -> {v!r}")

    label_count = 0
    for fn, mp in data.get("labels", {}).items():
        if not _fn_key_re.fullmatch(str(fn)):
            errors.append(f"sym.labels: invalid fn {fn!r}")
        for k, v in mp.items():
            label_count += 1
            if not _IDENT_RE.fullmatch(str(k)) or not _IDENT_RE.fullmatch(str(v)):
                errors.append(f"sym.labels.{fn}: non-identifier {k!r} -> {v!r}")

    return {
        "ok": len(errors) == 0,
        "errors": errors[:20],
        "code_lines": 0 if len(errors) == 0 else len(errors),
        "raw_bytes": len(raw_bytes),
        "gzip_bytes": gzip_bytes,
        "counts": {
            "functions": len(data.get("functions", {})),
            "globals": len(data.get("globals", {})),
            "structs": len(data.get("structs", {})),
            "fields": len(data.get("fields", {})),
            "locals": local_count,
            "labels": label_count,
        },
    }


def _extract_long_binary_strings(binary: BinaryImage, min_len: int = 40) -> Set[str]:
    """Extract printable ASCII strings >= `min_len` from the user's binary for verbatim-paste warnings."""
    buf = binary.unpacked_img if binary.unpacked_img else binary.raw_bytes
    return {
        m.group(0).decode("ascii")
        for m in re.finditer(rb"[\x20-\x7e]{%d,}" % min_len, buf)
    }


def audit_cmt(
    cmt_text: str,
    binary: Optional[BinaryImage] = None,
    long_quote_threshold: int = 40,
) -> Dict[str, Any]:
    """Audit a `*.cmt` file: must contain pure C comments only (0 code lines).

    Also emits non-fatal warnings if any comment contains suspiciously long
    verbatim quoted strings (`>= long_quote_threshold` chars) or verbatim
    game strings matching the target binary.
    """
    errors: List[str] = []
    warnings: List[str] = []
    raw_bytes = cmt_text.encode("utf-8")
    gzip_bytes = len(gzip.compress(raw_bytes, compresslevel=9))
    try:
        data = json.loads(cmt_text)
    except json.JSONDecodeError as exc:
        return {
            "ok": False,
            "errors": [f"Invalid JSON in .cmt: {exc}"],
            "warnings": [],
            "code_lines": 1,
            "raw_bytes": len(raw_bytes),
            "gzip_bytes": gzip_bytes,
        }

    bin_strings = _extract_long_binary_strings(binary, min_len=long_quote_threshold) if binary else set()
    quote_re = re.compile(r'"(?:\\.|[^"\\\n])*"')

    by_file: Dict[str, int] = {}
    for idx, entry in enumerate(data.get("comments", [])):
        if set(entry.keys()) != {"file", "fn", "line_offset", "pos", "text"}:
            errors.append(f"cmt[{idx}]: unexpected keys {set(entry.keys())}")
            continue
        if entry["pos"] not in ("above", "eol"):
            errors.append(f"cmt[{idx}]: invalid pos {entry['pos']!r}")
        if not isinstance(entry["line_offset"], int) or entry["line_offset"] < 0:
            errors.append(f"cmt[{idx}]: invalid line_offset {entry['line_offset']!r}")
        txt = str(entry["text"])
        if not _PURE_CMT_RE.fullmatch(txt):
            errors.append(f"cmt[{idx}]: text is not a pure C comment: {txt[:60]!r}")
        elif txt.startswith("/*") and txt.find("*/") != len(txt) - 2:
            errors.append(f"cmt[{idx}]: code outside /* ... */ comment delimiter: {txt[:60]!r}")
        else:
            # Check for suspiciously long verbatim quoted strings (scanning paired quotes left-to-right)
            long_match = next(
                (m for m in quote_re.finditer(txt) if len(m.group(0)) - 2 >= long_quote_threshold),
                None,
            )
            if long_match is not None:
                warnings.append(
                    f"cmt[{idx}] ({entry['file']}:{entry['fn']}): suspiciously long quoted string "
                    f"({len(long_match.group(0)) - 2} chars): {long_match.group(0)[:50]!r}..."
                )
            elif bin_strings:
                for bstr in bin_strings:
                    if bstr in txt:
                        warnings.append(
                            f"cmt[{idx}] ({entry['file']}:{entry['fn']}): matches binary string "
                            f"verbatim ({len(bstr)} chars): {bstr[:50]!r}..."
                        )
                        break

        by_file[entry["file"]] = by_file.get(entry["file"], 0) + 1

    return {
        "ok": len(errors) == 0,
        "errors": errors[:20],
        "warnings": warnings[:20],
        "warning_count": len(warnings),
        "code_lines": 0 if len(errors) == 0 else len(errors),
        "raw_bytes": len(raw_bytes),
        "gzip_bytes": gzip_bytes,
        "total_comments": len(data.get("comments", [])),
        "by_file": by_file,
    }


def run_canaries(
    patch_text: str,
    sym_text: Optional[str] = None,
    cmt_text: Optional[str] = None,
    ghidra_lift: Optional[Dict[str, Any]] = None,
    abi_syms: Optional[Set[str]] = None,
    pp_allowed: Optional[Set[str]] = None,
) -> List[Dict[str, Any]]:
    """Run the 6-canary negative-control suite proving Zero-IP auditor teeth."""
    results: List[Dict[str, Any]] = []
    anchor = "endfunc" if "endfunc" in patch_text else "endpreamble"
    pos = patch_text.index(anchor)

    # Ensure we have an ABI allowlist for the unapproved_game_ident canary
    canary_abi = abi_syms if abi_syms is not None else {"printf", "strcpy", "main"}

    def inject_patch(name: str, bad_op: str, use_abi: Optional[Set[str]] = abi_syms) -> None:
        mutated = patch_text[:pos] + bad_op + "\n" + patch_text[pos:]
        res = audit_tmpatch(mutated, ghidra_lift=ghidra_lift, abi_syms=use_abi, pp_allowed=pp_allowed)
        results.append(
            {
                "canary": name,
                "rejected": not res["ok"],
                "reason": res["errors"][0] if res["errors"] else "NOT REJECTED!",
            }
        )

    inject_patch("raw_string_literal", 'g:"SECRET_GAME_STRING"')
    inject_patch("arbitrary_numeric_const", "g:42")
    inject_patch("unapproved_game_ident", "abi:__unapproved_secret_game_fn__", use_abi=canary_abi)
    inject_patch("non_ascii_encrypted_blob", "\x80")

    if sym_text is not None:
        bad_sym = json.loads(sym_text)
        bad_sym.setdefault("functions", {})["fn_0"] = "int x = 1;"
        res_s = audit_sym(json.dumps(bad_sym))
        results.append(
            {
                "canary": "sym_c_code_injection",
                "rejected": not res_s["ok"],
                "reason": res_s["errors"][0] if res_s["errors"] else "NOT REJECTED!",
            }
        )

    if cmt_text is not None:
        bad_cmt = json.loads(cmt_text)
        bad_cmt.setdefault("comments", []).append(
            {
                "file": "TEST.C",
                "fn": "preamble",
                "line_offset": 0,
                "pos": "above",
                "text": "if (x) return 1;",
            }
        )
        res_c = audit_cmt(json.dumps(bad_cmt))
        results.append(
            {
                "canary": "cmt_c_code_injection",
                "rejected": not res_c["ok"],
                "reason": res_c["errors"][0] if res_c["errors"] else "NOT REJECTED!",
            }
        )

    return results


def run_drift_test(
    patch_text: str,
    ghidra_lift: Dict[str, Any],
    binary: BinaryImage,
    abi_syms: Optional[Set[str]] = None,
    pp_allowed: Optional[Set[str]] = None,
) -> Dict[str, Any]:
    """Mutate 1 single token in Ghidra's output for the first patched function and verify TokenDriftError."""
    patch = parse_patch(patch_text)
    first_addr = None
    for u in patch.units:
        for b in u.blocks:
            if b.kind == "func":
                first_addr = b.addr
                break
        if first_addr:
            break
    if first_addr is None:
        return {"rejected": False, "error": "No func blocks in patch to drift-test"}

    drifted = copy.deepcopy(ghidra_lift)
    use_lin = ("Real Mode" in patch.sleigh) or (binary.kind == "mz")
    target_lin = real_mode_linear(first_addr) if use_lin else None
    mutated = False
    for f in drifted.get("functions", []):
        entry = str(f["entry"]).lower()
        if entry == first_addr or (
            target_lin is not None and real_mode_linear(entry) == target_lin
        ):
            f["c"] = f["c"] + " ;"
            mutated = True
            break
    if not mutated:
        return {"rejected": False, "error": f"Could not find function {first_addr} in ghidra_lift"}

    try:
        decode_patch(patch_text, drifted, binary, abi_syms=abi_syms, pp_allowed=pp_allowed)
        return {"rejected": False, "error": "DRIFT NOT REJECTED!"}
    except TokenDriftError as exc:
        return {"rejected": True, "error": str(exc)}


def resolve_recipe_files(paths: Sequence[Path]) -> Dict[str, Optional[Path]]:
    """Locate `*.tmpatch`, `*.sym`, and `*.cmt` from a directory or explicit file list."""
    found: Dict[str, Optional[Path]] = {"tmpatch": None, "sym": None, "cmt": None}
    for p in paths:
        if p.is_dir():
            for ext, key in ((".tmpatch", "tmpatch"), (".sym", "sym"), (".cmt", "cmt")):
                matches = sorted(p.glob(f"*{ext}"))
                if matches and found[key] is None:
                    found[key] = matches[0]
        elif p.is_file():
            suf = p.suffix.lower()
            if suf == ".tmpatch":
                found["tmpatch"] = p
            elif suf == ".sym":
                found["sym"] = p
            elif suf == ".cmt":
                found["cmt"] = p
    return found


def audit_recipe(
    paths: Sequence[Path],
    *,
    ghidra_lift: Optional[Dict[str, Any]] = None,
    binary: Optional[BinaryImage] = None,
    abi_syms: Optional[Set[str]] = None,
    pp_allowed: Optional[Set[str]] = None,
    include_canaries: bool = False,
) -> Dict[str, Any]:
    """Run full Zero-IP audit across all discovered recipe files (`*.tmpatch`, `*.sym`, `*.cmt`)."""
    files = resolve_recipe_files(paths)
    report: Dict[str, Any] = {
        "ok": True,
        "files": {k: str(v) if v else None for k, v in files.items()},
        "tmpatch": None,
        "sym": None,
        "cmt": None,
        "canaries": None,
        "drift_test": None,
    }

    patch_text: Optional[str] = None
    sym_text: Optional[str] = None
    cmt_text: Optional[str] = None

    if files["tmpatch"] is not None:
        patch_text = files["tmpatch"].read_text("utf-8")
        res_p = audit_tmpatch(
            patch_text,
            ghidra_lift=ghidra_lift,
            abi_syms=abi_syms,
            pp_allowed=pp_allowed,
            binary=binary,
        )
        report["tmpatch"] = res_p
        report["ok"] = report["ok"] and bool(res_p["ok"])

    if files["sym"] is not None:
        sym_text = files["sym"].read_text("utf-8")
        res_s = audit_sym(sym_text)
        report["sym"] = res_s
        report["ok"] = report["ok"] and bool(res_s["ok"])

    if files["cmt"] is not None:
        cmt_text = files["cmt"].read_text("utf-8")
        res_c = audit_cmt(cmt_text, binary=binary)
        report["cmt"] = res_c
        report["ok"] = report["ok"] and bool(res_c["ok"])

    if not any(files.values()):
        report["ok"] = False
        report["error"] = "No *.tmpatch, *.sym, or *.cmt files found"
        return report

    if patch_text is not None and report["tmpatch"]["ok"] and ghidra_lift is not None and binary is not None:
        # Validate the unmodified replay before attributing a failure to token drift.
        try:
            decode_patch(patch_text, ghidra_lift, binary, abi_syms=abi_syms, pp_allowed=pp_allowed)
        except CodecError as exc:
            report["tmpatch"]["ok"] = False
            report["tmpatch"]["errors"].append(str(exc))
            report["ok"] = False
        else:
            drift = run_drift_test(
                patch_text, ghidra_lift, binary, abi_syms=abi_syms, pp_allowed=pp_allowed,
            )
            report["drift_test"] = drift
            report["ok"] = report["ok"] and bool(drift["rejected"])

    if include_canaries and patch_text is not None and report["tmpatch"]["ok"]:
        canaries = run_canaries(
            patch_text,
            sym_text=sym_text,
            cmt_text=cmt_text,
            ghidra_lift=ghidra_lift,
            abi_syms=abi_syms,
            pp_allowed=pp_allowed,
        )
        report["canaries"] = canaries
        report["ok"] = report["ok"] and all(c["rejected"] for c in canaries)

    return report
