#!/usr/bin/env python3
"""Zero-IP Patch Engine (.zpatch) with 3-Way Merge & Unified .patch Export.

A `.zpatch` file stores ZERO original/stock source lines:
- Only target relative path, stock file SHA-256, and per-hunk
  `(start_line, delete_count, delete_sha256, insert[])` where `insert` contains
  strictly the patch author's newly written (MIT-licensed) lines.
- Against a user's local stock `BASE` (stored in `.studio_base.zip` or initial
  Git commit), a `.zpatch` can:
    1. Apply cleanly to unmodified stock files.
    2. 3-way merge (`OURS` + `BASE` + `THEIRS`) into already-modded files or
       stacked community patches via `git merge-file` (with a built-in pure
       Python 3-way merge fallback when `git` is unavailable).
    3. Export a standard unified diff (`.patch`) locally on demand.
    4. Be created directly from local edits in a workspace (`make_zpatch`) so
       contributors can submit Zero-IP PRs without ever committing stock code.
"""
from __future__ import annotations

import difflib
import hashlib
import json
import shutil
import subprocess
import tempfile
import zipfile
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Tuple

ZPATCH_FORMAT = "mbbs10-zpatch/1"
STUDIO_BASE_ARCHIVE = ".studio_base.zip"


class ZPatchError(RuntimeError):
    """Raised when a .zpatch is malformed or does not match stock BASE."""


def _sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _normalize_lf(data: bytes) -> bytes:
    return data.replace(b"\r\n", b"\n")


def _detect_eol(data: bytes) -> str:
    return "crlf" if b"\r\n" in data else "lf"


def _split_lines_lf(data: bytes) -> List[str]:
    """Decode latin1 and split into logical lines without trailing newlines."""
    text = _normalize_lf(data).decode("latin1")
    if not text:
        return []
    return text.split("\n")[:-1] if text.endswith("\n") else text.split("\n")


def _has_trailing_nl(data: bytes) -> bool:
    return data.endswith(b"\n")


def _join_lines(lines: Sequence[str], eol: str, trailing_nl: bool = True) -> bytes:
    sep = "\r\n" if eol == "crlf" else "\n"
    text = sep.join(lines)
    if trailing_nl and (lines or trailing_nl):
        if lines:
            text += sep
    return text.encode("latin1")


def _hash_lines(lines: Sequence[str]) -> str:
    joined = ("\n".join(lines) + ("\n" if lines else "")).encode("latin1")
    return _sha256_bytes(joined)


