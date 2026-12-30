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
import re
import shutil
import subprocess
import tempfile
import time
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Tuple

PINNED_GHIDRA_VERSION = "12.2"
MIN_JDK_MAJOR = 25
GHIDRA_RELEASE_URL = (
    "https://github.com/NationalSecurityAgency/ghidra/releases/tag/Ghidra_12.2_build"
)
DEFAULT_GHIDRA_CACHE_DIR = Path.home() / ".cache" / "byo-replay" / "engines" / "ghidra-12.2-PUBLIC"
_IS_WINDOWS = os.name == "nt"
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


def detect_jdk_version() -> Dict[str, Any]:
    """Detect installed `java` binary and parse its major version."""
    java_bin = shutil.which("java")
    if not java_bin:
        return {
            "found": False,
            "path": None,
            "raw_version": None,
            "major": None,
            "ok": False,
            "message": f"Java not found on PATH (JDK {MIN_JDK_MAJOR}+ required for Ghidra {PINNED_GHIDRA_VERSION}).",
        }
    try:
        proc = subprocess.run(
            [java_bin, "-version"],
            capture_output=True,
            text=True,
            timeout=10,
        )
        out = (proc.stderr or "") + "\n" + (proc.stdout or "")
    except Exception as exc:
        return {
            "found": True,
            "path": java_bin,
            "raw_version": None,
            "major": None,
            "ok": False,
            "message": f"Failed to invoke {java_bin}: {exc}",
        }

    m = re.search(r'version\s+"(\d+)(?:\.(\d+))?[^"]*"', out)
    if not m:
        return {
            "found": True,
            "path": java_bin,
            "raw_version": out.strip().splitlines()[0] if out.strip() else "",
            "major": None,
            "ok": False,
            "message": f"Could not parse JDK version from: {out.strip()!r}",
        }
    major = int(m.group(1))
    raw_ver = m.group(0)
    ok = major >= MIN_JDK_MAJOR
    msg = (
        f"JDK {major} detected at {java_bin} (meets JDK {MIN_JDK_MAJOR}+ requirement)"
        if ok
        else f"JDK {major} at {java_bin} is below required JDK {MIN_JDK_MAJOR}+"
    )
    return {
        "found": True,
        "path": java_bin,
        "raw_version": raw_ver,
        "major": major,
        "ok": ok,
        "message": msg,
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


def find_ghidra_home(explicit_home: Optional[Path] = None) -> Optional[Path]:
    """Locate a Ghidra installation with a Unix or Windows headless launcher."""
    candidates: List[Path] = []
    if explicit_home is not None:
        candidates.append(explicit_home.expanduser())
    env_home = os.environ.get("GHIDRA_INSTALL_DIR") or os.environ.get("GHIDRA_HOME")
    if env_home:
        candidates.append(Path(env_home).expanduser())
    candidates.extend(_DEFAULT_SEARCH_HOMES)

    for cand in candidates:
        if _headless_launcher(cand) is not None:
            return cand
    return None


def check_engine(
    ghidra_home: Optional[Path] = None,
    project_dir: Optional[Path] = None,
) -> Dict[str, Any]:
    """Verify local Ghidra 12.2 + JDK 25+ readiness and optional project path hygiene."""
    jdk = detect_jdk_version()
    home = find_ghidra_home(ghidra_home)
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
            "cache_dir": str(DEFAULT_GHIDRA_CACHE_DIR),
            "message": (
                f"Ghidra {PINNED_GHIDRA_VERSION} not found. Download Apache-2.0 release from "
                f"{GHIDRA_RELEASE_URL} and unpack to {DEFAULT_GHIDRA_CACHE_DIR} "
                f"(or set GHIDRA_INSTALL_DIR)."
            ),
        }
    else:
        props = _read_ghidra_properties(home)
        ver = props.get("application.version", "")
        rel = props.get("application.release.name", "")
        ok = ver.startswith(PINNED_GHIDRA_VERSION)
        gh_info = {
            "found": True,
            "home": str(home),
            "analyze_headless": str(_headless_launcher(home)),
            "version": ver,
            "release_name": rel,
            "ok": ok,
            "release_url": GHIDRA_RELEASE_URL,
            "cache_dir": str(DEFAULT_GHIDRA_CACHE_DIR),
            "message": (
                f"Ghidra {ver} ({rel or 'PUBLIC'}) found at {home}"
                if ok
                else f"Ghidra at {home} has version {ver!r}; pinned version is {PINNED_GHIDRA_VERSION}"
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
            throw new IllegalArgumentException("Usage: ExportByoFunctions <out_json> [entry_addrs_file]");
        }
        Path outPath = Path.of(args[0]);
        Set<String> targetAddrs = new LinkedHashSet<>();
        if (args.length >= 2 && !args[1].isEmpty()) {
            for (String line : Files.readAllLines(Path.of(args[1]), StandardCharsets.UTF_8)) {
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


def run_ghidra_batch_lift(
    binaries: Sequence[Tuple[Path, Path, Optional[Sequence[str]]]],
    ghidra_home: Optional[Path] = None,
    project_base: Path = _DEFAULT_PROJECT_BASE,
    force: bool = False,
) -> List[Dict[str, Any]]:
    """Lift (binary, output JSON, optional entry addresses) jobs in input order.

    Existing output JSONs act as caches unless forced. Uncached jobs share one
    engine check and project base, with a fresh temporary project per binary.
    """
    launcher = None
    results: List[Dict[str, Any]] = []
    for binary_path, out_json, entry_addrs in binaries:
        if out_json.exists() and not force:
            results.append(json.loads(out_json.read_text("utf-8")))
            continue
        if launcher is None:
            status = check_engine(ghidra_home=ghidra_home, project_dir=project_base)
            if not status["ok"]:
                raise GhidraEngineError(
                    f"Ghidra engine check failed: ghidra={status['ghidra']['message']}; "
                    f"jdk={status['jdk']['message']}; project={status['project_path']['message']}"
                )
            launcher = status["ghidra"]["analyze_headless"]
            clean_base = validate_ghidra_project_path(project_base)
            clean_base.mkdir(parents=True, exist_ok=True)
        results.append(_lift_binary(binary_path, out_json, entry_addrs, launcher, clean_base))
    return results


def _run_headless(cmd: List[str]) -> subprocess.CompletedProcess[str]:
    if _IS_WINDOWS and cmd[0].lower().endswith(".bat"):
        # The Ghidra batch launcher reparses paths with CALL and delayed expansion.
        if any(re.search(r'["%!\r\n]', arg) for arg in cmd):
            raise GhidraEngineError("Unsupported character in a Windows Ghidra headless path")
        shell = os.environ.get("COMSPEC", "cmd.exe")
        quoted = " ".join(f'"{arg}"' for arg in cmd)
        return subprocess.run(
            f'"{shell}" /d /v:off /s /c "{quoted}"', executable=shell,
            capture_output=True, text=True, timeout=600,
        )
    return subprocess.run(cmd, capture_output=True, text=True, timeout=600)


def _lift_binary(
    binary_path: Path,
    out_json: Path,
    entry_addrs: Optional[Sequence[str]],
    launcher: str,
    project_base: Path,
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
        proc = _run_headless(cmd)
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
