"""Ghidra 12.2 + JDK 25+ Engine Check & Deterministic Batched Lifter.

Enforces:
  - Pinned Ghidra `12.2` availability and JDK `25+` availability.
  - Clear Apache-2.0 release URL and default cache dir if missing.
  - Zero dot-prefixed path components in Ghidra project directories (Ghidra's
    project manager rejects or misbehaves on dot-prefixed segments like `.cache`).
"""
from __future__ import annotations

import hashlib
import json
import os
import platform
import re
import shutil
import stat
import subprocess
import tarfile
import tempfile
import threading
import time
import urllib.request
import zipfile
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
from typing import Any, Callable, Dict, List, Optional, Sequence, Tuple

PINNED_GHIDRA_VERSION = "12.2"
MIN_JDK_MAJOR = 25
GHIDRA_RELEASE_URL = (
    "https://github.com/NationalSecurityAgency/ghidra/releases/tag/Ghidra_12.2_build"
)
GHIDRA_ZIP_URL = (
    "https://github.com/NationalSecurityAgency/ghidra/releases/download/"
    "Ghidra_12.2_build/ghidra_12.2_PUBLIC_20261016.zip"
)
GHIDRA_ZIP_SHA256 = "2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67"

# Pinned Eclipse Temurin 25 JDK portable archives (Adoptium official releases)
_TEMURIN25_ASSETS: Dict[Tuple[str, str], Tuple[str, str, str]] = {
    ("windows", "x64"): (
        "https://github.com/adoptium/temurin25-binaries/releases/download/"
        "jdk-25.0.5.1%2B2/OpenJDK25U-jdk_x64_windows_hotspot_25.0.5.1_2.zip",
        "849d380ab0a64d9098e7d3a2de28beb73841c3b255c8284f019ccd8748c5eb5b",
        "zip",
    ),
    ("linux", "x64"): (
        "https://github.com/adoptium/temurin25-binaries/releases/download/"
        "jdk-25.0.5.1%2B2/OpenJDK25U-jdk_x64_linux_hotspot_25.0.5.1_2.tar.gz",
        "760f91b22c3efc9bd1b64ff950598231be82928cc807e30691a0e7a2995a62c0",
        "tar.gz",
    ),
}

_IS_WINDOWS = os.name == "nt"


def default_tools_dir() -> Path:
    """Return the per-user portable tools cache dir (no admin rights required)."""
    env_dir = os.environ.get("MBBS10_TOOLS_DIR")
    if env_dir:
        return Path(env_dir).expanduser()
    if _IS_WINDOWS:
        base = Path(os.environ.get("LOCALAPPDATA") or (Path.home() / "AppData" / "Local"))
        return base / "mbbs10-studio" / "tools"
    base = Path(os.environ.get("XDG_CACHE_HOME") or (Path.home() / ".cache"))
    return base / "mbbs10-studio" / "tools"


DEFAULT_GHIDRA_CACHE_DIR = Path.home() / ".cache" / "byo-replay" / "engines" / "ghidra-12.2-PUBLIC"
_DEFAULT_PROJECT_BASE = Path(tempfile.gettempdir() if _IS_WINDOWS else "/tmp") / "byo_replay_ghidra_proj"

_DEFAULT_SEARCH_HOMES = [
    Path("/opt/ghidra"),
    DEFAULT_GHIDRA_CACHE_DIR,
    Path("/usr/share/ghidra"),
    Path("/usr/local/ghidra"),
]


class GhidraEngineError(RuntimeError):
    """Raised when Ghidra or JDK requirements or path invariants are violated."""


def validate_ghidra_project_path(proj_path: Path) -> Path:
    """Reject any path containing a dot-prefixed directory/component (e.g. `.cache`).

    Ghidra headless fails or behaves non-deterministically when project paths
    contain dot-prefixed path segments. Always place Ghidra projects under a
    clean path such as `/tmp/byo_replay_ghidra_proj`.
    """
    resolved = proj_path.expanduser().resolve()
    bad = [part for part in resolved.parts if part.startswith(".") and part not in (".", "..")]
    if bad:
        raise GhidraEngineError(
            f"Ghidra project path {str(resolved)!r} contains dot-prefixed component(s) {bad!r}; "
            f"use a clean temp path with NO dot-prefixed directories (e.g. /tmp/byo_replay_ghidra_proj)."
        )
    return resolved


