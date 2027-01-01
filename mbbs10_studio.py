#!/usr/bin/env python3
"""MajorBBS v10 Agent Studio — Unified Click-and-Run GUI + Headless CLI.

Runs cleanly as a standalone Windows executable (`mbbs10-agent-studio.exe`,
zero Python required on the user's machine to build the BBS):

  GUI mode (default when launched with no arguments):
      mbbs10-agent-studio.exe

  Headless CLI mode (for Claude Code / Codex / scripts):
      mbbs10-agent-studio.exe --input C:\\BBSV10 --output C:\\BBSV10\\src --setup-env
      mbbs10-agent-studio.exe --input C:\\BBSV10 --output TheMajorBBSv10_R34_Source.zip
"""
from __future__ import annotations

import argparse
import concurrent.futures
import difflib
import hashlib
import http.client
import json
import os
import platform
import re
import shutil
import ssl
import stat
import struct
import subprocess
import sys
import tarfile
import tempfile
import threading
import time
import urllib.request
import zipfile
from pathlib import Path
from typing import Callable, Dict, List, Optional, Tuple


def _bundle_root() -> Path:
    if getattr(sys, "frozen", False) and hasattr(sys, "_MEIPASS"):
        return Path(sys._MEIPASS)  # type: ignore[attr-defined]
    return Path(__file__).resolve().parent


BUNDLE_ROOT = _bundle_root()
ENGINE_DIR = BUNDLE_ROOT / "engine"
if str(ENGINE_DIR) not in sys.path:
    sys.path.insert(0, str(ENGINE_DIR))

from byo_replay.codec import BinaryImage, apply_stage2, decode_patch  # noqa: E402
from byo_replay.humanize import humanize_source  # noqa: E402
from byo_replay.ghidra import (  # noqa: E402
    default_tools_dir,
    ensure_engine,
    run_ghidra_batch_lift,
)
from byo_replay.header_pass import load_abi_symbols  # noqa: E402
from zpatch import (  # noqa: E402
    apply_patch_file,
    export_unified_patch,
    make_zpatch_from_workspace,
    materialize_all_zpatches,
    write_base_archive,
)

__version__ = "1.3.0"

_MSG_ENTRY_RE = re.compile(r"^([A-Za-z_][A-Za-z0-9_]*)\s*\{")

_FILENAME_CLEANUP = {
    "s_23C50.c": "help_dismiss.c",
    "s_518b0.c": "memrep.c",
    "galfil_misc.c": "galfilm.c",
    "p01data.c": "accounts_data.c",
    "p02data.c": "xfer_data.c",
    "p11data.c": "runtime_data.c",
}


def _default_ghidra_proj_dir() -> Path:
    if platform.system() == "Windows":
        return Path("C:/Temp/mbbs10_studio_ghidra_proj")
    return Path("/tmp/mbbs10_studio_ghidra_proj")


def _safe_write_bytes(
    dest: Path,
    data: bytes,
    stage_root: Path,
    *,
    overwrite: bool,
    conflicts: List[str],
) -> None:
    """Write data without clobbering locally modified files unless overwrite=True.
    When an existing file differs and overwrite is False, saves the incoming version
    and a unified .update.patch under .studio_updates/ for review/approval."""
    dest.parent.mkdir(parents=True, exist_ok=True)
    if dest.exists() and not overwrite:
        existing = dest.read_bytes()
        if existing == data:
            return
        rel = dest.relative_to(stage_root)
        upd_root = stage_root / ".studio_updates"
        incoming = upd_root / rel
        incoming.parent.mkdir(parents=True, exist_ok=True)
        incoming.write_bytes(data)
        diff_lines = list(
            difflib.unified_diff(
                existing.decode("latin1", errors="replace").splitlines(keepends=True),
                data.decode("latin1", errors="replace").splitlines(keepends=True),
                fromfile=f"a/{rel.as_posix()}",
                tofile=f"b/{rel.as_posix()}",
            )
        )
        patch_p = upd_root / f"{rel.as_posix()}.update.patch"
        patch_p.parent.mkdir(parents=True, exist_ok=True)
        patch_p.write_bytes("".join(diff_lines).encode("latin1", errors="replace"))
        conflicts.append(rel.as_posix())
        return
    dest.write_bytes(data)


def _generate_msg_headers(
    bbs_dir: Path,
    out_inc_dir: Path,
    stage_root: Path,
    *,
    overwrite: bool = False,
    conflicts: Optional[List[str]] = None,
) -> int:
    """Pre-generate 0-indexed `#define MSG_ID N` .H headers from user's own .MSG files.
    Runs inside mbbs10-agent-studio so building the BBS requires ZERO Python!"""
    out_inc_dir.mkdir(parents=True, exist_ok=True)
    count = 0
    for msg_path in sorted(bbs_dir.iterdir()):
        if not msg_path.is_file() or msg_path.suffix.lower() != ".msg":
            continue
        ids: List[Tuple[str, int]] = []
        idx = 0
        in_block = False
        depth = 0
        for raw_line in msg_path.read_text("latin1", errors="replace").splitlines():
            line = raw_line.strip()
            if not in_block:
                if not line or line.startswith(";"):
                    continue
                m = _MSG_ENTRY_RE.match(line)
                if m:
                    name = m.group(1)
                    uname = name.upper()
                    if uname == "LANGUAGE":
                        pass
                    elif uname.startswith("LEVEL"):
                        idx += 1
                    else:
                        ids.append((name, idx))
                        idx += 1
                    depth = line.count("{") - line.count("}")
                    in_block = depth > 0
            else:
                depth += line.count("{") - line.count("}")
                if depth <= 0:
                    in_block = False
                    depth = 0
        lines = [
            f"/* Generated from {msg_path.name} by mbbs10-agent-studio */",
            f"#ifndef _{msg_path.stem.upper()}_MSG_H_",
            f"#define _{msg_path.stem.upper()}_MSG_H_",
            "",
        ]
        for name, ordinal in ids:
            lines.append(f"#define {name:<24s} {ordinal}")
        lines.extend(["", "#endif", ""])
        _safe_write_bytes(
            out_inc_dir / f"{msg_path.stem.upper()}.H",
            ("\r\n".join(lines)).encode("ascii", errors="replace"),
            stage_root,
            overwrite=overwrite,
            conflicts=conflicts if conflicts is not None else [],
        )
        count += 1
    return count


