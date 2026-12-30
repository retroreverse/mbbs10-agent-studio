"""Pure-Python Borland Turbo Debugger 16-bit (`FB52`) Parser & Stage 2a Symbol Mapper.

Parses Borland TD16 (`FB52`) debug tables directly from a 16-bit DOS MZ overlay
tail (or PKLITE-unpacked tail) to recover:
  - Source filenames and exact DOS modification timestamps
  - User functions (names, segment:offset, interrupt/normal class, scopes)
  - DGROUP global variables (names, offsets, types)
  - Typedefs, struct/union tags, and ordered member field names
  - Per-function parameters and local variables (deduplicated & canonically ordered)
  - Line-number correlation tables
"""
from __future__ import annotations

import struct
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Set, Tuple

from .header_pass import parse_header_proto_params


class Td16Error(ValueError):
    """Raised when Borland TD16 (FB52) metadata is absent or malformed."""


def decode_dos_timestamp(dt: int) -> str:
    """Decode a 32-bit DOS file timestamp (low16=time, high16=date) to YYYY-MM-DD HH:MM:SS."""
    dos_time = dt & 0xFFFF
    dos_date = (dt >> 16) & 0xFFFF
    yr = ((dos_date >> 9) & 0x7F) + 1980
    mo = (dos_date >> 5) & 0x0F
    dy = dos_date & 0x1F
    hr = (dos_time >> 11) & 0x1F
    mn = (dos_time >> 5) & 0x3F
    sc = (dos_time & 0x1F) * 2
    return f"{yr:04d}-{mo:02d}-{dy:02d} {hr:02d}:{mn:02d}:{sc:02d}"


def has_borland_td16(tail: bytes) -> bool:
    """Return True if `tail` starts with the Borland TD16 `FB52` signature."""
    return len(tail) >= 0x50 and struct.unpack_from("<H", tail, 0)[0] == 0x52FB