def _probe_jdk_bin(java_bin: Path) -> Dict[str, Any]:
    """Check one candidate `java[.exe]` binary and confirm it belongs to a JDK >= MIN_JDK_MAJOR."""
    javac_name = "javac.exe" if _IS_WINDOWS else "javac"
    resolved = java_bin.resolve()
    jdk_home = resolved.parent.parent if resolved.parent.name.lower() == "bin" else None
    try:
        proc = subprocess.run(
            [str(java_bin), "-XshowSettings:properties", "-version"],
            capture_output=True,
            text=True,
            timeout=15,
        )
        out = (proc.stderr or "") + "\n" + (proc.stdout or "")
    except Exception as exc:
        return {
            "found": True,
            "path": str(java_bin),
            "home": str(jdk_home) if jdk_home else None,
            "raw_version": None,
            "major": None,
            "has_javac": False,
            "ok": False,
            "message": f"Failed to invoke {java_bin}: {exc}",
        }

    m_home = re.search(r"^\s*java\.home\s*=\s*(.+?)\s*$", out, re.MULTILINE)
    if m_home:
        prop_home = Path(m_home.group(1).strip())
        if prop_home.is_dir():
            jdk_home = prop_home

    has_javac = bool(
        (jdk_home is not None and (jdk_home / "bin" / javac_name).is_file())
        or (java_bin.parent / javac_name).is_file()
    )

    m = re.search(r'version\s+"(\d+)(?:\.(\d+))?[^"]*"', out)
    if not m:
        return {
            "found": True,
            "path": str(java_bin),
            "home": str(jdk_home) if jdk_home else None,
            "raw_version": out.strip().splitlines()[0] if out.strip() else "",
            "major": None,
            "has_javac": has_javac,
            "ok": False,
            "message": f"Could not parse JDK version from: {out.strip()!r}",
        }
    major = int(m.group(1))
    raw_ver = m.group(0)
    ok = (major >= MIN_JDK_MAJOR) and has_javac
    if ok:
        msg = f"JDK {major} detected at {jdk_home or java_bin} (meets JDK {MIN_JDK_MAJOR}+ requirement)"
    elif major < MIN_JDK_MAJOR:
        msg = f"JDK {major} at {java_bin} is below required JDK {MIN_JDK_MAJOR}+"
    else:
        msg = f"Java {major} at {java_bin} is a JRE without {javac_name} (JDK {MIN_JDK_MAJOR}+ required)"
    return {
        "found": True,
        "path": str(java_bin),
        "home": str(jdk_home) if jdk_home else None,
        "raw_version": raw_ver,
        "major": major,
        "has_javac": has_javac,
        "ok": ok,
        "message": msg,
    }


def detect_jdk_version(
    java_home: Optional[Path] = None,
    tools_dir: Optional[Path] = None,
) -> Dict[str, Any]:
    """Detect installed or cached portable JDK 25+."""
    java_exe = "java.exe" if _IS_WINDOWS else "java"
    tdir = tools_dir or default_tools_dir()
    candidates: List[Path] = []
    if java_home is not None:
        candidates.append(java_home.expanduser() / "bin" / java_exe)
    env_jh = os.environ.get("JAVA_HOME")
    if env_jh:
        candidates.append(Path(env_jh).expanduser() / "bin" / java_exe)
    candidates.append(tdir / f"jdk-{MIN_JDK_MAJOR}" / "bin" / java_exe)
    which_java = shutil.which("java")
    if which_java:
        candidates.append(Path(which_java))

    seen: set[str] = set()
    first_bad: Optional[Dict[str, Any]] = None
    for cand in candidates:
        key = str(cand)
        if key in seen or not cand.is_file():
            continue
        seen.add(key)
        info = _probe_jdk_bin(cand)
        if info["ok"]:
            return info
        if first_bad is None:
            first_bad = info

    if first_bad is not None:
        return first_bad
    return {
        "found": False,
        "path": None,
        "home": None,
        "raw_version": None,
        "major": None,
        "has_javac": False,
        "ok": False,
        "message": f"JDK {MIN_JDK_MAJOR}+ not found on PATH, JAVA_HOME, or portable cache.",
    }


def _read_ghidra_properties(home: Path) -> Dict[str, str]:
    props_path = home / "Ghidra" / "application.properties"
    if not props_path.exists():
        return {}
    props: Dict[str, str] = {}
    for line in props_path.read_text("utf-8", errors="ignore").splitlines():
        line = line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        k, v = line.split("=", 1)
        props[k.strip()] = v.strip()
    return props


def _headless_launcher(home: Path) -> Optional[Path]:
    names = ("analyzeHeadless", "analyzeHeadless.bat")
    if _IS_WINDOWS:
        names = names[::-1]
    for name in names:
        launcher = home / "support" / name
        if launcher.is_file():
            return launcher
    return None


def _is_pinned_public_ghidra(home: Path) -> bool:
    props = _read_ghidra_properties(home)
    ver = props.get("application.version", "")
    rel = props.get("application.release.name", "")
    return ver.startswith(PINNED_GHIDRA_VERSION) and rel.upper() == "PUBLIC"


def find_ghidra_home(
    explicit_home: Optional[Path] = None,
    tools_dir: Optional[Path] = None,
) -> Optional[Path]:
    """Locate a Ghidra installation, preferring pinned 12.2 PUBLIC."""
    tdir = tools_dir or default_tools_dir()
    candidates: List[Path] = []
    if explicit_home is not None:
        candidates.append(explicit_home.expanduser())
    env_home = os.environ.get("GHIDRA_INSTALL_DIR") or os.environ.get("GHIDRA_HOME")
    if env_home:
        candidates.append(Path(env_home).expanduser())
    candidates.append(tdir / f"ghidra-{PINNED_GHIDRA_VERSION}-PUBLIC")
    candidates.extend(_DEFAULT_SEARCH_HOMES)

    first_valid: Optional[Path] = None
    for cand in candidates:
        if _headless_launcher(cand) is not None:
            if _is_pinned_public_ghidra(cand):
                return cand
            if first_valid is None:
                first_valid = cand
    return first_valid