def _extract_input_if_zip(input_path: Path, work_dir: Path, log: Callable[[str], None]) -> Path:
    if input_path.is_dir():
        log(f"Using installed MajorBBS v10 directory: {input_path}")
        return input_path
    if not input_path.is_file() or input_path.suffix.lower() != ".zip":
        raise FileNotFoundError(f"Input must be an installed MajorBBS v10 folder or .zip: {input_path}")

    log(f"Unpacking {input_path.name} ...")
    z_dir = work_dir / "zip_extract"
    z_dir.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(input_path, "r") as zf:
        zf.extractall(z_dir)
    for cand in z_dir.rglob("wgserver.exe"):
        return cand.parent

    installers = list(z_dir.glob("*.exe"))
    if not installers:
        raise RuntimeError(f"No wgserver.exe or installer .exe found inside {input_path}")
    installer = installers[0]
    app_dir = work_dir / "inno_extract"
    app_dir.mkdir(parents=True, exist_ok=True)
    for tool_name in ("innoextract", "innounp"):
        exe = shutil.which(tool_name)
        bundled = BUNDLE_ROOT / "bin" / f"{tool_name}.exe"
        if bundled.exists():
            exe = str(bundled)
        if exe:
            log(f"Extracting {installer.name} with {tool_name} ...")
            if tool_name == "innoextract":
                subprocess.run([exe, "-e", "-d", str(app_dir), str(installer)], check=True)
            else:
                subprocess.run([exe, "-x", "-y", f"-d{app_dir}", str(installer)], check=True)
            for cand in app_dir.rglob("wgserver.exe"):
                return cand.parent
    raise RuntimeError(
        "Found Inno Setup installer inside zip, but neither innoextract nor innounp is available. "
        "Point directly to your installed MajorBBS v10 directory (e.g. C:\\BBSV10)."
    )


def _find_ci(root: Path, name: str) -> Optional[Path]:
    t = name.lower()
    for p in root.iterdir():
        if p.is_file() and p.name.lower() == t:
            return p
    return None


def _backup_stock_binaries(bbs_dir: Path, log: Callable[[str], None]) -> None:
    """Safely back up stock EXEs/DLLs once without touching any .DAT/.MCV/.MSG files."""
    bak_dir = bbs_dir / "backups" / "stock_r34"
    if bak_dir.exists() and any(bak_dir.glob("*.exe")):
        return
    bak_dir.mkdir(parents=True, exist_ok=True)
    copied = 0
    for p in bbs_dir.iterdir():
        if p.is_file() and p.suffix.lower() in (".exe", ".dll"):
            shutil.copy2(p, bak_dir / p.name)
            copied += 1
    log(f"Backed up {copied} stock binaries to {bak_dir} (live .DAT/.MCV files untouched).")


def _extract_pe_resources_to_res(pe_path: Path) -> bytes:
    """Extract all Win32 resources from a PE32 .rsrc section into a standard .res binary."""
    data = pe_path.read_bytes()
    if len(data) < 0x40 or data[:2] != b"MZ":
        return b""
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    if pe_off + 24 > len(data) or data[pe_off : pe_off + 4] != b"PE\0\0":
        return b""
    num_sec = struct.unpack_from("<H", data, pe_off + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe_off + 20)[0]
    opt_off = pe_off + 24
    if opt_off + 120 > len(data) or struct.unpack_from("<H", data, opt_off)[0] != 0x10B:
        return b""
    rsrc_rva, rsrc_sz = struct.unpack_from("<II", data, opt_off + 112)
    if rsrc_rva == 0 or rsrc_sz == 0:
        return b""
    sec_off = opt_off + opt_size
    sections: List[Tuple[int, int, int, int]] = []
    for i in range(num_sec):
        s_off = sec_off + i * 40
        vsize, va, rsize, roff = struct.unpack_from("<IIII", data, s_off + 8)
        sections.append((va, max(vsize, rsize), roff, rsize))

    def rva_to_off(rva: int) -> int:
        for va, vsz, roff, _rsz in sections:
            if va <= rva < va + vsz:
                return roff + (rva - va)
        raise ValueError(f"RVA {rva:#x} not mapped in {pe_path.name}")

    rsrc_base = rva_to_off(rsrc_rva)

    def read_name_or_id(field: int):
        if field & 0x80000000:
            off = rsrc_base + (field & 0x7FFFFFFF)
            length = struct.unpack_from("<H", data, off)[0]
            return data[off + 2 : off + 2 + length * 2].decode("utf-16le")
        return field & 0xFFFF

    def encode_name_or_id(val) -> bytes:
        if isinstance(val, int):
            return struct.pack("<HH", 0xFFFF, val)
        return val.encode("utf-16le") + b"\x00\x00"

    def parse_dir(dir_off: int):
        n_named, n_id = struct.unpack_from("<HH", data, dir_off + 12)
        entries = []
        for i in range(n_named + n_id):
            nf, df = struct.unpack_from("<II", data, dir_off + 16 + i * 8)
            entries.append((read_name_or_id(nf), bool(df & 0x80000000), rsrc_base + (df & 0x7FFFFFFF)))
        return entries

    # Standard 32-byte empty Win32 .RES header
    out = bytearray(
        struct.pack("<II", 0, 32)
        + struct.pack("<HH", 0xFFFF, 0)
        + struct.pack("<HH", 0xFFFF, 0)
        + struct.pack("<IHHII", 0, 0, 0, 0, 0)
    )
    count = 0
    for rtype, d1, o1 in parse_dir(rsrc_base):
        if not d1:
            continue
        for rname, d2, o2 in parse_dir(o1):
            if not d2:
                continue
            for rlang, d3, o3 in parse_dir(o2):
                if d3:
                    continue
                data_rva, data_sz, _cp, _res = struct.unpack_from("<IIII", data, o3)
                foff = rva_to_off(data_rva)
                payload = data[foff : foff + data_sz]
                tn = encode_name_or_id(rtype) + encode_name_or_id(rname)
                if len(tn) % 4:
                    tn += b"\x00" * (4 - (len(tn) % 4))
                hdr_rest = struct.pack("<IHHII", 0, 0x1030, rlang if isinstance(rlang, int) else 0, 0, 0)
                hdr_size = 8 + len(tn) + len(hdr_rest)
                out += struct.pack("<II", len(payload), hdr_size) + tn + hdr_rest + payload
                if len(payload) % 4:
                    out += b"\x00" * (4 - (len(payload) % 4))
                count += 1
    return bytes(out) if count else b""


def _extract_scn_headers(
    bin_f: Path,
    manifest_path: Path,
    target_dir: Path,
    stage_root: Path,
    *,
    base_files: Dict[str, bytes],
    overwrite: bool,
    conflicts: List[str],
) -> None:
    """Materialize VGA screen-table C headers directly from user's stock PE binary."""
    raw = bin_f.read_bytes()
    specs = json.loads(manifest_path.read_text("utf-8"))
    for spec in specs:
        fname = spec["filename"]
        lines = [f"/* Extracted from stock {bin_f.name} by mbbs10-agent-studio */"]
        for arr in spec.get("arrays", []):
            decl = arr["decl"]
            is_2d = bool(arr.get("is_2d"))
            slices = arr["slices"]
            lines.append(f"{decl} = {{")
            for si, sl in enumerate(slices):
                off = int(sl["offset"], 0)
                length = int(sl["length"])
                blob = raw[off : off + length]
                if len(blob) != length:
                    raise RuntimeError(f"Short read extracting {fname} from {bin_f.name} at {off:#x}")
                exp_sha = sl.get("sha256")
                if exp_sha and hashlib.sha256(blob).hexdigest()[: len(exp_sha)] != exp_sha:
                    raise RuntimeError(
                        f"Checksum mismatch extracting {fname} from {bin_f.name} at {off:#x}"
                    )
                indent = "        " if is_2d else "    "
                if is_2d:
                    lines.append("    {")
                for row_i in range(0, len(blob), 16):
                    chunk = blob[row_i : row_i + 16]
                    hexes = ",".join(f"0x{b:02X}" for b in chunk)
                    comma = "," if (row_i + 16 < len(blob)) else ""
                    lines.append(f"{indent}{hexes}{comma}")
                if is_2d:
                    comma2 = "," if (si + 1 < len(slices)) else ""
                    lines.append(f"    }}{comma2}")
            lines.append("};")
            lines.append("")
        for fl in spec.get("footer", []):
            lines.append(fl)
        data = ("\r\n".join(lines)).encode("ascii")
        dest_p = target_dir / fname
        base_files[dest_p.relative_to(stage_root).as_posix()] = data
        _safe_write_bytes(dest_p, data, stage_root, overwrite=overwrite, conflicts=conflicts)


