"""Stage 2a Header Pass & Public SDK/CRT ABI Symbol Extractor.

Handles:
  - Extracting prototype parameter names from distributable/BYO `.H` headers
    (`--headers <h1,h2>`) for Stage 2a symbol recovery before Stage 2b `.sym`.
  - Scanning public SDK/CRT header directories (or loading a precomputed JSON
    cache) to build the strict `abi:<sym>` allowlist.
"""
from __future__ import annotations

import json
import re
from pathlib import Path
from typing import Dict, List, Optional, Sequence, Set

_C_TYPE_KEYWORDS: Set[str] = {
    "int", "char", "short", "long", "unsigned", "signed", "void",
    "far", "near", "huge", "_seg", "register", "static", "extern", "const",
    "volatile", "struct", "union", "enum", "sizeof", "typedef", "auto",
    "interrupt", "cdecl", "pascal", "float", "double",
}

_IDENT_RE = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")
_COMMENT_RE = re.compile(r"/\*[\s\S]*?\*/|//[^\n]*")
_PROTO_RE = re.compile(
    r"^[ \t]*(?:extern[ \t]+)?(?:void|int|long|char|short|unsigned[ \t]+\w+|signed[ \t]+\w+)"
    r"[ \t]+(?:(?:interrupt|far|near|cdecl|pascal)[ \t]+)?\*?([A-Za-z_][A-Za-z0-9_]*)"
    r"[ \t]*\(([^;{}]*)\)[ \t]*;",
    re.MULTILINE,
)


def parse_header_proto_params(header_text: str) -> Dict[str, List[str]]:
    """Extract prototype parameter names from a distributable/BYO C header."""
    clean = _COMMENT_RE.sub(" ", header_text)
    out: Dict[str, List[str]] = {}
    for m in _PROTO_RE.finditer(clean):
        fn_name = m.group(1)
        args_str = m.group(2).strip()
        if not args_str or args_str == "void":
            continue
        pnames: List[str] = []
        for arg in args_str.split(","):
            arg = arg.strip()
            ids = re.findall(r"[A-Za-z_][A-Za-z0-9_]*", arg)
            if len(ids) >= 2 and ids[-1] not in _C_TYPE_KEYWORDS:
                pnames.append(ids[-1])
        if pnames:
            out[fn_name] = pnames
    return out


def extract_abi_symbols_from_headers(paths: Sequence[Path]) -> Set[str]:
    """Scan public SDK/CRT header files or directories for approved ABI identifiers."""
    syms: Set[str] = {"main"}
    for p in paths:
        if not p.exists():
            continue
        if p.is_file():
            files = [p]
        else:
            files = list(p.rglob("*.h")) + list(p.rglob("*.H"))
        for fp in files:
            try:
                txt = fp.read_text("latin1", errors="ignore")
                txt = _COMMENT_RE.sub(" ", txt)
                syms.update(_IDENT_RE.findall(txt))
            except OSError:
                continue
    return syms


def load_abi_symbols(
    abi_cache: Optional[Path] = None,
    abi_headers: Optional[Sequence[Path]] = None,
) -> Optional[Set[str]]:
    """Load approved SDK/CRT ABI symbols from JSON cache and/or header directories.

    Returns `None` if neither `abi_cache` nor `abi_headers` was provided.
    """
    if abi_cache is None and not abi_headers:
        return None
    syms: Set[str] = set()
    if abi_cache is not None and abi_cache.exists():
        data = json.loads(abi_cache.read_text("utf-8"))
        if isinstance(data, list):
            syms.update(str(s) for s in data)
        elif isinstance(data, dict) and "symbols" in data:
            syms.update(str(s) for s in data["symbols"])
    if abi_headers:
        syms.update(extract_abi_symbols_from_headers(abi_headers))
    return syms


def discover_nearby_abi_cache(recipe_path: Path) -> Optional[Path]:
    """Auto-discover a precomputed `abi_symbols.json` or `tc30_abi_symbols.json` near a recipe."""
    base = recipe_path if recipe_path.is_dir() else recipe_path.parent
    candidates = [
        base / "abi_symbols.json",
        base / "tc30_abi_symbols.json",
        base.parent / "work" / "abi_symbols.json",
        base.parent / "work" / "tc30_abi_symbols.json",
    ]
    for cand in candidates:
        if cand.exists():
            return cand
    return None