def check_engine(
    ghidra_home: Optional[Path] = None,
    project_dir: Optional[Path] = None,
    java_home: Optional[Path] = None,
    tools_dir: Optional[Path] = None,
) -> Dict[str, Any]:
    """Verify local Ghidra 12.2 + JDK 25+ readiness and optional project path hygiene."""
    tdir = tools_dir or default_tools_dir()
    jdk = detect_jdk_version(java_home=java_home, tools_dir=tdir)
    home = find_ghidra_home(ghidra_home, tools_dir=tdir)
    gh_info: Dict[str, Any]
    if home is None:
        gh_info = {
            "found": False,
            "home": None,
            "analyze_headless": None,
            "version": None,
            "release_name": None,
            "ok": False,
            "release_url": GHIDRA_RELEASE_URL,
            "cache_dir": str(tdir / f"ghidra-{PINNED_GHIDRA_VERSION}-PUBLIC"),
            "message": (
                f"Ghidra {PINNED_GHIDRA_VERSION} not found. Download Apache-2.0 release from "
                f"{GHIDRA_RELEASE_URL} or allow Studio auto-bootstrap."
            ),
        }
    else:
        props = _read_ghidra_properties(home)
        ver = props.get("application.version", "")
        rel = props.get("application.release.name", "")
        ok = ver.startswith(PINNED_GHIDRA_VERSION) and (rel.upper() == "PUBLIC")
        gh_info = {
            "found": True,
            "home": str(home),
            "analyze_headless": str(_headless_launcher(home)),
            "version": ver,
            "release_name": rel,
            "ok": ok,
            "release_url": GHIDRA_RELEASE_URL,
            "cache_dir": str(tdir / f"ghidra-{PINNED_GHIDRA_VERSION}-PUBLIC"),
            "message": (
                f"Ghidra {ver} ({rel or 'PUBLIC'}) found at {home}"
                if ok
                else f"Ghidra at {home} is {ver!r} ({rel or 'unknown'}); pinned release is {PINNED_GHIDRA_VERSION} PUBLIC"
            ),
        }

    proj_ok = True
    proj_msg = f"Clean temp project path ({_DEFAULT_PROJECT_BASE})"
    if project_dir is not None:
        try:
            clean = validate_ghidra_project_path(project_dir)
            proj_msg = f"Project path valid (no dot-prefixed components): {clean}"
        except GhidraEngineError as exc:
            proj_ok = False
            proj_msg = str(exc)

    return {
        "ok": bool(jdk["ok"] and gh_info["ok"] and proj_ok),
        "pinned_ghidra_version": PINNED_GHIDRA_VERSION,
        "min_jdk_major": MIN_JDK_MAJOR,
        "ghidra": gh_info,
        "jdk": jdk,
        "project_path": {"ok": proj_ok, "message": proj_msg},
    }


def _download_file(
    url: str,
    dest: Path,
    *,
    label: str,
    expected_sha256: Optional[str] = None,
    log: Callable[[str], None] = print,
    progress: Optional[Callable[[int, int, str], None]] = None,
) -> Path:
    """Download `url` to `dest` with progress reporting and optional SHA-256 verification."""
    dest.parent.mkdir(parents=True, exist_ok=True)
    tmp = dest.with_suffix(dest.suffix + ".part")
    req = urllib.request.Request(url, headers={"User-Agent": "mbbs10-agent-studio/1.0"})
    log(f"Downloading {label} ...")
    hasher = hashlib.sha256()
    try:
        with urllib.request.urlopen(req, timeout=120) as resp, tmp.open("wb") as fh:
            total = int(resp.headers.get("Content-Length") or 0)
            done = 0
            last_pct = -10
            while True:
                chunk = resp.read(1024 * 1024)
                if not chunk:
                    break
                fh.write(chunk)
                hasher.update(chunk)
                done += len(chunk)
                if total > 0:
                    pct = int((done * 100) / total)
                    if pct >= last_pct + 10 or done == total:
                        last_pct = pct
                        mb_done = done / (1024 * 1024)
                        mb_tot = total / (1024 * 1024)
                        msg = f"{label}: {pct}% ({mb_done:.0f}/{mb_tot:.0f} MB)"
                        if progress:
                            progress(pct, 100, msg)
                        else:
                            log(f"  {msg}")
        actual_sha = hasher.hexdigest().lower()
        if expected_sha256 and actual_sha != expected_sha256.lower():
            raise GhidraEngineError(
                f"SHA-256 mismatch downloading {label}: expected {expected_sha256}, got {actual_sha}"
            )
        tmp.replace(dest)
        return dest
    except Exception:
        if tmp.exists():
            try:
                tmp.unlink()
            except OSError:
                pass
        raise


def _extract_archive_preserving_modes(archive: Path, out_dir: Path, kind: str) -> Path:
    """Extract a `.zip` or `.tar.gz` archive into `out_dir` and return the unpacked root dir."""
    out_dir.mkdir(parents=True, exist_ok=True)
    if kind == "zip":
        with zipfile.ZipFile(archive, "r") as zf:
            for info in zf.infolist():
                target = out_dir / info.filename
                if info.is_dir():
                    target.mkdir(parents=True, exist_ok=True)
                    continue
                target.parent.mkdir(parents=True, exist_ok=True)
                with zf.open(info, "r") as src, target.open("wb") as dst:
                    shutil.copyfileobj(src, dst)
                if not _IS_WINDOWS:
                    mode = (info.external_attr >> 16) & 0o777
                    if mode:
                        os.chmod(target, mode)
    else:
        with tarfile.open(archive, "r:gz") as tf:
            try:
                tf.extractall(out_dir, filter="data")
            except TypeError:
                tf.extractall(out_dir)

    entries = [p for p in out_dir.iterdir() if p.name != "__MACOSX"]
    if len(entries) == 1 and entries[0].is_dir():
        inner = entries[0]
        # macOS Temurin bundles place bin/ inside Contents/Home
        if (inner / "Contents" / "Home" / "bin").is_dir():
            return inner / "Contents" / "Home"
        return inner
    return out_dir