def _generate_gcommlib_def(
    bbs_dir: Path,
    out_def: Path,
    stage_root: Path,
    *,
    overwrite: bool = False,
    conflicts: Optional[List[str]] = None,
) -> int:
    """Generate modules/gcommlib/gcommlib.def directly from the user's stock WGSERVER.EXE export table."""
    wgs_exe = _find_ci(bbs_dir, "wgserver.exe")
    if wgs_exe is None:
        return 0
    data = wgs_exe.read_bytes()
    if len(data) < 0x40 or data[:2] != b"MZ":
        return 0
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    if pe_off + 24 > len(data) or data[pe_off : pe_off + 4] != b"PE\0\0":
        return 0
    num_sec = struct.unpack_from("<H", data, pe_off + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe_off + 20)[0]
    opt_off = pe_off + 24
    exp_rva, exp_sz = struct.unpack_from("<II", data, opt_off + 96)
    if exp_rva == 0 or exp_sz == 0:
        return 0
    secs: List[Tuple[int, int, int, int, int]] = []
    for i in range(num_sec):
        so = opt_off + opt_size + i * 40
        vsz, va, rsz, ro = struct.unpack_from("<IIII", data, so + 8)
        chars = struct.unpack_from("<I", data, so + 36)[0]
        secs.append((va, max(vsz, rsz), rsz, ro, chars))

    def r2o(rva: int) -> Tuple[Optional[int], int]:
        for va, sz, rsz, ro, ch in secs:
            if va <= rva < va + sz:
                return (ro + (rva - va) if rva < va + rsz else None), ch
        return None, 0

    eo, _ = r2o(exp_rva)
    if eo is None:
        return 0
    _, _, _, _, _, ord_base, _n_funcs, n_names, addr_rva, name_rva, ord_rva = struct.unpack_from("<IIHHIIIIIII", data, eo)
    ao, _ = r2o(addr_rva)
    no, _ = r2o(name_rva)
    oo, _ = r2o(ord_rva)
    if ao is None or no is None or oo is None:
        return 0

    entries: List[Tuple[int, str, str, bool]] = []
    seen: set = set()
    for i in range(n_names):
        nrva = struct.unpack_from("<I", data, no + i * 4)[0]
        nfo, _ = r2o(nrva)
        if nfo is None:
            continue
        end = data.find(b"\x00", nfo)
        raw_nm = data[nfo:end].decode("latin1", errors="replace")
        nm = raw_nm.lstrip("_")
        if not nm or nm in seen:
            continue
        oidx = struct.unpack_from("<H", data, oo + i * 2)[0]
        frva = struct.unpack_from("<I", data, ao + oidx * 4)[0]
        _, fch = r2o(frva)
        is_data = not bool(fch & 0x20000000)
        entries.append((ord_base + oidx, raw_nm, nm, is_data))
        seen.add(nm)
    entries.sort(key=lambda t: t[0])
    lines = ["LIBRARY WGSERVER.EXE", "EXPORTS"]
    bc5_lines = ["LIBRARY     WGSERVER.EXE", "", "EXPORTS"]
    for ordinal, raw_nm, nm, is_data in entries:
        if is_data:
            lines.append(f"    {nm:<32s} @{ordinal:<5d} DATA")
        else:
            lines.append(f"    {nm:<32s} @{ordinal}")
        bc5_lines.append(f"    {raw_nm:<36s} @{ordinal}")
    if "readpfn" not in seen:
        lines.append(f"    {'readpfn':<32s} @1607")
        bc5_lines.append(f"    {'_readpfn':<36s} @1607")
    lines.append("")
    bc5_lines.append("")
    _safe_write_bytes(
        out_def,
        ("\r\n".join(lines)).encode("ascii"),
        stage_root,
        overwrite=overwrite,
        conflicts=conflicts if conflicts is not None else [],
    )
    _safe_write_bytes(
        out_def.parent / "gcommlib_bc5.def",
        ("\r\n".join(bc5_lines)).encode("ascii"),
        stage_root,
        overwrite=overwrite,
        conflicts=conflicts if conflicts is not None else [],
    )
    return len(entries)


def _lift_cache_matches(ljson: Path, bin_f: Path) -> bool:
    """Return True if a cached lift JSON exists and matches `bin_f`'s SHA-256."""
    if not ljson.is_file():
        return False
    try:
        data = json.loads(ljson.read_text("utf-8"))
        cached_sha = data.get("binary_sha256")
        if not cached_sha:
            return True
        actual_sha = hashlib.sha256(bin_f.read_bytes()).hexdigest()
        return str(cached_sha).lower() == actual_sha.lower()
    except Exception:
        return False