def parse_borland_td16(tail: bytes) -> Dict[str, Any]:
    """Parse a Borland Turbo Debugger 16-bit (`FB52`) debug table from overlay bytes."""
    if len(tail) < 0x50:
        raise Td16Error(f"TD16 tail too short ({len(tail)} bytes)")
    magic, ver, name_pool_sz = struct.unpack_from("<HHI", tail, 0)
    if magic != 0x52FB:
        raise Td16Error(f"Expected Borland FB52 magic 0x52fb, got {magic:#06x}")

    h = struct.unpack_from("<36H", tail, 8)
    num_names = h[0]
    num_types = h[1]
    num_members = h[2]
    num_syms = h[3]
    num_globs = h[4]
    num_mods = h[5]
    num_locals = h[6]
    num_scopes = h[7]
    num_lines = h[8]
    num_srcfiles = h[9]
    num_segs = h[10]
    num_corrs = h[11]

    names_off = len(tail) - name_pool_sz
    if names_off < 0x50 or names_off > len(tail):
        raise Td16Error(f"Invalid TD16 name pool size {name_pool_sz}")
    raw_names = tail[names_off:].split(b"\x00")
    if raw_names and raw_names[-1] == b"":
        raw_names = raw_names[:-1]
    names = [b.decode("latin1") for b in raw_names]
    if len(names) != num_names:
        raise Td16Error(f"TD16 names count mismatch: {len(names)} != {num_names}")

    def get_name(idx: int) -> str:
        return names[idx - 1] if 1 <= idx <= len(names) else ""

    off = 0x50
    sym_off = off
    off += num_syms * 9
    off += num_mods * 16  # mod_off
    src_off = off
    off += num_srcfiles * 6
    line_off = off
    off += num_lines * 4
    scope_off = off
    off += num_scopes * 12
    seg_off = off
    off += num_segs * 16
    corr_off = off
    off += num_corrs * 8
    type_off = off
    off += num_types * 8
    mem_off = off

    # 1. Symbols (1-indexed)
    all_syms: List[Dict[str, Any]] = []
    for i in range(num_syms):
        ni, tid, soff, seg, cls = struct.unpack_from("<HHHHB", tail, sym_off + 9 * i)
        all_syms.append(
            {
                "idx": i + 1,
                "name": get_name(ni),
                "type_idx": tid,
                "offset": soff,
                "seg": seg,
                "cls": cls,
                "is_global": (i < num_globs),
            }
        )

    # 2. Source files & DOS timestamps
    source_files: List[Dict[str, Any]] = []
    for i in range(num_srcfiles):
        ni, dt = struct.unpack_from("<HI", tail, src_off + 6 * i)
        source_files.append(
            {
                "idx": i + 1,
                "name": get_name(ni),
                "dos_timestamp": dt,
                "timestamp_str": decode_dos_timestamp(dt),
            }
        )

    # 3. Line numbers & Correlations
    raw_lines = [struct.unpack_from("<HH", tail, line_off + 4 * i) for i in range(num_lines)]
    lines_by_file: Dict[str, List[Dict[str, int]]] = {}
    for i in range(num_corrs):
        _seg_idx, file_idx, first_line_1, cnt = struct.unpack_from("<4H", tail, corr_off + 8 * i)
        fname = (
            source_files[file_idx - 1]["name"]
            if 1 <= file_idx <= len(source_files)
            else f"FILE_{file_idx}"
        )
        entries = []
        for k in range(cnt):
            ln, loff = raw_lines[first_line_1 - 1 + k]
            entries.append({"line": ln, "offset": loff})
        lines_by_file[fname] = entries

    # 4. Scopes
    scopes: List[Dict[str, Any]] = []
    for i in range(num_scopes):
        s_idx, s_cnt, parent, func_sym, start_off, length = struct.unpack_from(
            "<6H", tail, scope_off + 12 * i
        )
        scopes.append(
            {
                "idx": i + 1,
                "sym_idx": s_idx,
                "sym_cnt": s_cnt,
                "parent": parent,
                "func_sym": func_sym,
                "start_off": start_off,
                "length": length,
            }
        )

    # 5. Types & Members
    types: Dict[int, Dict[str, Any]] = {}
    for i in range(num_types):
        b = tail[type_off + 8 * i : type_off + 8 * (i + 1)]
        tid = b[0]
        ni = struct.unpack_from("<H", b, 1)[0]
        sz = struct.unpack_from("<H", b, 3)[0]
        r1 = b[5]
        r2 = struct.unpack_from("<H", b, 6)[0]
        types[i + 1] = {
            "idx": i + 1,
            "tid": tid,
            "name": get_name(ni),
            "size": sz,
            "rec1": r1,
            "rec2": r2,
        }

    members: Dict[int, Dict[str, Any]] = {}
    for i in range(num_members):
        info, ni, ti = struct.unpack_from("<BHH", tail, mem_off + 5 * i)
        members[i + 1] = {
            "idx": i + 1,
            "info": info,
            "name": get_name(ni),
            "type_idx": ti,
        }

    struct_defs: List[Dict[str, Any]] = []
    for tidx, tinfo in sorted(types.items()):
        if tinfo["tid"] in (0x1D, 0x1E):
            mlist = []
            k = tinfo["rec2"]
            while k in members:
                mb = members[k]
                if mb["info"] & 0x80:
                    break
                mlist.append({"name": mb["name"], "type_idx": mb["type_idx"]})
                if mb["info"] & 0x40:
                    break
                k += 1
            struct_defs.append(
                {
                    "type_idx": tidx,
                    "kind": "struct" if tinfo["tid"] == 0x1E else "union",
                    "tag": tinfo["name"],
                    "size": tinfo["size"],
                    "members": mlist,
                }
            )

    # 6. User code segment & functions (normal 0x18 + interrupt 0x98)
    seg_info = struct.unpack_from("<8H", tail, seg_off) if num_segs >= 1 else (0,) * 8
    user_code_seg = seg_info[1]

    user_funcs: List[Dict[str, Any]] = []
    for s in all_syms:
        if s["seg"] == user_code_seg and s["cls"] in (0x18, 0x98):
            c_name = s["name"][1:] if s["name"].startswith("_") else s["name"]
            gh_seg = 0x1000 + s["seg"]
            user_funcs.append(
                {
                    "sym_idx": s["idx"],
                    "td_name": s["name"],
                    "c_name": c_name,
                    "seg": s["seg"],
                    "offset": s["offset"],
                    "ghidra_addr": f"{gh_seg:04x}:{s['offset']:04x}",
                    "is_interrupt": (s["cls"] == 0x98),
                    "type_idx": s["type_idx"],
                }
            )
    user_funcs.sort(key=lambda x: x["offset"])

    # Map scopes to enclosing user functions
    func_bounds = []
    for idx, fn in enumerate(user_funcs):
        end_off = user_funcs[idx + 1]["offset"] if idx + 1 < len(user_funcs) else 0xFFFF
        func_bounds.append((fn["offset"], end_off, fn["c_name"]))

    def find_func_for_off(code_off: int) -> str:
        for lo, hi, nm in func_bounds:
            if lo <= code_off < hi:
                return nm
        return ""

    locals_by_func: Dict[str, List[Dict[str, Any]]] = {fn["c_name"]: [] for fn in user_funcs}
    for sc in scopes:
        if sc["sym_cnt"] == 0 or sc["sym_idx"] == 0:
            continue
        fn_name = find_func_for_off(sc["start_off"])
        if not fn_name:
            continue
        for k in range(sc["sym_cnt"]):
            sym = all_syms[sc["sym_idx"] - 1 + k]
            bp_signed = sym["offset"] - 0x10000 if sym["offset"] >= 0x8000 else sym["offset"]
            locals_by_func[fn_name].append(
                {
                    "name": sym["name"],
                    "bp_offset": bp_signed,
                    "raw_offset": sym["offset"],
                    "cls": sym["cls"],
                    "kind": (
                        "param"
                        if sym["cls"] == 0x0A
                        else ("reg" if sym["cls"] == 0x07 else "local")
                    ),
                    "type_idx": sym["type_idx"],
                    "scope_idx": sc["idx"],
                }
            )

    # DGROUP globals
    dgroup_seg = next((s["seg"] for s in all_syms if s["name"] == "DATASEG@"), 0)
    dgroup_globals: List[Dict[str, Any]] = []
    for s in all_syms:
        if s["is_global"] and s["seg"] == dgroup_seg and s["cls"] == 0x00:
            c_name = s["name"][1:] if s["name"].startswith("_") else s["name"]
            dgroup_globals.append(
                {
                    "sym_idx": s["idx"],
                    "td_name": s["name"],
                    "c_name": c_name,
                    "seg": s["seg"],
                    "offset": s["offset"],
                    "type_idx": s["type_idx"],
                }
            )
    dgroup_globals.sort(key=lambda x: x["offset"])

    # Typedefs linked to structs
    typedefs: List[Dict[str, Any]] = []
    typedef_by_type_idx: Dict[int, str] = {}
    for s in all_syms:
        if s["cls"] == 0x06:
            typedefs.append({"name": s["name"], "type_idx": s["type_idx"]})
            typedef_by_type_idx[s["type_idx"]] = s["name"]
    for sd in struct_defs:
        sd["typedef_name"] = typedef_by_type_idx.get(sd["type_idx"], "")

    # Correlate functions to source files
    file_ranges: List[Tuple[int, int, str]] = []
    for fname, entries in lines_by_file.items():
        if entries:
            offs = [e["offset"] for e in entries]
            file_ranges.append((min(offs), max(offs), fname))
    for fn in user_funcs:
        fn_file = ""
        for lo, hi, fname in file_ranges:
            if lo <= fn["offset"] <= hi:
                fn_file = fname
                break
        fn["source_file"] = fn_file

    return {
        "td_version": f"{ver >> 8}.{ver & 0xFF:02x}",
        "user_code_seg": user_code_seg,
        "dgroup_seg": dgroup_seg,
        "counts": {
            "names": num_names,
            "types": num_types,
            "members": num_members,
            "symbols": num_syms,
            "globals": num_globs,
            "scopes": num_scopes,
            "lines": num_lines,
            "source_files": num_srcfiles,
            "user_functions": len(user_funcs),
            "dgroup_globals": len(dgroup_globals),
            "typedefs": len(typedefs),
            "structs": len(struct_defs),
            "total_locals_params": sum(len(v) for v in locals_by_func.values()),
        },
        "source_files": source_files,
        "functions": user_funcs,
        "dgroup_globals": dgroup_globals,
        "typedefs": typedefs,
        "structs": struct_defs,
        "locals_by_func": locals_by_func,
        "lines_by_file": lines_by_file,
    }