def _temurin_download_spec() -> Tuple[str, Optional[str], str]:
    """Return `(url, expected_sha256, archive_kind)` for Eclipse Temurin JDK 25."""
    sys_name = platform.system().lower()
    mach = platform.machine().lower()
    os_key = "windows" if sys_name.startswith("win") else ("mac" if sys_name == "darwin" else "linux")
    arch_key = "aarch64" if mach in ("arm64", "aarch64") else "x64"
    if (os_key, arch_key) in _TEMURIN25_ASSETS:
        return _TEMURIN25_ASSETS[(os_key, arch_key)]
    kind = "zip" if os_key == "windows" else "tar.gz"
    url = (
        f"https://api.adoptium.net/v3/binary/latest/{MIN_JDK_MAJOR}/ga/"
        f"{os_key}/{arch_key}/jdk/hotspot/normal/eclipse"
    )
    return url, None, kind


def _install_portable_archive(
    url: str,
    expected_sha256: Optional[str],
    kind: str,
    dest_dir: Path,
    *,
    label: str,
    log: Callable[[str], None] = print,
    progress: Optional[Callable[[int, int, str], None]] = None,
) -> Path:
    """Download, verify, and atomically install a portable archive to `dest_dir`."""
    dest_dir.parent.mkdir(parents=True, exist_ok=True)
    ext = ".zip" if kind == "zip" else ".tar.gz"
    archive_path = dest_dir.parent / f".tmp_{dest_dir.name}{ext}"
    stage_dir = dest_dir.parent / f"_stage_{dest_dir.name}_{os.getpid()}"
    if stage_dir.exists():
        shutil.rmtree(stage_dir, ignore_errors=True)
    try:
        _download_file(
            url, archive_path, label=label, expected_sha256=expected_sha256, log=log, progress=progress
        )
        log(f"Extracting {label} into {dest_dir} ...")
        unpacked_root = _extract_archive_preserving_modes(archive_path, stage_dir, kind)
        if dest_dir.exists():
            shutil.rmtree(dest_dir)
        shutil.move(str(unpacked_root), str(dest_dir))
        if not _IS_WINDOWS:
            # Ensure Ghidra native decompiler + support scripts are executable on POSIX
            for rel in ("support/analyzeHeadless", "support/launch.sh"):
                p = dest_dir / rel
                if p.is_file():
                    p.chmod(p.stat().st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
            for p in dest_dir.glob("Ghidra/Features/Decompiler/os/*/decompile"):
                if p.is_file():
                    p.chmod(p.stat().st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
        return dest_dir
    finally:
        if archive_path.exists():
            try:
                archive_path.unlink()
            except OSError:
                pass
        if stage_dir.exists():
            shutil.rmtree(stage_dir, ignore_errors=True)


def ensure_engine(
    *,
    ghidra_home: Optional[Path] = None,
    java_home: Optional[Path] = None,
    project_dir: Optional[Path] = None,
    tools_dir: Optional[Path] = None,
    auto_download: bool = True,
    log: Callable[[str], None] = print,
    progress: Optional[Callable[[int, int, str], None]] = None,
) -> Dict[str, Any]:
    """Ensure Ghidra 12.2 PUBLIC + JDK 25+ are ready, auto-bootstrapping portable copies if missing."""
    tdir = tools_dir or default_tools_dir()
    status = check_engine(
        ghidra_home=ghidra_home,
        java_home=java_home,
        project_dir=project_dir,
        tools_dir=tdir,
    )
    if status["ok"] or not auto_download:
        return status

    if not status["jdk"]["ok"] and java_home is None:
        url, sha, kind = _temurin_download_spec()
        jdk_dest = tdir / f"jdk-{MIN_JDK_MAJOR}"
        log(
            f"JDK {MIN_JDK_MAJOR}+ not found locally -- auto-installing portable Eclipse Temurin "
            f"JDK {MIN_JDK_MAJOR} to {jdk_dest} (one-time download, no system changes) ..."
        )
        _install_portable_archive(
            url, sha, kind, jdk_dest,
            label=f"Portable Temurin JDK {MIN_JDK_MAJOR}",
            log=log, progress=progress,
        )

    if not status["ghidra"]["ok"] and ghidra_home is None:
        gh_dest = tdir / f"ghidra-{PINNED_GHIDRA_VERSION}-PUBLIC"
        log(
            f"Ghidra {PINNED_GHIDRA_VERSION} PUBLIC not found locally -- auto-installing portable "
            f"Ghidra {PINNED_GHIDRA_VERSION} PUBLIC to {gh_dest} (one-time download, no system changes) ..."
        )
        _install_portable_archive(
            GHIDRA_ZIP_URL, GHIDRA_ZIP_SHA256, "zip", gh_dest,
            label=f"Ghidra {PINNED_GHIDRA_VERSION} PUBLIC",
            log=log, progress=progress,
        )

    return check_engine(
        ghidra_home=ghidra_home,
        java_home=java_home,
        project_dir=project_dir,
        tools_dir=tdir,
    )


_EXPORT_SCRIPT_JAVA = r"""// Deterministic Ghidra 12.2 Function Decompiler Exporter (`ExportByoFunctions.java`)
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.mem.MemoryBlock;

import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.*;

public class ExportByoFunctions extends GhidraScript {

    private static String jsonEscape(String s) {
        if (s == null) return "null";
        StringBuilder sb = new StringBuilder("\"");
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '"': sb.append("\\\""); break;
                case '\\': sb.append("\\\\"); break;
                case '\b': sb.append("\\b"); break;
                case '\f': sb.append("\\f"); break;
                case '\n': sb.append("\\n"); break;
                case '\r': sb.append("\\r"); break;
                case '\t': sb.append("\\t"); break;
                default:
                    if (c < 0x20 || c > 0x7e) sb.append(String.format("\\u%04x", (int) c));
                    else sb.append(c);
            }
        }
        sb.append("\"");
        return sb.toString();
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            throw new IllegalArgumentException("Usage: ExportByoFunctions <out_json|@manifest_tsv> [entry_addrs_file]");
        }
        String batchKey = null;
        Path outPath;
        String addrsArg = args.length >= 2 ? args[1] : "";
        if (args[0].startsWith("@")) {
            Path manifestPath = Path.of(args[0].substring(1));
            Map<String, String[]> manifest = new HashMap<>();
            for (String line : Files.readAllLines(manifestPath, StandardCharsets.UTF_8)) {
                if (line.isBlank()) continue;
                String[] parts = line.split("\t", -1);
                if (parts.length >= 2) manifest.put(parts[0], parts);
            }
            String execStr = currentProgram.getExecutablePath().replace('\\', '/');
            String[] segs = execStr.split("/");
            batchKey = segs.length >= 2 ? segs[segs.length - 2] : "";
            String[] entry = manifest.get(batchKey);
            if (entry == null) {
                throw new IllegalStateException("No manifest entry for batch key '" + batchKey + "' (" + execStr + ")");
            }
            outPath = Path.of(entry[1]);
            addrsArg = entry.length >= 3 ? entry[2] : "";
        } else {
            outPath = Path.of(args[0]);
        }
        Set<String> targetAddrs = new LinkedHashSet<>();
        if (addrsArg != null && !addrsArg.isEmpty()) {
            for (String line : Files.readAllLines(Path.of(addrsArg), StandardCharsets.UTF_8)) {
                String trimmed = line.trim();
                if (!trimmed.isEmpty() && !trimmed.startsWith("#")) {
                    targetAddrs.add(trimmed.split("\\s+")[0].toLowerCase());
                }
            }
        }

        for (String addrStr : targetAddrs) {
            Address addr = currentProgram.getAddressFactory().getAddress(addrStr);
            if (addr == null) continue;
            if (currentProgram.getListing().getInstructionAt(addr) == null) {
                new DisassembleCommand(addr, null, true).applyTo(currentProgram, monitor);
            }
            if (currentProgram.getFunctionManager().getFunctionAt(addr) == null) {
                new CreateFunctionCmd(addr).applyTo(currentProgram, monitor);
            }
        }

        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.toggleCCode(true);
        ifc.toggleSyntaxTree(false);
        ifc.setSimplificationStyle("decompile");
        if (!ifc.openProgram(currentProgram)) {
            throw new RuntimeException("Failed to open program in DecompInterface");
        }

        List<Function> funcs = new ArrayList<>();
        if (!targetAddrs.isEmpty()) {
            for (String addrStr : targetAddrs) {
                Address addr = currentProgram.getAddressFactory().getAddress(addrStr);
                if (addr != null) {
                    Function f = currentProgram.getFunctionManager().getFunctionAt(addr);
                    if (f != null) funcs.add(f);
                }
            }
        } else {
            FunctionIterator fit = currentProgram.getFunctionManager().getFunctions(true);
            while (fit.hasNext()) {
                Function f = fit.next();
                if (!f.isExternal() && !f.isThunk()) funcs.add(f);
            }
            funcs.sort(Comparator.comparing(Function::getEntryPoint));
        }

        StringBuilder sb = new StringBuilder();
        sb.append("{\n");
        sb.append("  \"program\": ").append(jsonEscape(currentProgram.getName())).append(",\n");
        sb.append("  \"language\": ").append(jsonEscape(currentProgram.getLanguageID().getIdAsString())).append(",\n");
        sb.append("  \"cspec\": ").append(jsonEscape(currentProgram.getCompilerSpec().getCompilerSpecID().getIdAsString())).append(",\n");
        sb.append("  \"blocks\": [\n");
        MemoryBlock[] blocks = currentProgram.getMemory().getBlocks();
        for (int i = 0; i < blocks.length; i++) {
            MemoryBlock b = blocks[i];
            sb.append("    {\"name\": ").append(jsonEscape(b.getName()))
              .append(", \"start\": ").append(jsonEscape(b.getStart().toString()))
              .append(", \"end\": ").append(jsonEscape(b.getEnd().toString()))
              .append(", \"size\": ").append(b.getSize())
              .append(", \"exec\": ").append(b.isExecute())
              .append("}").append(i + 1 < blocks.length ? "," : "").append("\n");
        }
        sb.append("  ],\n  \"functions\": [\n");
        int okCount = 0;
        for (int i = 0; i < funcs.size(); i++) {
            Function f = funcs.get(i);
            Address ep = f.getEntryPoint();
            MemoryBlock blk = currentProgram.getMemory().getBlock(ep);
            String blkName = blk != null ? blk.getName() : "";
            DecompileResults res = ifc.decompileFunction(f, 30, monitor);
            String cCode = "";
            boolean ok = false;
            if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                cCode = res.getDecompiledFunction().getC();
                if (cCode == null) cCode = "";
                ok = true;
                okCount++;
            }
            sb.append("    {\"entry\": ").append(jsonEscape(ep.toString()))
              .append(", \"block\": ").append(jsonEscape(blkName))
              .append(", \"name\": ").append(jsonEscape(f.getName()))
              .append(", \"size\": ").append(f.getBody().getNumAddresses())
              .append(", \"ok\": ").append(ok)
              .append(", \"c\": ").append(jsonEscape(cCode))
              .append("}").append(i + 1 < funcs.size() ? "," : "").append("\n");
        }
        sb.append("  ],\n  \"total_functions\": ").append(funcs.size())
          .append(",\n  \"decompiled_ok\": ").append(okCount).append("\n}\n");
        ifc.dispose();
        Files.writeString(outPath, sb.toString(), StandardCharsets.UTF_8);
        if (batchKey != null) {
            System.out.println("BYO_BATCH_DONE\t" + batchKey);
            System.out.flush();
        }
    }
}
"""


def run_ghidra_lift(
    binary_path: Path,
    out_json: Path,
    entry_addrs: Optional[Sequence[str]] = None,
    ghidra_home: Optional[Path] = None,
    project_base: Path = _DEFAULT_PROJECT_BASE,
    force: bool = False,
) -> Dict[str, Any]:
    """Run one batched headless Ghidra 12.2 lift into `out_json`."""
    return run_ghidra_batch_lift([(binary_path, out_json, entry_addrs)], ghidra_home, project_base, force)[0]


def _pack_lpt_batches(
    pending: Sequence[Tuple[int, Path, Path, Optional[Sequence[str]]]],
    n_workers: int,
    max_per_batch: int = 40,
) -> List[List[Tuple[int, Path, Path, Optional[Sequence[str]]]]]:
    """Pack jobs into LPT size-balanced batches so parallel JVMs finish together."""
    if len(pending) <= 1:
        return [list(pending)] if pending else []
    n_buckets = max(1, min(n_workers, len(pending)))
    # Ensure no bucket exceeds max_per_batch so JVM heap stays bounded
    min_buckets = (len(pending) + max_per_batch - 1) // max_per_batch
    n_buckets = max(n_buckets, min_buckets)

    sized = sorted(
        pending,
        key=lambda item: item[1].stat().st_size if item[1].is_file() else 0,
        reverse=True,
    )
    buckets: List[List[Tuple[int, Path, Path, Optional[Sequence[str]]]]] = [[] for _ in range(n_buckets)]
    loads = [0] * n_buckets
    for item in sized:
        bi = min(range(n_buckets), key=lambda k: (loads[k], len(buckets[k])))
        buckets[bi].append(item)
        loads[bi] += item[1].stat().st_size if item[1].is_file() else 1
    return [b for b in buckets if b]


def _finalize_lift_json(binary_path: Path, raw_path: Path, out_json: Path, wall_s: float) -> Dict[str, Any]:
    """Tokenize Ghidra's raw JSON output and atomically persist the final lift JSON."""
    from .codec import tokenize_c, tokens_sha256

    raw = json.loads(raw_path.read_text("utf-8"))
    bin_sha = hashlib.sha256(binary_path.read_bytes()).hexdigest()
    funcs_out: List[Dict[str, Any]] = []
    for f in raw["functions"]:
        c_code = f["c"].replace("\r\n", "\n")
        try:
            toks = tokenize_c(c_code)
            sha = tokens_sha256(toks)
        except Exception:
            toks = []
            sha = tokens_sha256([])
        funcs_out.append(
            {
                "entry": f["entry"].lower(),
                "block": f["block"],
                "name": f["name"],
                "size": f["size"],
                "ok": f["ok"],
                "num_tokens": len(toks),
                "ghidra_tokens_sha256": sha,
                "c": c_code,
            }
        )

    result = {
        "lifter": f"ghidra-{PINNED_GHIDRA_VERSION}-PUBLIC",
        "binary_sha256": bin_sha,
        "language": raw["language"],
        "cspec": raw["cspec"],
        "wall_s": wall_s,
        "blocks": raw["blocks"],
        "total_functions": raw["total_functions"],
        "decompiled_ok": raw["decompiled_ok"],
        "functions": funcs_out,
    }
    out_json.parent.mkdir(parents=True, exist_ok=True)
    tmp_out = out_json.with_suffix(out_json.suffix + f".tmp.{os.getpid()}")
    tmp_out.write_text(json.dumps(result, indent=2), encoding="utf-8")
    tmp_out.replace(out_json)
    return result


def _spawn_headless_popen(
    cmd: List[str],
    jdk_home: Optional[Path] = None,
) -> subprocess.Popen[str]:
    env = dict(os.environ)
    if jdk_home is not None:
        env["JAVA_HOME"] = str(jdk_home)
        env["PATH"] = str(jdk_home / "bin") + os.pathsep + env.get("PATH", "")
    if _IS_WINDOWS and cmd[0].lower().endswith(".bat"):
        if any(re.search(r'["%!\r\n]', arg) for arg in cmd):
            raise GhidraEngineError("Unsupported character in a Windows Ghidra headless path")
        shell = env.get("COMSPEC", "cmd.exe")
        quoted = " ".join(f'"{arg}"' for arg in cmd)
        return subprocess.Popen(
            f'"{shell}" /d /v:off /s /c "{quoted}"',
            executable=shell,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            encoding="utf-8",
            errors="replace",
            env=env,
        )
    return subprocess.Popen(
        cmd,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        encoding="utf-8",
        errors="replace",
        env=env,
    )


def _lift_batch_jvm(
    batch: Sequence[Tuple[int, Path, Path, Optional[Sequence[str]]]],
    launcher: str,
    project_base: Path,
    *,
    jdk_home: Optional[Path] = None,
    on_item_done: Optional[Callable[[Path], None]] = None,
) -> Dict[int, Dict[str, Any]]:
    """Lift a batch of isolated binaries in a single Ghidra headless JVM using `-readOnly`."""
    out_map: Dict[int, Dict[str, Any]] = {}
    if len(batch) == 1:
        idx, binary_path, out_json, entry_addrs = batch[0]
        res = _lift_binary(binary_path, out_json, entry_addrs, launcher, project_base, jdk_home=jdk_home)
        out_map[idx] = res
        if on_item_done:
            on_item_done(binary_path)
        return out_map

    with tempfile.TemporaryDirectory(prefix="gh_byo_b_", dir=project_base) as tmp:
        tmp_dir = Path(tmp)
        proj_dir = tmp_dir / "proj"
        script_dir = tmp_dir / "scripts"
        batch_in = tmp_dir / "in"
        raw_dir = tmp_dir / "raw"
        proj_dir.mkdir()
        script_dir.mkdir()
        batch_in.mkdir()
        raw_dir.mkdir()
        (script_dir / "ExportByoFunctions.java").write_text(_EXPORT_SCRIPT_JAVA, encoding="utf-8")

        key_to_job: Dict[str, Tuple[int, Path, Path, Path]] = {}
        manifest_lines: List[str] = []
        for k_idx, (orig_idx, binary_path, out_json, entry_addrs) in enumerate(batch):
            key = f"b{k_idx:03d}"
            sub = batch_in / key
            sub.mkdir()
            shutil.copy2(binary_path, sub / binary_path.name)
            raw_path = raw_dir / f"{key}.raw.json"
            addrs_str = ""
            if entry_addrs:
                af = tmp_dir / f"{key}.addrs.txt"
                af.write_text("\n".join(entry_addrs) + "\n", encoding="utf-8")
                addrs_str = str(af)
            manifest_lines.append(f"{key}\t{raw_path}\t{addrs_str}")
            key_to_job[key] = (orig_idx, binary_path, out_json, raw_path)

        manifest_file = tmp_dir / "manifest.tsv"
        manifest_file.write_text("\n".join(manifest_lines) + "\n", encoding="utf-8")

        cmd = [
            launcher, str(proj_dir), "byo_batch",
            "-import", str(batch_in), "-recursive", "-readOnly",
            "-scriptPath", str(script_dir),
            "-postScript", "ExportByoFunctions.java", f"@{manifest_file}",
            "-deleteProject",
        ]

        t0 = time.monotonic()
        t_last = t0
        tail_lines: List[str] = []
        proc = _spawn_headless_popen(cmd, jdk_home=jdk_home)
        assert proc.stdout is not None
        for line in proc.stdout:
            s = line.rstrip("\r\n")
            if s.startswith("BYO_BATCH_DONE\t"):
                key = s.split("\t", 1)[1].strip()
                if key in key_to_job and key_to_job[key][0] not in out_map:
                    orig_idx, binary_path, out_json, raw_path = key_to_job[key]
                    now = time.monotonic()
                    item_wall = round(now - t_last, 2)
                    t_last = now
                    if raw_path.is_file():
                        out_map[orig_idx] = _finalize_lift_json(binary_path, raw_path, out_json, item_wall)
                        if on_item_done:
                            on_item_done(binary_path)
            else:
                tail_lines.append(s)
                if len(tail_lines) > 40:
                    del tail_lines[0]

        timeout_s = max(600, len(batch) * 180)
        rc = proc.wait(timeout=timeout_s)

        # Finalize any item whose raw JSON was written even if stdout marker was buffered/missed
        for key, (orig_idx, binary_path, out_json, raw_path) in key_to_job.items():
            if orig_idx not in out_map and raw_path.is_file():
                out_map[orig_idx] = _finalize_lift_json(
                    binary_path, raw_path, out_json, round((time.monotonic() - t0) / max(1, len(batch)), 2)
                )
                if on_item_done:
                    on_item_done(binary_path)

        missing = [
            (orig_idx, binary_path, out_json, entry_addrs)
            for orig_idx, binary_path, out_json, entry_addrs in batch
            if orig_idx not in out_map
        ]
        if missing:
            if rc != 0 and len(missing) == len(batch):
                raise GhidraEngineError(
                    f"Ghidra batch headless failed rc={rc}:\n" + "\n".join(tail_lines[-25:])
                )
            # Fall back to single-binary lifting for any straggler
            for orig_idx, binary_path, out_json, entry_addrs in missing:
                out_map[orig_idx] = _lift_binary(
                    binary_path, out_json, entry_addrs, launcher, project_base, jdk_home=jdk_home
                )
                if on_item_done:
                    on_item_done(binary_path)

    return out_map


def run_ghidra_batch_lift(
    binaries: Sequence[Tuple[Path, Path, Optional[Sequence[str]]]],
    ghidra_home: Optional[Path] = None,
    project_base: Path = _DEFAULT_PROJECT_BASE,
    force: bool = False,
    java_home: Optional[Path] = None,
    tools_dir: Optional[Path] = None,
    workers: int = 1,
    on_progress: Optional[Callable[[int, int, str], None]] = None,
) -> List[Dict[str, Any]]:
    """Lift (binary, output JSON, optional entry addresses) jobs in input order.

    Existing output JSONs act as caches unless forced. Multiple uncached binaries
    are packed across up to `workers` persistent Ghidra headless JVMs using
    `-import <dir> -recursive -readOnly` (one isolated subdirectory per binary),
    eliminating per-binary JVM startup overhead while persisting each lift JSON
    atomically as soon as it finishes.
    """
    results: List[Optional[Dict[str, Any]]] = [None] * len(binaries)
    pending: List[Tuple[int, Path, Path, Optional[Sequence[str]]]] = []
    for idx, (binary_path, out_json, entry_addrs) in enumerate(binaries):
        if out_json.exists() and not force:
            results[idx] = json.loads(out_json.read_text("utf-8"))
        else:
            pending.append((idx, binary_path, out_json, entry_addrs))

    if pending:
        status = check_engine(
            ghidra_home=ghidra_home,
            java_home=java_home,
            project_dir=project_base,
            tools_dir=tools_dir,
        )
        if not status["ok"]:
            raise GhidraEngineError(
                f"Ghidra engine check failed: ghidra={status['ghidra']['message']}; "
                f"jdk={status['jdk']['message']}; project={status['project_path']['message']}"
            )
        launcher = status["ghidra"]["analyze_headless"]
        jdk_home = Path(status["jdk"]["home"]) if status["jdk"].get("home") else None
        clean_base = validate_ghidra_project_path(project_base)
        clean_base.mkdir(parents=True, exist_ok=True)

        total_pending = len(pending)
        done_lock = threading.Lock()
        done_counter = [0]

        def _mark_done(bpath: Path) -> None:
            with done_lock:
                done_counter[0] += 1
                cur = done_counter[0]
            if on_progress:
                on_progress(cur, total_pending, f"Lifted {bpath.name}")

        n_workers = max(1, workers)
        batches = _pack_lpt_batches(pending, n_workers)
        if len(batches) == 1:
            batch_res = _lift_batch_jvm(
                batches[0], launcher, clean_base, jdk_home=jdk_home, on_item_done=_mark_done
            )
            for idx, r in batch_res.items():
                results[idx] = r
        else:
            with ThreadPoolExecutor(max_workers=min(n_workers, len(batches))) as ex:
                futs = [
                    ex.submit(
                        _lift_batch_jvm, b, launcher, clean_base, jdk_home=jdk_home, on_item_done=_mark_done
                    )
                    for b in batches
                ]
                for fut in as_completed(futs):
                    for idx, r in fut.result().items():
                        results[idx] = r

    return [r for r in results if r is not None]


def _run_headless(cmd: List[str], jdk_home: Optional[Path] = None) -> subprocess.CompletedProcess[str]:
    env = dict(os.environ)
    if jdk_home is not None:
        env["JAVA_HOME"] = str(jdk_home)
        env["PATH"] = str(jdk_home / "bin") + os.pathsep + env.get("PATH", "")
    if _IS_WINDOWS and cmd[0].lower().endswith(".bat"):
        # The Ghidra batch launcher reparses paths with CALL and delayed expansion.
        if any(re.search(r'["%!\r\n]', arg) for arg in cmd):
            raise GhidraEngineError("Unsupported character in a Windows Ghidra headless path")
        shell = env.get("COMSPEC", "cmd.exe")
        quoted = " ".join(f'"{arg}"' for arg in cmd)
        return subprocess.run(
            f'"{shell}" /d /v:off /s /c "{quoted}"', executable=shell,
            capture_output=True, text=True, timeout=600, env=env,
        )
    return subprocess.run(cmd, capture_output=True, text=True, timeout=600, env=env)


def _lift_binary(
    binary_path: Path,
    out_json: Path,
    entry_addrs: Optional[Sequence[str]],
    launcher: str,
    project_base: Path,
    jdk_home: Optional[Path] = None,
) -> Dict[str, Any]:
    from .codec import tokenize_c, tokens_sha256

    with tempfile.TemporaryDirectory(prefix="gh_byo_", dir=project_base) as tmp:
        tmp_dir = Path(tmp)
        proj_dir = tmp_dir / "proj"
        script_dir = tmp_dir / "scripts"
        bin_dir = tmp_dir / "bin"
        proj_dir.mkdir()
        script_dir.mkdir()
        bin_dir.mkdir()
        # Isolate the target binary so Ghidra never resolves sibling DLLs
        # differently on case-insensitive Windows vs case-sensitive Linux.
        staged_bin = bin_dir / binary_path.name
        shutil.copy2(binary_path, staged_bin)
        (script_dir / "ExportByoFunctions.java").write_text(_EXPORT_SCRIPT_JAVA, encoding="utf-8")
        raw_out = tmp_dir / "ghidra_raw.json"
        cmd = [
            launcher, str(proj_dir), "byo_proj", "-import", str(staged_bin),
            "-scriptPath", str(script_dir), "-postScript", "ExportByoFunctions.java", str(raw_out),
        ]
        if entry_addrs:
            addrs_file = tmp_dir / "addrs.txt"
            addrs_file.write_text("\n".join(entry_addrs) + "\n", encoding="utf-8")
            cmd.append(str(addrs_file))
        cmd.append("-deleteProject")

        t0 = time.monotonic()
        proc = _run_headless(cmd, jdk_home=jdk_home)
        wall_s = round(time.monotonic() - t0, 2)
        if proc.returncode != 0 or not raw_out.exists():
            raise GhidraEngineError(
                f"Ghidra headless failed rc={proc.returncode}:\n{proc.stderr[-1500:]}"
            )
        raw = json.loads(raw_out.read_text("utf-8"))

    bin_sha = hashlib.sha256(binary_path.read_bytes()).hexdigest()
    funcs_out: List[Dict[str, Any]] = []
    for f in raw["functions"]:
        c_code = f["c"].replace("\r\n", "\n")
        try:
            toks = tokenize_c(c_code)
            sha = tokens_sha256(toks)
        except Exception:
            toks = []
            sha = tokens_sha256([])
        funcs_out.append(
            {
                "entry": f["entry"].lower(),
                "block": f["block"],
                "name": f["name"],
                "size": f["size"],
                "ok": f["ok"],
                "num_tokens": len(toks),
                "ghidra_tokens_sha256": sha,
                "c": c_code,
            }
        )

    result = {
        "lifter": f"ghidra-{PINNED_GHIDRA_VERSION}-PUBLIC",
        "binary_sha256": bin_sha,
        "language": raw["language"],
        "cspec": raw["cspec"],
        "wall_s": wall_s,
        "blocks": raw["blocks"],
        "total_functions": raw["total_functions"],
        "decompiled_ok": raw["decompiled_ok"],
        "functions": funcs_out,
    }
    out_json.parent.mkdir(parents=True, exist_ok=True)
    out_json.write_text(json.dumps(result, indent=2), encoding="utf-8")
    return result