def run_studio(
    input_path: Path,
    output_path: Path,
    *,
    recipes_dir: Optional[Path] = None,
    sdk_dir: Optional[Path] = None,
    ghidra_home: Optional[Path] = None,
    java_home: Optional[Path] = None,
    project_dir: Optional[Path] = None,
    lifts_cache_dir: Optional[Path] = None,
    auto_download: bool = True,
    lift_workers: Optional[int] = None,
    setup_env: bool = False,
    overwrite: bool = False,
    log: Callable[[str], None] = print,
    progress: Optional[Callable[[int, int, str], None]] = None,
) -> Dict:
    t0 = time.monotonic()
    log(f"MajorBBS v10 Agent Studio v{__version__}")
    r_root = recipes_dir or (BUNDLE_ROOT / "recipes")
    s_root = sdk_dir or (BUNDLE_ROOT / "sdkinc")
    proj_dir = project_dir or _default_ghidra_proj_dir()

    recipe_dirs = sorted(d for d in r_root.iterdir() if d.is_dir() and any(d.glob("*.tmpatch")))
    if not recipe_dirs:
        raise RuntimeError(f"No recipes found in {r_root}")

    is_zip_out = output_path.suffix.lower() == ".zip"

    with tempfile.TemporaryDirectory(prefix="mbbs10_studio_") as td:
        work = Path(td)
        bbs_dir = _extract_input_if_zip(input_path, work, log)

        if setup_env and input_path.is_dir():
            _backup_stock_binaries(bbs_dir, log)

        stage_root = (work / "TheMajorBBSv10_R34_Source") if is_zip_out else output_path
        if not is_zip_out:
            # Safety guard: refuse to write directly over live .DAT directory
            if any(stage_root.glob("*.dat")) or any(stage_root.glob("*.DAT")):
                raise RuntimeError(
                    f"Refusing to write directly into live BBS directory {stage_root} "
                    f"(contains .DAT files). Use a clean subdirectory such as {stage_root / 'src'}."
                )
        mods_root = stage_root / "modules"
        mods_root.mkdir(parents=True, exist_ok=True)

        tools_root = default_tools_dir()
        lifts_dir = lifts_cache_dir or (tools_root / "lifts_cache")
        lifts_dir.mkdir(parents=True, exist_ok=True)

        jobs: List[Tuple[Path, Path, Optional[List[str]]]] = []
        meta: List[Tuple[str, Path, Path, Path]] = []
        for rdir in recipe_dirs:
            rname = rdir.name
            if rname == "wgserver" or rname.startswith("wgserver_"):
                bin_f = _find_ci(bbs_dir, "wgserver.exe")
                lkey = "wgserver"
            elif rname.endswith("_exe"):
                bin_f = _find_ci(bbs_dir, f"{rname[:-4]}.exe")
                lkey = rname
            else:
                bin_f = _find_ci(bbs_dir, f"{rname}.dll") or _find_ci(bbs_dir, f"{rname}.exe")
                lkey = rname
            if bin_f is None:
                continue
            ljson = lifts_dir / f"{lkey}_lift.json"
            meta.append((rname, rdir, bin_f, ljson))
            if not _lift_cache_matches(ljson, bin_f) and not any(j[1] == ljson for j in jobs):
                jobs.append((bin_f, ljson, None))

        if jobs:
            eng = ensure_engine(
                ghidra_home=ghidra_home,
                java_home=java_home,
                project_dir=proj_dir,
                tools_dir=tools_root,
                auto_download=auto_download,
                log=log,
                progress=progress,
            )
            if not eng["ok"]:
                raise RuntimeError(
                    f"Pinned Ghidra 12.2 PUBLIC + JDK 25+ required: "
                    f"{eng['ghidra']['message']} | {eng['jdk']['message']}"
                )
            resolved_gh = Path(eng["ghidra"]["home"])
            resolved_jdk = Path(eng["jdk"]["home"]) if eng["jdk"].get("home") else java_home
            workers = lift_workers if lift_workers is not None else min(4, max(1, (os.cpu_count() or 2) // 2))
            log(f"Preparing {len(jobs)} binaries with Ghidra 12.2 PUBLIC (workers={workers}, cache={lifts_dir}) ...")
            run_ghidra_batch_lift(
                jobs,
                ghidra_home=resolved_gh,
                java_home=resolved_jdk,
                project_base=proj_dir,
                tools_dir=tools_root,
                force=True,
                workers=workers,
                on_progress=progress or (lambda c, t, lbl: log(f"  [{c}/{t}] {lbl}")),
            )

        replayed_mods: List[str] = []
        conflicts: List[str] = []
        base_files: Dict[str, bytes] = {}

        # Pre-generate .H headers from user's .MSG files before replay so Stage-2c
        # humanization can symbolize raw .MSG prompt/option IDs with zero bundled IP.
        msg_h_count = _generate_msg_headers(
            bbs_dir, stage_root / "msginc", stage_root, overwrite=overwrite, conflicts=conflicts
        )
        log(f"Pre-generated {msg_h_count} message header (.H) files in msginc/ (no Python needed to build).")
        msg_defs_by_stem: Dict[str, Dict[int, str]] = {}
        msg_def_re = re.compile(r"^#define\s+([A-Za-z_][A-Za-z0-9_]*)\s+(\d+)\b")
        msginc_dir = stage_root / "msginc"
        if msginc_dir.is_dir():
            for hp in sorted(msginc_dir.iterdir()):
                if not hp.is_file() or hp.suffix.lower() != ".h":
                    continue
                defs: Dict[int, str] = {}
                for ln in hp.read_text("latin1", errors="ignore").splitlines():
                    m_def = msg_def_re.match(ln)
                    if m_def:
                        defs[int(m_def.group(2))] = m_def.group(1)
                if defs:
                    msg_defs_by_stem[hp.stem.lower()] = defs

        total = len(meta)
        for idx, (rname, rdir, bin_f, ljson) in enumerate(meta, 1):
            if progress:
                progress(idx, total, f"Generating {rname}")
            tmpatch = next(rdir.glob("*.tmpatch"))
            sym_p = rdir / f"{rname}.sym"
            cmt_p = rdir / f"{rname}.cmt"
            abi_p = rdir / "abi_cache.json"

            binary = BinaryImage.load(bin_f, parse_td16=False)
            gh_lift = json.loads(ljson.read_text("utf-8"))
            abi_syms = load_abi_symbols(abi_cache=abi_p) if abi_p.exists() else None
            _patch, decoded = decode_patch(tmpatch.read_text("utf-8"), gh_lift, binary, abi_syms=abi_syms)
            sym_d = json.loads(sym_p.read_text("utf-8")) if sym_p.exists() else {}
            cmt_d = json.loads(cmt_p.read_text("utf-8")) if cmt_p.exists() else {}
            out_files, _ = apply_stage2(decoded, sym_data=sym_d, cmt_data=cmt_d)

            if rname.startswith("wgserver_"):
                mod_out = mods_root / "wgserver" / "src"
                if "wgserver" not in replayed_mods:
                    replayed_mods.append("wgserver")
            else:
                mod_out = mods_root / rname
                replayed_mods.append(rname)

            meta_dir = rdir / "meta"
            local_headers = (
                {mf.name.lower() for mf in meta_dir.rglob("*") if mf.is_file() and mf.suffix.lower() == ".h"}
                if meta_dir.is_dir()
                else set()
            )
            mod_out.mkdir(parents=True, exist_ok=True)
            for fname, text in out_files.items():
                clean = _FILENAME_CLEANUP.get(fname, fname)
                text = humanize_source(
                    clean,
                    text,
                    msg_defs_by_stem=msg_defs_by_stem,
                    local_headers=local_headers,
                )
                crlf_bytes = text.replace("\r\n", "\n").replace("\n", "\r\n").encode("latin1", errors="replace")
                dest_p = mod_out / clean
                base_files[dest_p.relative_to(stage_root).as_posix()] = crlf_bytes
                _safe_write_bytes(dest_p, crlf_bytes, stage_root, overwrite=overwrite, conflicts=conflicts)

            # Copy zero-IP build metadata (.def, .ord, .h, build.cmd, and subdirs like xref/) if bundled in recipe/meta/
            if meta_dir.is_dir():
                target_meta = (mods_root / "wgserver") if rname.startswith("wgserver_") else mod_out
                res_stem = "wgserver" if rname.startswith("wgserver_") else (rname[:-4] if rname.endswith("_exe") else rname)
                needs_res = False
                for mf in sorted(meta_dir.rglob("*")):
                    if not mf.is_file():
                        continue
                    rel_m = mf.relative_to(meta_dir)
                    if mf.name == "scn_extract.json":
                        _extract_scn_headers(
                            bin_f,
                            mf,
                            target_meta,
                            stage_root,
                            base_files=base_files,
                            overwrite=overwrite,
                            conflicts=conflicts,
                        )
                        continue
                    mf_bytes = mf.read_bytes()
                    if mf.name.lower() == "build.cmd" and f"{res_stem}.res".lower() in mf_bytes.decode("latin1", errors="replace").lower():
                        needs_res = True
                    dest_m = target_meta / rel_m
                    base_files[dest_m.relative_to(stage_root).as_posix()] = mf_bytes
                    _safe_write_bytes(dest_m, mf_bytes, stage_root, overwrite=overwrite, conflicts=conflicts)
                if needs_res and bin_f.suffix.lower() == ".exe":
                    res_bytes = _extract_pe_resources_to_res(bin_f)
                    if res_bytes:
                        _safe_write_bytes(
                            target_meta / f"{res_stem}.res",
                            res_bytes,
                            stage_root,
                            overwrite=overwrite,
                            conflicts=conflicts,
                        )

        if s_root.is_dir():
            shutil.copytree(s_root, stage_root / "sdkinc", dirs_exist_ok=True)

        # Generate shared gcommlib.def + gcommlib_bc5.def import tables directly from user's stock WGSERVER.EXE
        _generate_gcommlib_def(
            bbs_dir, mods_root / "gcommlib" / "gcommlib.def", stage_root, overwrite=overwrite, conflicts=conflicts
        )
        # Copy clean-room Borland C++ 5.0 utility compatibility headers & batch builder
        shared_dir = r_root / "_shared"
        if shared_dir.is_dir():
            for hf in ("bc5_util_compat.h", "bc5_util_gme.h", "dir.h"):
                hp = shared_dir / hf
                if hp.is_file():
                    _safe_write_bytes(mods_root / "gcommlib" / hf, hp.read_bytes(), stage_root, overwrite=overwrite, conflicts=conflicts)
            bu = shared_dir / "build_bc5_utils.cmd"
            if bu.is_file():
                _safe_write_bytes(stage_root / "build_bc5_utils.cmd", bu.read_bytes(), stage_root, overwrite=overwrite, conflicts=conflicts)

        # Copy AGENTS.md / CLAUDE.md / README.md / MODULE_MAP.md / skills / patches if bundled
        for extra in ("AGENTS.md", "CLAUDE.md", "README.md", "MODULE_MAP.md"):
            src_f = BUNDLE_ROOT / extra
            if src_f.is_file():
                _safe_write_bytes(stage_root / extra, src_f.read_bytes(), stage_root, overwrite=overwrite, conflicts=conflicts)
        for extra_dir in ("skills", "patches"):
            src_d = BUNDLE_ROOT / extra_dir
            if src_d.is_dir():
                shutil.copytree(src_d, stage_root / extra_dir, dirs_exist_ok=True)

        # Persist clean stock BASE archive (.studio_base.zip) for 3-way .zpatch merging & export
        write_base_archive(stage_root, base_files)
        mat_count = materialize_all_zpatches(stage_root)
        if mat_count:
            log(f"Materialized {mat_count} standard .patch file(s) locally from Zero-IP .zpatch recipes.")

        # Emit clean workspace .gitignore so `git init` tracks sources without build artifacts
        gitignore_lines = [
            "build/",
            "modules/*/out/",
            "modules/*/*.res",
            "*.obj",
            "*.pdb",
            "*.lib",
            "*.exp",
            "*.map",
            "*.ilk",
            ".studio_updates/",
            ".studio_base.zip",
            "",
        ]
        _safe_write_bytes(stage_root / ".gitignore", "\r\n".join(gitignore_lines).encode("ascii"), stage_root, overwrite=overwrite, conflicts=conflicts)

        # Write pure-cmd build_env.cmd, build_module.cmd, build_all.cmd, and BUILD.md (zero Python dependency)
        build_env_lines = [
            "@echo off",
            "rem Portable x86 MSVC environment initializer for MajorBBS v10 Agent Studio.",
            "rem Honors VSCMD_VER, MSVC_VER (e.g. 14.29 / 14.44 / 14.51), and MSVC_V142_DIR.",
            "if defined VSCMD_VER goto :verify_tools",
            'set "_VS_VCVARS="',
            'set "_VSWHERE=%ProgramFiles(x86)%\\Microsoft Visual Studio\\Installer\\vswhere.exe"',
            'if exist "%_VSWHERE%" (',
            '    for /f "usebackq delims=" %%i in (`"%_VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath 2^>nul`) do (',
            '        if exist "%%i\\VC\\Auxiliary\\Build\\vcvarsall.bat" set "_VS_VCVARS=%%i\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            "    )",
            ")",
            "if not defined _VS_VCVARS (",
            "    for %%p in (",
            '        "C:\\Program Files\\Microsoft Visual Studio\\18\\Professional\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            '        "C:\\Program Files\\Microsoft Visual Studio\\18\\Community\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            '        "C:\\Program Files\\Microsoft Visual Studio\\18\\BuildTools\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            '        "C:\\Program Files\\Microsoft Visual Studio\\2022\\Professional\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            '        "C:\\Program Files\\Microsoft Visual Studio\\2022\\Community\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            '        "C:\\Program Files\\Microsoft Visual Studio\\2022\\Enterprise\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            '        "C:\\Program Files (x86)\\Microsoft Visual Studio\\2022\\BuildTools\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            '        "C:\\Program Files (x86)\\Microsoft Visual Studio\\2019\\BuildTools\\VC\\Auxiliary\\Build\\vcvarsall.bat"',
            "    ) do (",
            '        if not defined _VS_VCVARS if exist %%~p set "_VS_VCVARS=%%~p"',
            "    )",
            ")",
            "if not defined _VS_VCVARS (",
            "    echo [ERROR] Visual Studio C++ x86 Build Tools not found.",
            "    echo         Install Visual Studio 2022/2026 Build Tools ^(Desktop development with C++, x86/x64^),",
            "    echo         or run from an x86 Native Tools Command Prompt.",
            "    exit /b 1",
            ")",
            "if defined MSVC_VER (",
            '    call "%_VS_VCVARS%" x86 -vcvars_ver=%MSVC_VER% >nul 2>&1',
            "    if errorlevel 1 (",
            "        echo [WARN] Requested MSVC_VER=%MSVC_VER% not found; falling back to default x86 toolset.",
            '        call "%_VS_VCVARS%" x86 >nul || exit /b 1',
            "    )",
            ") else (",
            '    call "%_VS_VCVARS%" x86 >nul || exit /b 1',
            ")",
            ":verify_tools",
            "if defined MSVC_V142_DIR (",
            '    if exist "%MSVC_V142_DIR%\\bin\\Hostx86\\x86\\cl.exe" (',
            '        set "PATH=%MSVC_V142_DIR%\\bin\\Hostx86\\x86;%PATH%"',
            '        set "INCLUDE=%MSVC_V142_DIR%\\include;%INCLUDE%"',
            '        set "LIB=%MSVC_V142_DIR%\\lib\\x86;%LIB%"',
            "    )",
            ")",
            "for %%t in (cl.exe link.exe lib.exe) do (",
            "    where %%t >nul 2>&1 || (",
            "        echo [ERROR] Required MSVC x86 tool %%t not found on PATH after Visual Studio initialization.",
            "        echo         Install Microsoft Visual Studio Build Tools with Microsoft.VisualStudio.Component.VC.Tools.x86.x64.",
            "        exit /b 1",
            "    )",
            ")",
            "exit /b 0",
            "",
        ]
        _safe_write_bytes(stage_root / "build_env.cmd", "\r\n".join(build_env_lines).encode("ascii"), stage_root, overwrite=overwrite, conflicts=conflicts)

        bc5_env_lines = [
            "@echo off",
            "rem Portable Borland C++ 5.0 (BC5) environment initializer for Borland-built DLLs and utilities.",
            "rem Honors BC5 or BC5_ROOT (e.g. C:\\BC5) or auto-detects common install folders / bcc32.exe on PATH.",
            'if not defined BC5 if defined BC5_ROOT set "BC5=%BC5_ROOT%"',
            'if defined BC5 if exist "%BC5%\\BIN\\bcc32.exe" goto :bc5_ok',
            "for %%p in (C:\\BC5 C:\\BC50 C:\\BC501\\BC5 C:\\Borland\\BC5 D:\\BC5 D:\\BC50) do (",
            '    if not defined BC5 if exist "%%p\\BIN\\bcc32.exe" set "BC5=%%p"',
            ")",
            "if not defined BC5 (",
            "    for /f \"delims=\" %%i in ('where bcc32.exe 2^>nul') do (",
            '        for %%d in ("%%~dpi..") do set "BC5=%%~fd"',
            "    )",
            ")",
            'if not defined BC5 exit /b 1',
            'if not exist "%BC5%\\BIN\\bcc32.exe" exit /b 1',
            ":bc5_ok",
            'set "BC5_ROOT=%BC5%"',
            'if not defined BC5_SDK_INC if defined BC5_SDK_INCLUDE set "BC5_SDK_INC=%BC5_SDK_INCLUDE%"',
            'if not defined BC5_SDK_INC if defined BC5_WINSDK_INC set "BC5_SDK_INC=%BC5_WINSDK_INC%"',
            'if defined BC5_SDK_INC set "BC5_SDK_INCLUDE=%BC5_SDK_INC%"',
            'if defined BC5_SDK_INC set "BC5_WINSDK_INC=%BC5_SDK_INC%"',
            'set "PATH=%BC5%\\BIN;%PATH%"',
            "exit /b 0",
            "",
        ]
        _safe_write_bytes(stage_root / "build_bc5_env.cmd", "\r\n".join(bc5_env_lines).encode("ascii"), stage_root, overwrite=overwrite, conflicts=conflicts)

        build_mod_lines = [
            "@echo off",
            "setlocal",
            'cd /d "%~dp0" || exit /b 1',
            'if "%~1"=="" (',
            "    echo Usage: %~nx0 ^<module_name^>",
            "    exit /b 1",
            ")",
            'set "MOD=%~1"',
            'if not exist "modules\\%MOD%\\build.cmd" (',
            "    echo [ERROR] modules\\%MOD%\\build.cmd not found.",
            "    exit /b 1",
            ")",
            'call "%~dp0build_env.cmd" >nul 2>&1 || call "%~dp0build_bc5_env.cmd" >nul 2>&1 || (call "%~dp0build_env.cmd" & exit /b 1)',
            'pushd "modules\\%MOD%" || exit /b 1',
            "call build.cmd",
            'set "RC=%errorlevel%"',
            "popd",
            'if not "%RC%"=="0" exit /b %RC%',
            'if not exist "build\\bin" mkdir "build\\bin"',
            'for %%f in ("modules\\%MOD%\\out\\*.dll" "modules\\%MOD%\\out\\*.exe") do if exist "%%~f" copy /y "%%~f" "build\\bin\\" >nul',
            "echo [OK] %MOD%",
            "exit /b 0",
            "",
        ]
        _safe_write_bytes(stage_root / "build_module.cmd", "\r\n".join(build_mod_lines).encode("ascii"), stage_root, overwrite=overwrite, conflicts=conflicts)

        build_md_lines = [
            "# MajorBBS v10 R34 Workspace — Build Instructions",
            "",
            "No Python is required to build any module.",
            "",
            "1. Install Microsoft Visual C++ Build Tools (x86): VS 2022 (`14.44`) or VS 2026 (`14.50+`), plus optional `v142` (`14.29`) for exact v142 codegen.",
            "2. **Borland C++ 5.0 (81 native BC5 targets — 30 DLLs + 3 service EXEs + 48 console/GUI utility EXEs):**",
            "   - If Borland C++ 5.0 (`BC5=C:\\BC5`, optional `BC5_SDK_INC` for Win32 SDK headers) is installed, `build_bc5_env.cmd` auto-detects it and builds all 81 Borland targets natively (`build_bc5_utils.cmd` builds all 49 Borland utilities in one pass).",
            "   - If Borland C++ 5.0 is **not** installed, `build_all.cmd` prompts:",
            '     `No Borland found, should I build them with MSVC? (will not be byte exact on compile, but source is byte exact) [Y/N]:`',
            "   - Answer `Y` (or set `FALLBACK_MSVC=1` for headless/agent runs) to compile the 49 Borland utilities cleanly with MSVC; answer `N` (or set `FALLBACK_MSVC=0`) to skip them cleanly. Note: the 30 Borland C++ STL/Active-HTML DLLs + `wgssvc` / `wgswelog_exe` require Borland C++ 5.0 and skip cleanly when BC5 is absent.",
            "3. **Host (`wgserver.exe`), `worlnk.dll`, & SDK-linked utilities:** All 14 of 14 `wgserver` subsystems (`198` C files) compile and link cleanly into `modules\\wgserver\\out\\wgserver.exe` (`1,354/1,354` exact R34 exports + stock `wgserver.res` resources) when `MBBS_SDK_INC` points at the free official MBBS v10 SDK headers (`git clone https://github.com/themajorbbs/MBBS-v10-module-SDK`, then `set MBBS_SDK_INC=C:\\MBBS-v10-module-SDK\\inc`).",
            "4. Run `build_all.cmd` to build all available targets into `build\\bin\\`, or `build_module.cmd <name>` for a single module.",
            "5. **PDB troubleshooting:** If a sandboxed VS environment reports `LNK1101: incorrect MSPDB140.DLL version`, set `_LINK_=/DEBUG:NONE` and retry.",
            "6. Read `AGENTS.md` for AI agent workflows, SpannerCG indexing, and opt-in security patches in `patches/`.",
            "",
        ]
        _safe_write_bytes(stage_root / "BUILD.md", "\r\n".join(build_md_lines).encode("utf-8"), stage_root, overwrite=overwrite, conflicts=conflicts)

        cmd_lines = [
            "@echo off",
            "setlocal enabledelayedexpansion",
            'cd /d "%~dp0" || exit /b 1',
            'call "%~dp0build_env.cmd" >nul 2>&1 || call "%~dp0build_bc5_env.cmd" >nul 2>&1 || (call "%~dp0build_env.cmd" & exit /b 1)',
            'call "%~dp0build_bc5_env.cmd" >nul 2>&1',
            'if errorlevel 1 (',
            '    if not defined FALLBACK_MSVC (',
            '        echo.',
            '        set "_ANS="',
            '        set /p "_ANS=No Borland found, should I build them with MSVC? (will not be byte exact on compile, but source is byte exact) [Y/N]: "',
            '        if /i "!_ANS!"=="Y" (set "FALLBACK_MSVC=1") else if /i "!_ANS!"=="YES" (set "FALLBACK_MSVC=1") else (set "FALLBACK_MSVC=0")',
            '    )',
            ') else (',
            '    echo [INFO] Borland C++ 5.0 detected at !BC5! ^(will build Borland targets natively^).',
            ')',
            'if not exist "build\\bin" mkdir "build\\bin"',
            'set "BUILT=0"',
            'set "FAILED=0"',
            'set "FAIL_LIST="',
            "echo Building MajorBBS v10 R34 modules (zero Python required)...",
        ]
        for m in sorted(replayed_mods):
            cmd_lines.append(f'if exist "modules\\{m}\\build.cmd" call :build_one "{m}"')
        cmd_lines.extend([
            "echo.",
            "echo ============================================================",
            "echo MajorBBS v10 R34 Build Summary",
            "echo   Built:   !BUILT!",
            "echo   Failed:  !FAILED!",
            "if defined FAIL_LIST echo   Failures:!FAIL_LIST!",
            "echo   Outputs: %~dp0build\\bin\\",
            "echo ============================================================",
            "if !FAILED! gtr 0 exit /b 1",
            "exit /b 0",
            "",
            ":build_one",
            'set "M=%~1"',
            "echo --- Building %M% ---",
            'pushd "modules\\%M%" || exit /b 1',
            "call build.cmd",
            'set "RC=!errorlevel!"',
            "popd",
            'if "!RC!"=="0" (',
            "    set /a BUILT+=1",
            '    for %%f in ("modules\\%M%\\out\\*.dll" "modules\\%M%\\out\\*.exe") do if exist "%%~f" copy /y "%%~f" "build\\bin\\" >nul',
            ") else (",
            "    echo [FAIL] %M% ^(exit code !RC!^)",
            "    set /a FAILED+=1",
            '    set "FAIL_LIST=!FAIL_LIST! %M%"',
            ")",
            "exit /b 0",
            "",
        ])
        _safe_write_bytes(stage_root / "build_all.cmd", "\r\n".join(cmd_lines).encode("ascii"), stage_root, overwrite=overwrite, conflicts=conflicts)

        if conflicts:
            log(
                f"NOTE: Preserved {len(conflicts)} locally modified file(s). "
                f"Incoming updates and .update.patch diffs were saved in {stage_root / '.studio_updates'} "
                f"for review/approval (pass --overwrite to replace directly)."
            )

        total_files = sum(1 for p in stage_root.rglob("*") if p.is_file())
        if is_zip_out:
            output_path.parent.mkdir(parents=True, exist_ok=True)
            log(f"Creating {output_path} ...")
            with zipfile.ZipFile(output_path, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
                for p in sorted(stage_root.rglob("*")):
                    if p.is_file():
                        zf.write(p, p.relative_to(stage_root).as_posix())

    wall = round(time.monotonic() - t0, 2)
    log(f"DONE: {output_path} ({len(replayed_mods)} modules, {msg_h_count} .MSG headers, {total_files} files in {wall}s)")
    return {"ok": True, "output": str(output_path), "modules": len(replayed_mods), "files": total_files, "conflicts": len(conflicts), "wall_s": wall}


def _launch_gui() -> int:
    import tkinter as tk
    from tkinter import filedialog, messagebox, scrolledtext, ttk

    root = tk.Tk()
    root.title(f"MajorBBS v10 Agent Studio v{__version__}")
    root.geometry("740x500")

    inp_var = tk.StringVar(value="C:\\BBSV10" if platform.system() == "Windows" else "")
    out_var = tk.StringVar(value="C:\\BBSV10\\src" if platform.system() == "Windows" else str(Path.home() / "TheMajorBBSv10_R34_Source.zip"))
    gh_var = tk.StringVar()
    env_var = tk.BooleanVar(value=True)

    frm = ttk.Frame(root)
    frm.pack(fill=tk.X, padx=12, pady=8)

    ttk.Label(frm, text="MajorBBS v10 R34 Install Folder (e.g. C:\\BBSV10) or .zip:").grid(row=0, column=0, sticky=tk.W)
    ttk.Entry(frm, textvariable=inp_var, width=56).grid(row=1, column=0, sticky=tk.EW, padx=(0, 6))
    bb = ttk.Frame(frm)
    bb.grid(row=1, column=1)
    ttk.Button(bb, text="Folder...", command=lambda: inp_var.set(filedialog.askdirectory() or inp_var.get())).pack(side=tk.LEFT, padx=2)
    ttk.Button(bb, text=".zip...", command=lambda: inp_var.set(filedialog.askopenfilename(filetypes=[("Zip", "*.zip")]) or inp_var.get())).pack(side=tk.LEFT, padx=2)

    ttk.Label(frm, text="Output Folder (e.g. C:\\BBSV10\\src) or .zip:").grid(row=2, column=0, sticky=tk.W, pady=(8, 0))
    ttk.Entry(frm, textvariable=out_var, width=56).grid(row=3, column=0, sticky=tk.EW, padx=(0, 6))
    ob = ttk.Frame(frm)
    ob.grid(row=3, column=1)
    ttk.Button(ob, text="Folder...", command=lambda: out_var.set(filedialog.askdirectory() or out_var.get())).pack(side=tk.LEFT, padx=2)
    ttk.Button(ob, text="Save .zip...", command=lambda: out_var.set(filedialog.asksaveasfilename(defaultextension=".zip", initialfile="TheMajorBBSv10_R34_Source.zip") or out_var.get())).pack(side=tk.LEFT, padx=2)

    ttk.Label(frm, text="Ghidra 12.2 Folder (optional — auto-downloaded with portable JDK 25 if blank):").grid(row=4, column=0, sticky=tk.W, pady=(8, 0))
    ttk.Entry(frm, textvariable=gh_var, width=56).grid(row=5, column=0, sticky=tk.EW, padx=(0, 6))
    ttk.Button(frm, text="Browse...", command=lambda: gh_var.set(filedialog.askdirectory() or gh_var.get())).grid(row=5, column=1, sticky=tk.E)

    ttk.Checkbutton(frm, text="Back up stock binaries to backups\\stock_r34\\ (never touches live .DAT/.MCV)", variable=env_var).grid(row=6, column=0, columnspan=2, sticky=tk.W, pady=(8, 0))
    frm.columnconfigure(0, weight=1)

    prog = ttk.Progressbar(root, mode="determinate")
    prog.pack(fill=tk.X, padx=12, pady=(4, 6))
    log_box = scrolledtext.ScrolledText(root, height=13, state=tk.DISABLED)
    log_box.pack(fill=tk.BOTH, expand=True, padx=12, pady=(0, 10))

    def append(msg: str) -> None:
        def _d() -> None:
            log_box.configure(state=tk.NORMAL)
            log_box.insert(tk.END, msg + "\n")
            log_box.see(tk.END)
            log_box.configure(state=tk.DISABLED)
        root.after(0, _d)

    def set_p(c: int, t: int, lbl: str) -> None:
        def _d() -> None:
            prog["maximum"] = max(1, t)
            prog["value"] = c
            append(f"[{c}/{t}] {lbl}")
        root.after(0, _d)

    btn = ttk.Button(root, text="Prepare MajorBBS v10 Workspace")
    def start() -> None:
        if not inp_var.get().strip() or not out_var.get().strip():
            messagebox.showerror("Missing Paths", "Select both an input MajorBBS v10 path and an output path.")
            return
        btn.configure(state=tk.DISABLED)
        def _w() -> None:
            try:
                res = run_studio(
                    Path(inp_var.get().strip()),
                    Path(out_var.get().strip()),
                    ghidra_home=Path(gh_var.get().strip()) if gh_var.get().strip() else None,
                    setup_env=env_var.get(),
                    log=append,
                    progress=set_p,
                )
                root.after(0, lambda: messagebox.showinfo("Ready!", f"Workspace ready at:\n{res['output']}\n({res['modules']} modules, {res['files']} files)"))
            except Exception as exc:
                append(f"[ERROR] {exc}")
                root.after(0, lambda: messagebox.showerror("Error", str(exc)))
            finally:
                root.after(0, lambda: btn.configure(state=tk.NORMAL))
        threading.Thread(target=_w, daemon=True).start()

    btn.configure(command=start)
    btn.pack(pady=6)
    root.mainloop()
    return 0


def main() -> int:
    if len(sys.argv) == 1:
        return _launch_gui()
    ap = argparse.ArgumentParser(description=f"MajorBBS v10 Agent Studio v{__version__} — Zero-IP Workspace, Patch & Source Generator")
    ap.add_argument("--version", action="version", version=f"mbbs10-agent-studio {__version__}")

    # Workspace generation options
    ap.add_argument("--input", default=None, type=Path, help="Installed MajorBBS v10 folder (e.g. C:\\BBSV10) or TheMajorBBSv10_R34.zip")
    ap.add_argument("--output", default=None, type=Path, help="Output workspace folder (e.g. C:\\BBSV10\\src) or .zip path")
    ap.add_argument("--recipes", default=None, type=Path)
    ap.add_argument("--sdk-dir", default=None, type=Path)
    ap.add_argument("--ghidra-home", default=None, type=Path)
    ap.add_argument("--java-home", default=None, type=Path, help="Optional JDK 25+ home (auto-downloaded into local portable cache if omitted)")
    ap.add_argument("--project-dir", default=None, type=Path)
    ap.add_argument("--lifts-cache", default=None, type=Path)
    ap.add_argument("--no-auto-download", action="store_true", help="Disable automatic one-time download of portable Ghidra 12.2 + Temurin JDK 25")
    ap.add_argument("--jobs", default=None, type=int, help="Parallel Ghidra headless lift workers (default: auto up to 4)")
    ap.add_argument("--setup-env", action="store_true", help="Back up stock binaries safely (never touches live .DAT/.MCV)")
    ap.add_argument("--overwrite", action="store_true", help="Overwrite locally modified files in an existing output folder (default: preserve and write .studio_updates/*.update.patch)")

    # Zero-IP .zpatch & 3-way merge options
    ap.add_argument("--apply-patch", default=None, type=Path, help="Apply a .zpatch (or standard .patch) to --workspace using 3-way merge when locally modified")
    ap.add_argument("--export-patch", default=None, type=Path, help="Export a standard unified .patch file from a Zero-IP .zpatch using --workspace stock BASE")
    ap.add_argument("--make-zpatch", action="store_true", help="Create a Zero-IP .zpatch from modified files in --workspace compared to stock BASE")
    ap.add_argument("--workspace", default=None, type=Path, help="Generated workspace folder (e.g. C:\\BBSV10\\src) for --apply-patch / --export-patch / --make-zpatch")
    ap.add_argument("--out", default=None, type=Path, help="Output file path for --export-patch or --make-zpatch")
    ap.add_argument("--name", default=None, type=str, help="Patch name metadata for --make-zpatch")
    ap.add_argument("--description", default="", type=str, help="Patch description metadata for --make-zpatch")
    ap.add_argument("--files", default=None, type=str, help="Optional comma-separated relative paths under --workspace for --make-zpatch")
    ap.add_argument("--dry-run", action="store_true", help="Check whether --apply-patch merges cleanly without writing changes")

    args = ap.parse_args()

    if args.apply_patch:
        ws = args.workspace or Path(".")
        res = apply_patch_file(args.apply_patch, ws, dry_run=args.dry_run)
        for item in res.get("files", []):
            print(f"  [{item['status']}] {item['path']}")
        if not res["ok"]:
            if res.get("stderr"):
                print(res["stderr"], file=sys.stderr)
            print(f"[CONFLICT] {res['patch']} had merge conflicts — inspect <<<<<<< markers.", file=sys.stderr)
            return 1
        print(f"[OK] {'Dry-run clean' if args.dry_run else 'Applied'}: {res['patch']}")
        return 0

    if args.export_patch:
        ws = args.workspace or Path(".")
        zdata = json.loads(args.export_patch.read_text("utf-8"))
        unified = export_unified_patch(zdata, ws)
        if args.out:
            args.out.parent.mkdir(parents=True, exist_ok=True)
            args.out.write_bytes(unified)
            print(f"[OK] Exported unified patch to {args.out} ({len(unified)} bytes)")
        else:
            sys.stdout.buffer.write(unified)
        return 0

    if args.make_zpatch:
        ws = args.workspace or Path(".")
        if not args.out:
            ap.error("--make-zpatch requires --out <path.zpatch>")
        pname = args.name or args.out.stem
        rels = [x.strip() for x in args.files.split(",") if x.strip()] if args.files else None
        zdata = make_zpatch_from_workspace(ws, name=pname, description=args.description, relpaths=rels)
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(zdata, indent=2) + "\n", encoding="utf-8")
        print(f"[OK] Created Zero-IP .zpatch at {args.out} ({len(zdata['files'])} file(s))")
        return 0

    if not args.input or not args.output:
        ap.error("Workspace generation requires --input and --output (or use --apply-patch / --export-patch / --make-zpatch).")

    run_studio(
        args.input,
        args.output,
        recipes_dir=args.recipes,
        sdk_dir=args.sdk_dir,
        ghidra_home=args.ghidra_home,
        java_home=args.java_home,
        project_dir=args.project_dir,
        lifts_cache_dir=args.lifts_cache,
        auto_download=not args.no_auto_download,
        lift_workers=args.jobs,
        setup_env=args.setup_env,
        overwrite=args.overwrite,
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