def write_base_archive(workspace: Path, base_files: Dict[str, bytes]) -> Path:
    """Persist clean stock files into `<workspace>/.studio_base.zip`."""
    archive = workspace / STUDIO_BASE_ARCHIVE
    archive.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(archive, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
        for rel in sorted(base_files):
            zf.writestr(rel.replace("\\", "/"), base_files[rel])
    return archive


def load_base_file(workspace: Path, relpath: str) -> bytes:
    """Load unmodified stock `BASE` bytes for `relpath` from `.studio_base.zip`
    or fall back to the workspace's initial Git commit."""
    norm = relpath.replace("\\", "/").lstrip("./")
    archive = workspace / STUDIO_BASE_ARCHIVE
    if archive.is_file():
        with zipfile.ZipFile(archive, "r") as zf:
            try:
                return zf.read(norm)
            except KeyError:
                pass

    # Fallback: root commit of local Git repository
    if (workspace / ".git").exists() and shutil.which("git"):
        root_r = subprocess.run(
            ["git", "rev-list", "--max-parents=0", "HEAD"],
            cwd=str(workspace),
            capture_output=True,
            text=True,
        )
        if root_r.returncode == 0 and root_r.stdout.strip():
            root_sha = root_r.stdout.strip().splitlines()[0]
            show_r = subprocess.run(
                ["git", "show", f"{root_sha}:{norm}"],
                cwd=str(workspace),
                capture_output=True,
            )
            if show_r.returncode == 0:
                return show_r.stdout

    raise ZPatchError(
        f"Stock BASE for '{norm}' not found in {archive} (or initial Git commit). "
        f"Re-run mbbs10-agent-studio on this workspace to populate {STUDIO_BASE_ARCHIVE}."
    )


def list_base_files(workspace: Path) -> List[str]:
    archive = workspace / STUDIO_BASE_ARCHIVE
    if archive.is_file():
        with zipfile.ZipFile(archive, "r") as zf:
            return sorted(zf.namelist())
    raise ZPatchError(f"Stock base archive not found: {archive}")


def _apply_hunks_to_base(base_bytes: bytes, file_spec: Dict[str, Any]) -> Tuple[bytes, str]:
    """Verify stock BASE fingerprints and compute THEIRS bytes cleanly."""
    rel = file_spec["path"]
    base_lf = _normalize_lf(base_bytes)
    actual_sha = _sha256_bytes(base_lf)
    expected_sha = file_spec["base_sha256"]
    if actual_sha != expected_sha:
        raise ZPatchError(
            f"Stock BASE hash mismatch for {rel}: expected {expected_sha[:12]}, got {actual_sha[:12]}"
        )

    base_lines = _split_lines_lf(base_bytes)
    eol = file_spec.get("eol") or _detect_eol(base_bytes)
    trailing_nl = _has_trailing_nl(base_bytes)

    hunks = sorted(file_spec.get("hunks", []), key=lambda h: int(h["start_line"]))
    out_lines: List[str] = []
    cursor = 0  # 0-based line index in base_lines

    for idx, h in enumerate(hunks):
        start_1 = int(h["start_line"])
        del_cnt = int(h["delete_count"])
        ins_lines = [str(x) for x in h.get("insert", [])]
        start_0 = start_1 - 1
        if start_0 < cursor or start_0 + del_cnt > len(base_lines):
            raise ZPatchError(
                f"Hunk #{idx} out of range or overlapping in {rel} "
                f"(start_line={start_1}, delete_count={del_cnt}, file_lines={len(base_lines)})"
            )
        deleted = base_lines[start_0 : start_0 + del_cnt]
        del_sha = _hash_lines(deleted)
        if del_sha != h["delete_sha256"]:
            raise ZPatchError(
                f"Hunk #{idx} delete_sha256 mismatch in {rel} at line {start_1}: "
                f"expected {h['delete_sha256'][:12]}, got {del_sha[:12]}"
            )
        out_lines.extend(base_lines[cursor:start_0])
        out_lines.extend(ins_lines)
        cursor = start_0 + del_cnt

    out_lines.extend(base_lines[cursor:])
    return _join_lines(out_lines, eol, trailing_nl=trailing_nl), eol


def _python_merge3(
    ours_lines: List[str],
    base_lines: List[str],
    theirs_lines: List[str],
    ours_label: str,
    theirs_label: str,
) -> Tuple[List[str], bool]:
    """Pure-Python 3-way merge fallback when `git` is not on PATH.
    Returns (merged_lines, had_conflicts)."""
    def _edits(b: List[str], other: List[str]) -> List[Tuple[int, int, List[str]]]:
        sm = difflib.SequenceMatcher(None, b, other, autojunk=False)
        return [
            (i1, i2, other[j1:j2])
            for tag, i1, i2, j1, j2 in sm.get_opcodes()
            if tag != "equal"
        ]

    e_ours = _edits(base_lines, ours_lines)
    e_theirs = _edits(base_lines, theirs_lines)

    out: List[str] = []
    conflicts = False
    pos = 0
    io = 0
    it = 0

    while io < len(e_ours) or it < len(e_theirs):
        if io < len(e_ours) and it < len(e_theirs):
            o1, o2, o_ins = e_ours[io]
            t1, t2, t_ins = e_theirs[it]
            # Check if completely disjoint (strictly before)
            if o2 < t1 or (o2 == t1 and o1 < o2 and t1 < t2):
                out.extend(base_lines[pos:o1])
                out.extend(o_ins)
                pos = o2
                io += 1
            elif t2 < o1 or (t2 == o1 and t1 < t2 and o1 < o2):
                out.extend(base_lines[pos:t1])
                out.extend(t_ins)
                pos = t2
                it += 1
            else:
                # Overlapping or same-position edits
                if o1 == t1 and o2 == t2 and o_ins == t_ins:
                    out.extend(base_lines[pos:o1])
                    out.extend(o_ins)
                    pos = o2
                    io += 1
                    it += 1
                else:
                    span_start = min(o1, t1)
                    span_end = max(o2, t2)
                    # Absorb any chained overlapping edits
                    io += 1
                    it += 1
                    while (io < len(e_ours) and e_ours[io][0] < span_end) or (
                        it < len(e_theirs) and e_theirs[it][0] < span_end
                    ):
                        if io < len(e_ours) and e_ours[io][0] < span_end:
                            span_end = max(span_end, e_ours[io][1])
                            io += 1
                        if it < len(e_theirs) and e_theirs[it][0] < span_end:
                            span_end = max(span_end, e_theirs[it][1])
                            it += 1
                    # Reconstruct ours and theirs slices over [span_start, span_end)
                    def _slice_result(edits_list: List[Tuple[int, int, List[str]]]) -> List[str]:
                        res: List[str] = []
                        c = span_start
                        for a1, a2, ins in edits_list:
                            if a2 < span_start or a1 > span_end:
                                continue
                            if a1 == span_end and a2 == span_end and a1 > span_start:
                                continue
                            res.extend(base_lines[c:a1])
                            res.extend(ins)
                            c = a2
                        res.extend(base_lines[c:span_end])
                        return res

                    o_chunk = _slice_result(e_ours)
                    t_chunk = _slice_result(e_theirs)
                    out.extend(base_lines[pos:span_start])
                    if o_chunk == t_chunk:
                        out.extend(o_chunk)
                    else:
                        conflicts = True
                        out.append(f"<<<<<<< {ours_label}")
                        out.extend(o_chunk)
                        out.append("=======")
                        out.extend(t_chunk)
                        out.append(f">>>>>>> {theirs_label}")
                    pos = span_end
        elif io < len(e_ours):
            o1, o2, o_ins = e_ours[io]
            out.extend(base_lines[pos:o1])
            out.extend(o_ins)
            pos = o2
            io += 1
        else:
            t1, t2, t_ins = e_theirs[it]
            out.extend(base_lines[pos:t1])
            out.extend(t_ins)
            pos = t2
            it += 1

    out.extend(base_lines[pos:])
    return out, conflicts


def merge_three_way(
    ours_bytes: bytes,
    base_bytes: bytes,
    theirs_bytes: bytes,
    *,
    ours_label: str = "ours (workspace)",
    base_label: str = "base (stock R34)",
    theirs_label: str = "theirs (patch)",
) -> Tuple[bytes, bool]:
    """Run a 3-way merge of OURS + BASE + THEIRS, preserving OURS line endings.
    Uses `git merge-file` when `git` is installed, otherwise falls back to
    `_python_merge3`."""
    eol = _detect_eol(ours_bytes)
    trailing_nl = _has_trailing_nl(ours_bytes)

    ours_lf = _normalize_lf(ours_bytes)
    base_lf = _normalize_lf(base_bytes)
    theirs_lf = _normalize_lf(theirs_bytes)

    git_exe = shutil.which("git")
    if git_exe:
        with tempfile.TemporaryDirectory(prefix="zpatch_m3_") as td:
            tdp = Path(td)
            f_ours = tdp / "ours"
            f_base = tdp / "base"
            f_theirs = tdp / "theirs"
            f_ours.write_bytes(ours_lf)
            f_base.write_bytes(base_lf)
            f_theirs.write_bytes(theirs_lf)
            r = subprocess.run(
                [
                    git_exe,
                    "merge-file",
                    "-p",
                    "-L",
                    ours_label,
                    "-L",
                    base_label,
                    "-L",
                    theirs_label,
                    str(f_ours),
                    str(f_base),
                    str(f_theirs),
                ],
                capture_output=True,
            )
            if r.returncode >= 0:
                merged_lf = r.stdout
                had_conflicts = r.returncode > 0
                if eol == "crlf":
                    merged_bytes = merged_lf.replace(b"\n", b"\r\n")
                else:
                    merged_bytes = merged_lf
                return merged_bytes, had_conflicts

    merged_lines, had_conflicts = _python_merge3(
        _split_lines_lf(ours_lf),
        _split_lines_lf(base_lf),
        _split_lines_lf(theirs_lf),
        ours_label,
        theirs_label,
    )
    return _join_lines(merged_lines, eol, trailing_nl=trailing_nl), had_conflicts


def make_zpatch_from_files(
    workspace: Path,
    relpaths: Sequence[str],
    *,
    name: str,
    description: str = "",
    license_id: str = "MIT",
) -> Dict[str, Any]:
    """Create a Zero-IP `.zpatch` dict by diffing modified files in `workspace`
    against clean stock `BASE` from `.studio_base.zip` (or Git root commit)."""
    file_entries: List[Dict[str, Any]] = []
    for raw_rel in relpaths:
        rel = raw_rel.replace("\\", "/").lstrip("./")
        mod_path = workspace / rel
        if not mod_path.is_file():
            raise ZPatchError(f"Modified file not found: {mod_path}")
        base_bytes = load_base_file(workspace, rel)
        mod_bytes = mod_path.read_bytes()

        base_lf = _normalize_lf(base_bytes)
        mod_lf = _normalize_lf(mod_bytes)
        if base_lf == mod_lf:
            continue

        base_lines = _split_lines_lf(base_bytes)
        mod_lines = _split_lines_lf(mod_bytes)
        sm = difflib.SequenceMatcher(None, base_lines, mod_lines, autojunk=False)
        hunks: List[Dict[str, Any]] = []
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            deleted = base_lines[i1:i2]
            inserted = mod_lines[j1:j2]
            hunks.append(
                {
                    "start_line": i1 + 1,
                    "delete_count": i2 - i1,
                    "delete_sha256": _hash_lines(deleted),
                    "insert": inserted,
                }
            )

        spec = {
            "path": rel,
            "base_sha256": _sha256_bytes(base_lf),
            "eol": _detect_eol(base_bytes),
            "hunks": hunks,
        }
        # Self-verify exact round-trip against BASE
        rebuilt, _ = _apply_hunks_to_base(base_bytes, spec)
        if _normalize_lf(rebuilt) != mod_lf:
            raise ZPatchError(f"Internal round-trip verification failed for {rel}")
        file_entries.append(spec)

    if not file_entries:
        raise ZPatchError("No differences found compared to stock BASE.")

    return {
        "format": ZPATCH_FORMAT,
        "name": name,
        "description": description,
        "license": license_id,
        "files": file_entries,
    }


def make_zpatch_from_workspace(
    workspace: Path,
    *,
    name: str,
    description: str = "",
    relpaths: Optional[Sequence[str]] = None,
) -> Dict[str, Any]:
    """Scan modified `modules/` files (or explicit `relpaths`) and build a `.zpatch`."""
    if relpaths is None:
        candidates = [
            rel
            for rel in list_base_files(workspace)
            if (workspace / rel).is_file()
            and _normalize_lf((workspace / rel).read_bytes())
            != _normalize_lf(load_base_file(workspace, rel))
        ]
    else:
        candidates = list(relpaths)
    return make_zpatch_from_files(workspace, candidates, name=name, description=description)


def export_unified_patch(zpatch_data: Dict[str, Any], workspace: Path) -> bytes:
    """Materialize a standard unified diff (`.patch`) from a Zero-IP `.zpatch`
    using the user's local stock `BASE`."""
    if zpatch_data.get("format") != ZPATCH_FORMAT:
        raise ZPatchError(f"Unsupported zpatch format: {zpatch_data.get('format')!r}")

    chunks: List[bytes] = []
    for file_spec in zpatch_data.get("files", []):
        rel = file_spec["path"]
        base_bytes = load_base_file(workspace, rel)
        theirs_bytes, eol = _apply_hunks_to_base(base_bytes, file_spec)

        base_lines = [l + "\n" for l in _split_lines_lf(base_bytes)]
        theirs_lines = [l + "\n" for l in _split_lines_lf(theirs_bytes)]
        diff_lines = list(
            difflib.unified_diff(
                base_lines,
                theirs_lines,
                fromfile=f"a/{rel}",
                tofile=f"b/{rel}",
                n=3,
            )
        )
        out_parts: List[bytes] = []
        for dl in diff_lines:
            if dl.startswith(("--- ", "+++ ", "@@ ")):
                out_parts.append(dl.encode("latin1"))
            else:
                if eol == "crlf":
                    out_parts.append(dl[:-1].encode("latin1") + b"\r\n")
                else:
                    out_parts.append(dl.encode("latin1"))
        chunks.append(b"".join(out_parts))

    return b"".join(chunks)


def apply_zpatch(
    zpatch_data: Dict[str, Any],
    workspace: Path,
    *,
    dry_run: bool = False,
) -> Dict[str, Any]:
    """Apply a `.zpatch` to `workspace`, automatically using 3-way merge when
    the target file has already been customized or patched."""
    if zpatch_data.get("format") != ZPATCH_FORMAT:
        raise ZPatchError(f"Unsupported zpatch format: {zpatch_data.get('format')!r}")

    patch_name = zpatch_data.get("name", "zpatch")
    results: List[Dict[str, str]] = []
    planned_writes: List[Tuple[Path, bytes]] = []
    had_any_conflict = False

    for file_spec in zpatch_data.get("files", []):
        rel = file_spec["path"]
        target = workspace / rel
        if not target.is_file():
            raise ZPatchError(f"Target file not found in workspace: {target}")

        base_bytes = load_base_file(workspace, rel)
        theirs_bytes, _eol = _apply_hunks_to_base(base_bytes, file_spec)
        ours_bytes = target.read_bytes()

        ours_lf = _normalize_lf(ours_bytes)
        base_lf = _normalize_lf(base_bytes)
        theirs_lf = _normalize_lf(theirs_bytes)

        if ours_lf == theirs_lf:
            results.append({"path": rel, "status": "already_applied"})
            continue

        if ours_lf == base_lf:
            planned_writes.append((target, theirs_bytes))
            results.append({"path": rel, "status": "applied_clean"})
            continue

        # Target file was modified locally or by another patch -> 3-way merge!
        merged_bytes, conflicted = merge_three_way(
            ours_bytes,
            base_bytes,
            theirs_bytes,
            ours_label="ours (workspace)",
            base_label="base (stock R34)",
            theirs_label=f"theirs ({patch_name})",
        )
        planned_writes.append((target, merged_bytes))
        if conflicted:
            had_any_conflict = True
            results.append({"path": rel, "status": "conflict"})
        else:
            results.append({"path": rel, "status": "merged_3way"})

    if not dry_run:
        for dest, data in planned_writes:
            dest.write_bytes(data)

    return {
        "ok": not had_any_conflict,
        "patch": patch_name,
        "conflicts": had_any_conflict,
        "dry_run": dry_run,
        "files": results,
    }


def apply_patch_file(
    patch_path: Path,
    workspace: Path,
    *,
    dry_run: bool = False,
) -> Dict[str, Any]:
    """Apply either a Zero-IP `.zpatch` or a standard unified `.patch` (via
    `git apply --3way` / `git apply`)."""
    if patch_path.suffix.lower() == ".zpatch":
        data = json.loads(patch_path.read_text("utf-8"))
        return apply_zpatch(data, workspace, dry_run=dry_run)

    # Standard unified .patch path
    git_exe = shutil.which("git")
    if not git_exe:
        raise ZPatchError("`git` is required to apply standard .patch files; use .zpatch for zero-dependency applying.")

    cmd = [git_exe, "apply"]
    if dry_run:
        cmd.append("--check")
    elif (workspace / ".git").exists():
        cmd.append("--3way")
    cmd.append(str(patch_path.resolve()))
    r = subprocess.run(cmd, cwd=str(workspace), capture_output=True, text=True)
    if r.returncode != 0:
        return {
            "ok": False,
            "patch": patch_path.name,
            "conflicts": True,
            "dry_run": dry_run,
            "stderr": r.stderr.strip(),
            "files": [],
        }
    return {
        "ok": True,
        "patch": patch_path.name,
        "conflicts": False,
        "dry_run": dry_run,
        "files": [{"path": patch_path.name, "status": "applied_git"}],
    }


def materialize_all_zpatches(workspace: Path) -> int:
    """Materialize standard unified `.patch` companions locally for every
    `.zpatch` inside `<workspace>/patches/` using `<workspace>/.studio_base.zip`."""
    p_root = workspace / "patches"
    if not p_root.is_dir():
        return 0
    count = 0
    for zp in sorted(p_root.rglob("*.zpatch")):
        try:
            data = json.loads(zp.read_text("utf-8"))
            if data.get("format") != ZPATCH_FORMAT:
                continue
            unified = export_unified_patch(data, workspace)
            out_patch = zp.with_suffix(".patch")
            out_patch.write_bytes(unified)
            count += 1
        except Exception:
            continue
    return count
