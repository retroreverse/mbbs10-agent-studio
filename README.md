# MajorBBS v10 Agent Studio (`mbbs10-agent-studio`)

Turn your **MajorBBS v10 (R34)** installation into an **infinitely moddable, AI-ready development workspace** in minutes.

Just hand this repository to **Claude Code**, **Codex**, or your favorite coding agent and say:

> *"Set up my MajorBBS v10 workspace using this repo and help me build a new feature."*

Or download the click-and-run **Windows Studio** (`mbbs10-agent-studio.exe`) from **Releases**, point it at your `C:\BBSV10` folder (or `TheMajorBBSv10_R34.zip`), and let it prepare a complete, build-ready workspace without touching your live BBS `.DAT` files.

---

## Notice

- **100% Zero MajorBBS v10 IP:** This repository and its release binaries contain **zero** MajorBBS v10 IP — no copyrighted source code, no binaries, no strings, no message files, and no `.DAT` assets. Everything is verified by automated Zero-IP and negative-canary checks; you supply your own legally obtained MajorBBS v10 (R34) install locally. If you find something that should not be here, tell me so I can fix it!


## What It Gives You


- **Full-Board Modding (`147` Modules — Every First-Party MajorBBS v10 R34 Binary):** Build and customize **every single piece** of your BBS — the core `WGSERVER.EXE` server, all `82` module DLLs (teleconference, forums, email, file libraries, polls, QWK, WorldLink, telnet/FTP/IRC/SMTP/NNTP/POP3/Web servers, Active HTML, and more), and all `64` administration, conversion, and maintenance utilities. Win32 resources (icons, bitmaps, dialogs, string tables), VGA screen tables, and import definitions are extracted automatically from your own installation at workspace setup time. For the complete module-by-module binary parity and byte-exact verification breakdown, see [`byte_exact.md`](byte_exact.md).
- **One-Command / One-Click Workspace Setup:** Prepares a complete, self-contained C/C++ build workspace alongside your MajorBBS v10 R34 install (or as a standalone `TheMajorBBSv10_R34_Source.zip`) with **zero Python required** to build the BBS.
- **Safe By Default:** Never modifies or overwrites your live `.DAT`, `.MCV`, `.MSG`, `.MDF`, or user database files. Always backs up stock binaries before staging any custom build.
- **AI-First Workflow:** Ships with `AGENTS.md`, `CLAUDE.md`, and step-by-step `skills/` so your coding agent understands the MajorBBS v10 architecture, compiler toolsets, headless reconfiguration, `.MSG` headers, and safe testing workflow on turn 1.
- **Community Patches (`patches/`):** Did you know that entering .&|:{#s10*z@k$>q into any prompt, even login on the stock GSBL will reveal your RegNo even if you don't want it to? This repo includes opt-in security patches (starting with `patches/security/` for `GALGSBL.DLL`) — and if you or your AI build something cool, **open a PR to `patches/`** so other sysops can drop it straight into their boards!

---

## Quick Start

### Option A — Let Your AI Agent Handle Everything (Recommended)
1. Tell **Claude Code** or **Codex** to review and clone https://github.com/retroreverse/mbbs10-agent-studio and then tell your agent where your MajorBBS v10 install lives (e.g. `C:\BBSV10`) — or let it download the official R34 package from `https://www.themajorbbs.com/files/`.
2. Your agent will follow `AGENTS.md` and `skills/setup-mbbs10-workspace/SKILL.md` to run `mbbs10-agent-studio.exe`, install the required Microsoft Visual C++ Build Tools, optionally index the workspace with SpannerCG (recommended!), and verify your first clean build.

### Option B — Windows Click-and-Run GUI
1. Download `mbbs10-agent-studio.exe` from the **Releases** page.
2. Double-click `mbbs10-agent-studio.exe`, select your installed `C:\BBSV10` folder (or `TheMajorBBSv10_R34.zip`), and choose an output directory (e.g. `C:\BBSV10\src`) or `.zip`.
3. Once generated, follow `BUILD.md` inside the output folder (or point your AI agent at it).

### Option C — Headless CLI (for Agents & Automation)
```cmd
mbbs10-agent-studio.exe --input C:\BBSV10 --output C:\BBSV10\src --setup-env
```
Or output a portable archive:
```cmd
mbbs10-agent-studio.exe --input C:\BBSV10 --output C:\Users\You\Desktop\TheMajorBBSv10_R34_Source.zip
```

### Requirements & Notes
- **Zero manual Python, Java, or Ghidra setup:** `mbbs10-agent-studio.exe` bundles Python and, on first run (if Ghidra 12.2 PUBLIC or JDK 25+ isn't already installed), **automatically downloads and caches portable Eclipse Temurin JDK 25 + official Ghidra 12.2 PUBLIC** into `%LOCALAPPDATA%\mbbs10-studio\tools\` with SHA-256 verification and zero system/PATH/registry changes. First-run lifting batches all 147 binaries across 4 persistent Ghidra JVMs (~5–7 minutes once) and caches verified lift metadata locally in `%LOCALAPPDATA%\mbbs10-studio\tools\lifts_cache\` so subsequent runs finish in ~7 seconds. *(Offline/air-gapped users can pass `--no-auto-download` along with `--ghidra-home` / `--java-home` or `--lifts-cache`.)*
- **What `--setup-env` does:** For directory inputs (`--input C:\BBSV10`), `--setup-env` creates a one-time backup of stock `.exe`/`.dll` binaries in `C:\BBSV10\backups\stock_r34\` (never touching `.DAT`/`.MCV`/`.MSG` files). It does **not** install MSVC itself — install Visual Studio 2022/2026 Build Tools (x86 C++ workload) manually or let your AI agent run `skills/install-msvc-tools/SKILL.md`.
- **Building (`build_all.cmd` / `build_module.cmd` / `build_bc5_utils.cmd`):** Zero Python is required to build. `build_env.cmd` auto-detects Visual Studio via `vswhere.exe`, verifies `cl.exe`/`link.exe`/`lib.exe`, and builds all standalone MSVC modules directly into `build\bin\`. Clone the official free MBBS v10 SDK headers from `https://github.com/themajorbbs/MBBS-v10-module-SDK` and set `MBBS_SDK_INC` to also build `WGSERVER.EXE`, `worlnk.dll`, `wgsmsgc.dll`, `setuphlp.exe`, `wgscolor.exe`, and the SDK-linked utilities (`wgscnf.exe`, `wgsswzd.exe`, `wgsdraw.exe`, `wgsdmod.exe`, `wgsrpt.exe`, etc.).
- **Borland C++ 5.0 vs MSVC Fallback:** All Borland C++ 5.0 targets build natively when Borland C++ 5.0 (`BC5=C:\BC5`, optional `BC5_SDK_INC`) is detected by `build_bc5_env.cmd`. If Borland C++ 5.0 is not installed, `build_all.cmd` offers to compile the 49 Borland console/GUI utilities cleanly with MSVC instead (`FALLBACK_MSVC=1`), while Borland-only C++ STL/Active-HTML DLLs skip cleanly. See [`byte_exact.md`](byte_exact.md) for per-module compiler and parity details.
- **PDB troubleshooting:** If a sandboxed VS environment reports `LNK1101: incorrect MSPDB140.DLL version`, set `_LINK_=/DEBUG:NONE` and retry.

---

## Included Opt-In Security & Hardening Patches (`patches/`)

Your generated workspace starts **100% stock MajorBBS v10 R34** by default. Once set up, you (or your AI agent) can review and selectively apply opt-in Zero-IP `.zpatch` files from [`patches/`](patches/README.md) with automatic **3-way merge** (preserving your custom mods and stacked patches), or inspect/apply the standard `.patch` files Studio automatically materializes locally in your workspace:

- **GSBL Registration-Number Disclosure Secret (`patches/security/001-galgsbl-remove-backdoor.zpatch`):** Stock `GALGSBL.DLL` contains a legacy 16-character trigger sequence (`.&|:{#s10*z@k$>q`) checked inside `btuinp()` that reveals your board's registration number to any connected caller who enters it. Not catastrophic on its own, but if you'd rather not expose your registration number, apply this surgical patch.
- **Additional Stock R34 Memory-Safety & Security Patches (all ready to apply in [`patches/security/`](patches/security/README.md)):**
  - **`002-wgsfse-xmtcnt-bounds.zpatch` (`WGSFSE.DLL` `xmtcnt`):** Bounds-checks and chunks copies into the 4096-byte stack buffer on large screen fragments.
  - **`003-wgsmainm-negative-lengths.zpatch` (`WGSMAINM.DLL` `eatpage` / `eatobj`):** Rejects negative signed page/object field lengths before copying or advancing pointers.
  - **`004-galqwk-unsigned-zip-lengths.zpatch` (`GALQWK.DLL` `unzip_read` / `read_bits`):** Guards negative/zero lengths with unsigned comparisons during QWK ZIP decompression.
  - **`005-wgserver-fileup-and-pseudokey-bounds.zpatch` (`WGSERVER.EXE` `fileup` / `getPseudokey2`):** Bounds-checks `fileup()`'s protocol copy and uses unsigned bounds checking in `getPseudokey2()`.
  - **`006-galrsy-clsstt-null-check.zpatch` (`GALRSY.DLL` `clsstt`):** Guards against a `NULL` dereference when skipping hidden classes.
  - **`007-galreg-reject-negative-answer-size.zpatch` (`GALREG.DLL` `init__galreg`):** Rejects negative configured answer sizes.

```cmd
rem Preview a patch without modifying files
mbbs10-agent-studio.exe --apply-patch patches\security\001-galgsbl-remove-backdoor.zpatch --workspace C:\BBSV10\src --dry-run

rem Apply a single patch (automatic 3-way merge if you already modded or stacked patches)
mbbs10-agent-studio.exe --apply-patch patches\security\001-galgsbl-remove-backdoor.zpatch --workspace C:\BBSV10\src

rem Apply all opt-in security patches in one pass
for %p in (C:\BBSV10\src\patches\security\*.zpatch) do mbbs10-agent-studio.exe --apply-patch "%p" --workspace C:\BBSV10\src

rem Export a human-readable unified .patch locally, or turn your own mods into a Zero-IP .zpatch for a PR
mbbs10-agent-studio.exe --export-patch patches\security\001-galgsbl-remove-backdoor.zpatch --workspace C:\BBSV10\src --out 001.patch
mbbs10-agent-studio.exe --make-zpatch --workspace C:\BBSV10\src --out patches\community\my-mod.zpatch
```

After applying a patch, rebuild the affected module with `build_module.cmd <module>` (e.g. `build_module.cmd galgsbl`, `wgsfse`, `wgsmainm`, `galqwk`, `galrsy`, `galreg`; rebuilding `wgserver` after `005` requires `MBBS_SDK_INC`). Test in a staging copy before deploying to a live BBS.

---

## Contributing Mods & Patches

Built a new menu command, modern protocol tweak, bug fix, or security hardening patch for MajorBBS v10?
See [patches/README.md](patches/README.md) and [CONTRIBUTING.md](CONTRIBUTING.md) and submit a Pull Request!

---

## Licensing & Contributor Agreement

- **Core Project (`engine/`, `recipes/`, `skills/`, `AGENTS.md`, `mbbs10_studio.py`, documentation):** Licensed under the **GNU Affero General Public License v3.0 (AGPL-3.0)**.
- **Patches (`patches/`):** Licensed under the **MIT License**.
- **Contributor Relicensing Grant (All-or-Nothing Guarantee):**
  - By submitting a Pull Request or other contribution to `patches/`, you agree that your contribution is licensed under the **MIT License**.
  - By submitting a Pull Request or other contribution to the AGPL-3.0 portions of this repository, you agree that the project maintainer may relicense the AGPL-3.0 codebase (including your contributions) to another **OSI-approved open-source license** (for example, MIT, Apache-2.0, BSD, or GPL) if they see fit — **strictly on an all-or-nothing basis**: any relicensing must apply uniformly to the **entire** AGPL-3.0 codebase at once, and never selectively to individual files/contributions or for exclusive proprietary use.

See [CONTRIBUTING.md](CONTRIBUTING.md) for full details.

---

## Legal Disclaimer & Trademarks

- **No Affiliation:** `mbbs10-agent-studio` is an independent, unofficial community project. It is **not** affiliated with, endorsed by, sponsored by, or connected to Galacticomm, Inc., TheMajorBBS.com, or any current or former copyright or trademark holders of *The Major BBS* or *Worldgroup*.
- **Trademarks & Copyrights:** *The Major BBS*, *Worldgroup*, *Galacticomm*, and related product names are copyrights and/or trademarks of their respective owners.
- **Bring Your Own Software (Zero Copyrighted Material Distributed):** This repository and its release binaries contain **no** copyrighted MajorBBS executables, DLLs, source code, message files, or data assets. You must provide your own legally obtained copy of MajorBBS v10 (R34) locally on your machine.
- **Use At Your Own Risk:** This software is provided *"as is"*, without warranty of any kind. Always back up your live BBS installation and `.DAT` / `.MCV` databases before making changes.