def canonical_td16_func_locals(raw_locals: Sequence[Dict[str, Any]]) -> List[Dict[str, Any]]:
    """Deduplicate and canonically order a function's TD16 parameters & locals.

    Order:
      1. Parameters (`kind == 'param'`) sorted by ascending `bp_offset` (C arg order)
      2. Stack locals (`kind == 'local'`) sorted by descending `bp_offset` (C decl order)
      3. Register locals (`kind == 'reg'`) in first-appearance order
    """
    seen: Set[Tuple[str, str, int]] = set()
    params: List[Dict[str, Any]] = []
    locals_: List[Dict[str, Any]] = []
    for entry in raw_locals:
        key = (entry["name"], entry["kind"], int(entry["bp_offset"]))
        if key in seen:
            continue
        seen.add(key)
        if entry["kind"] == "param":
            params.append(entry)
        else:
            locals_.append(entry)
    params.sort(key=lambda x: x["bp_offset"])
    stack_locals = [x for x in locals_ if x["kind"] == "local"]
    reg_locals = [x for x in locals_ if x["kind"] == "reg"]
    stack_locals.sort(key=lambda x: -x["bp_offset"])
    return params + stack_locals + reg_locals


def build_stage2a_sym_map(
    patch: Any,
    td16: Optional[Dict[str, Any]] = None,
    header_paths: Optional[Sequence[Path]] = None,
) -> Tuple[Dict[str, Any], Dict[str, Any]]:
    """Stage 2a: Recover symbols directly from binary TD16 debug tables + BYO headers.

    Runs BEFORE Stage 2b (`*.sym`). Anything resolved here needs 0 bytes in `*.sym`.
    Returns `(sym_map, provenance_counts)`.
    """
    fn_map: Dict[str, str] = {}
    glb_map: Dict[str, str] = {}
    st_map: Dict[str, str] = {}
    fld_map: Dict[str, str] = {}
    locals_map: Dict[str, Dict[str, str]] = {}
    td16_locals_count = 0
    td16_src_files = 0

    if td16 is not None:
        td = td16["td16"] if "td16" in td16 else td16
        td16_src_files = len(td.get("source_files", []))

        # 1. Functions: map `fn_<n>` -> C name via exact `ghidra_addr` match
        addr_to_td_fn = {fn["ghidra_addr"].lower(): fn["c_name"] for fn in td.get("functions", [])}
        fn_slot_to_c: Dict[str, str] = {}
        for u in patch.units:
            for b in u.blocks:
                if b.kind == "func":
                    c_name = addr_to_td_fn.get(b.addr.lower())
                    if c_name:
                        fn_map[b.name] = c_name
                        fn_slot_to_c[b.name] = c_name

        # 2. Globals: map `g_<hex>` -> C name via exact DGROUP offset match
        off_to_td_glb = {
            f"{g['offset']:04x}": g["c_name"] for g in td.get("dgroup_globals", [])
        }
        seen_glbs: Set[str] = set()
        for u in patch.units:
            for b in u.blocks:
                for op in b.ops:
                    if op.startswith("glb:"):
                        hx = op[4:]
                        if hx not in seen_glbs and hx in off_to_td_glb:
                            seen_glbs.add(hx)
                            glb_map[f"g_{hx}"] = off_to_td_glb[hx]

        # 3. Structs (`s0`..`sN`) & Fields (`f0`..`fM`)
        # Borland TC emits typedefs in reverse declaration order in TD16; reverse to match header
        user_structs = [s for s in td.get("structs", []) if s.get("typedef_name")]
        user_structs_decl = list(reversed(user_structs))
        seen_flds: Set[str] = set()
        fld_idx = 0
        for s_idx, sd in enumerate(user_structs_decl):
            st_map[f"s{s_idx}"] = sd["typedef_name"]
            for mb in sd.get("members", []):
                mname = mb["name"]
                if mname not in seen_flds:
                    seen_flds.add(mname)
                    fld_map[f"f{fld_idx}"] = mname
                    fld_idx += 1

        # 4. Per-function locals & parameters (`v0`..`vK`)
        for fn_slot, c_name in fn_slot_to_c.items():
            raw_l = td.get("locals_by_func", {}).get(c_name, [])
            canon = canonical_td16_func_locals(raw_l)
            if canon:
                lmap: Dict[str, str] = {}
                for vi, entry in enumerate(canon):
                    lmap[f"v{vi}"] = entry["name"]
                    td16_locals_count += 1
                locals_map[fn_slot] = lmap

    # 5. Header Pass (`--headers`): prototype parameter names from distributable/BYO headers
    header_proto_map: Dict[str, List[str]] = {}
    if header_paths:
        for hp in header_paths:
            if hp.exists():
                header_proto_map.update(
                    parse_header_proto_params(hp.read_text("latin1", errors="ignore"))
                )
    header_proto_params_count = sum(len(v) for v in header_proto_map.values())

    sym_map = {
        "functions": fn_map,
        "globals": glb_map,
        "structs": st_map,
        "fields": fld_map,
        "locals": locals_map,
        "labels": {},
        "header_proto_params": header_proto_map,
    }
    prov = {
        "td16_functions": len(fn_map),
        "td16_globals": len(glb_map),
        "td16_structs": len(st_map),
        "td16_fields": len(fld_map),
        "td16_locals_params": td16_locals_count,
        "td16_source_files_and_times": td16_src_files,
        "td16_total_symbols": (
            len(fn_map) + len(glb_map) + len(st_map) + len(fld_map) + td16_locals_count
        ),
        "header_proto_params": header_proto_params_count,
    }
    return sym_map, prov
