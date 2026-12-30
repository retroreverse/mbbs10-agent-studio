---
name: setup-mbbs10-workspace
description: Set up a safe, build-ready MajorBBS v10 R34 source workspace using mbbs10-agent-studio.exe without touching live .DAT files, and install the required Microsoft Visual C++ x86 Build Tools.
---

# Setup MajorBBS v10 Workspace

1. **Locate the sysop's MajorBBS v10 R34 input:**
   - Prefer their existing installed folder (e.g. `C:\BBSV10`) or `TheMajorBBSv10_R34.zip`.
   - If neither is present and the user approves, download the official MajorBBS v10 R34 zip from `https://www.themajorbbs.com/files/`.
2. **Back up stock binaries (never touch live `.DAT` / `.MCV` / `.MSG` files):**
   - If targeting an installed `C:\BBSV10`, copy stock `*.exe` and `*.dll` into `C:\BBSV10\backups\stock_r34\` if not already backed up.
3. **Run `mbbs10-agent-studio.exe` (headless CLI — zero manual Python, JDK, or Ghidra setup):**
   ```cmd
   mbbs10-agent-studio.exe --input C:\BBSV10 --output C:\BBSV10\src --setup-env
   ```
   On first run, if Ghidra 12.2 PUBLIC or JDK 25+ isn't already installed, Studio automatically downloads and caches portable copies into `%LOCALAPPDATA%\mbbs10-studio\tools\` (with SHA-256 verification and zero system changes) and caches lifted metadata for fast repeat runs. It then generates the full C/C++ workspace, pre-generates all `.H` headers from the user's `.MSG` files, and writes per-module `build.cmd` + top-level `build_all.cmd`. *(Pass `--no-auto-download` with `--ghidra-home` / `--java-home` or `--lifts-cache` for offline environments.)*
4. **Clone the official free MBBS v10 SDK headers (recommended — unlocks `wgserver.exe`, `worlnk.dll`, & all SDK-linked utilities):**
   ```cmd
   git clone --depth 1 https://github.com/themajorbbs/MBBS-v10-module-SDK.git C:\MBBS-v10-module-SDK
   set MBBS_SDK_INC=C:\MBBS-v10-module-SDK\inc
   ```
   - Without `MBBS_SDK_INC`, `build_all.cmd` builds all standalone MSVC modules and cleanly skips SDK-dependent targets (`wgserver`, `worlnk`, `wgsmsgc`, `setuphlp`, `wgscolor`, and SDK-linked utility EXEs).
   - With `MBBS_SDK_INC` set, `build_all.cmd` builds **`wgserver.exe`** (all `198/198` C units, `1,354/1,354` exact R34 exports, `wgserver.res`), all `52` MSVC DLLs, and all MSVC/fallback utility EXEs (`setuphlp.exe`, `wgscolor.exe`, `wgscnf.exe`, `wgsswzd.exe`, `wgsdraw.exe`, `wgsdmod.exe`, `wgsrpt.exe`, etc.) on turn 1.
5. **Install Microsoft Visual C++ x86 Build Tools (if missing) & Check Borland C++ 5.0:**
   - Check `vswhere.exe` for VS 2022 Build Tools (`v143` 14.44 + `v142` 14.29).
   - Install via `winget install Microsoft.VisualStudio.2022.BuildTools` and add components `Microsoft.VisualStudio.Workload.VCTools` + `Microsoft.VisualStudio.Component.VC.14.29.16.11.x86.x64`.
   - For stock-matched `wgserver.exe` linker (`14.50+`), VS 2026 Build Tools (`winget install Microsoft.VisualStudio.BuildTools`) is optional (`wgserver.exe` also compiles & links cleanly with VS 2022 `14.44`).
   - **Borland C++ 5.0 (81 native BC5 targets — 30 DLLs + 3 service EXEs + 48 console/GUI utilities):** Do NOT attempt to auto-download Borland C++ 5.0. Check whether `build_bc5_env.cmd` detects `BC5` (`bcc32.exe`):
     - If Borland C++ 5.0 **is** present (`BC5=C:\BC5`, optional `BC5_SDK_INC`), `build_all.cmd` builds all 81 Borland targets natively (`build_bc5_utils.cmd` builds all 49 utilities in one pass).
     - If Borland C++ 5.0 is **NOT** found, **ask the user verbatim**:
       > *"No Borland found, should I build them with MSVC? (will not be byte exact on compile, but source is byte exact)"*
       Then run `build_all.cmd` with `set FALLBACK_MSVC=1` (if Yes — compiles all 49 Borland utilities cleanly with MSVC!) or `set FALLBACK_MSVC=0` (if No — skips them cleanly). Note that the 30 Borland C++ STL/Active-HTML DLLs + `wgssvc` / `wgswelog_exe` require BC5 and skip cleanly when absent.
6. **Initialize local Git tracking immediately:**
   - Run `git init && git add -A && git commit -m "Initial stock MajorBBS v10 R34 workspace"` inside the generated workspace so all local changes and patches are tracked and reversible.
7. **Verify a clean smoke build:**
   - Run `build_module.cmd galdma` (or `build_all.cmd`) from a regular `cmd.exe` and confirm 0 errors.
8. **Optional — Index with SpannerCG:**
   - If `spannercg` is available, run `spannercg index -p mbbs10 C:\BBSV10\src` for fast, low-token cross-module navigation.
9. **Offer opt-in security patches:**
   - Ask the user if they want to apply `patches/security/001-galgsbl-remove-backdoor.zpatch` or `002`–`007` using `mbbs10-agent-studio.exe --apply-patch <file.zpatch> --workspace C:\BBSV10\src` (supports automatic 3-way merge; see `skills/apply-security-patches/SKILL.md`).
