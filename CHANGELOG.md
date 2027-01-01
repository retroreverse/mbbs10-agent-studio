# Changelog

All notable changes to **MajorBBS v10 Agent Studio** (`mbbs10-agent-studio`) are documented here.
This project follows Semantic Versioning (`MAJOR.MINOR.PATCH`); each release gets a new Git tag and GitHub Release asset rather than overwriting prior versions.

## [1.3.2] - 2027-01-01

### Improved
- **`WGSERVER.EXE` Parity Pushed to `1,630 / 1,678` (`97.14%` / `97.97%` Effective, `176 / 194` = `90.72%` Exact Objects):**
  - Cracked **`+9` additional verified matches** (`+10` effective including `_ftfkm_handle_packet` at `2,925 / 2,925` bytes equal modulo relocations) with `0` regressions and `1,354 / 1,354` exact exports:
    - **New 100%-exact objects (`+4`, now `176 / 194` = `90.72%`):** `cnc.c` (`19/19`), `wgsgui.c` (`17/17`), `mbbs_init.c` (`8/8`), and `ftfxy.c` (`29/29`), plus `ftfkm.c` (`34/34` effective) and `actchk.c` (`100%` of all real functions).
    - **Newly matched functions:** `_actchk_unpack_code` (`actchk.c`), `_mtgchn` (`cnc.c`), `_wgsgui_main_wndproc@16` & `_wgsgui_ui_thread_proc@4` (`wgsgui.c`), `_mbbs_init_channel_handlers` (`mbbs_init.c`), `_ftfxy_send_char` (`ftfxy.c`), `_ftfkm_recv_eof_pkt` (`ftfkm.c`), and `_sysagt_set_usr_scnwidth` & `_sysagt_set_usr_scnlength` (`sysagt_ui.c`).
  - Only **17 real unmatched functions** remain across the entire `510 KB` `WGSERVER.EXE` (`3` in `14.44` Library, `14` in `14.50` Core — `98.99%` real function parity).
  - All `13/13` `wgserver_*` Zero-IP recipes re-encoded, cold-replay verified at exact `1,630 / 1,678`, and all `7/7` security `.zpatch` files materialized cleanly.

## [1.3.1] - 2027-01-01

### Improved
- **`WGSERVER.EXE` Parity Pushed to `1,621 / 1,678` (`96.60%` / `97.38%` Effective, `172 / 194` Exact Objects):**
  - Cracked **`+19` additional stubborn functions** across `18` C units with `0` regressions and `1,354 / 1,354` exact exports:
    - **New 100%-exact objects (`+7`, now `172 / 194` = `88.66%`):** `shosys.c` (`40/40`), `ftfzmd.c` (`22/22`), `mbbs_api.c` (`25/25`), `winui.c` (`15/15`), `cvtapi.c` (`18/18`), `vbdatim.c` (`9/9`), and `aprmod.c` (`6/6` on MSVC `14.44`).
    - **All real functions matched in `majorbbs.c` (`94/95`) and `sysagt_dpk.c` (`92/97`):** cracked `_WinMain@16`, `_bbs_show_users_online`, `_bbs_global_recent_cmd`, and `_sysagt_get_usr_permlang`, plus `_gopage` (`menuing.c`), `_shwusr`/`_signup` (`signup.c`), `_fsdinc` (`fsd.c`), `_ftfxy_recv_char` (`ftfxy.c`), and `_lincst` (`mbbs_init.c`).
  - Only **26 real unmatched functions** remain across the entire `510 KB` `WGSERVER.EXE` (`4` in `14.44` Library, `22` in `14.50` Core).
  - All `13/13` `wgserver_*` Zero-IP recipes re-encoded, cold-replay verified, and all `7/7` security `.zpatch` files materialized cleanly.

## [1.3.0] - 2027-01-01

### Improved
- **Major `WGSERVER.EXE` Split-Compiler Parity Breakthrough (`66.69%` → `95.47%`, `+483` Exact Functions, `+53` 100%-Exact Objects):**
  - Identified the exact stock `WGSERVER.EXE` dual-compiler split from its Rich header and per-object codegen boundary (`RVA 0x41a00` + `actchk`): `134` Library C units compiled with **MSVC `14.44.35217`** and `64` Core C units compiled & linked with **MSVC `14.50.35741`** (VS 2026 18.0).
  - Pushed all `13` `wgserver_*` Zero-IP recipes (`78` modified C units) from **`1,119 / 1,678` (`66.69%`)** to **`1,602 / 1,678` (`95.47%`)** normalized function parity (`1,616 / 1,678` = `96.31%` effective counting 14 verified verifier-span/twin-stub quirks), with **`165 / 194` (`85.1%`)** objects at literal 100.0% exact parity, **`1,354 / 1,354` exact exports**, and **`0` regressions**:
    - **Library region (`14.44.35217`):** `527 / 563` → **`554 / 563` (`98.40%`)** (only 5 real misses remaining).
    - **Core region (`14.50.35741`):** `592 / 1,055` → **`1,048 / 1,115` (`93.99%`)**, bringing `ftfexit.c`, `keys.c`, `valpsw.c`, `scnedit.c`, `events.c`, `fsdbbs.c`, `ftfvew.c`, `credit.c`, `autsns.c`, `galds.c`, `galdlink.c`, `chan.c`, `audit.c`, `rip.c`, `swtcls.c`, `sysabt.c`, `sysagt_core.c`, `ftghdl.c`, `ftgmenu.c`, `ftfatx.c`, `account.c`, and `accmcu.c` to 100% exact.
  - Fixed dozens of subtle stock-disassembly behavioral mismatches across `WGSERVER.EXE` (`wgsxrf2.dat` 46-byte record length, `WM_CLOSE` message loop exit, `_ISGCSU` pseudokey handler, service exit-code fields, ZModem/XYModem/Kermit state mappings, FSD form-entry & `vidapi` scroll/wrap handling, and 7 short string literals in `shosys`/`mbbs_api`).
  - Re-encoded all `13/13` `wgserver_*` recipes with strict Zero-IP, negative-control canary, and 1-token Ghidra drift verification (`2,879` `.cmt` entries preserved with `0` warnings and `0` code lines), verified cold-replay reproduction of `1,602 / 1,678`, and re-anchored `patches/security/005-wgserver-fileup-and-pseudokey-bounds.zpatch` (`7/7` security `.zpatch` files `applied_clean`).

## [1.2.0] - 2026-12-31

### Added
- **Complete Playbook §5.1.2 Documentation Pass Across All 147 Modules (Zero Raw Source in Git, 48/48 MSVC Gate Verified):**
  - **+5,431 New Zero-IP `.cmt` Entries (`19,634` Total across `159/159` Recipes → `24,467` Comment Lines / `8.52%` Density):**
    - **Struct/record field EOL comments:** `83 / 1,418` (`5.9%`) → **`1,418 / 1,418` (`100.0%`)**.
    - **Top-level global variable EOL comments:** `24 / 3,817` (`0.6%`) → **`3,640 / 3,825` (`95.2%`)**.
    - **Function docblocks (including `480` preamble functions):** **`11,141 / 11,172` (`99.7%`)**.
    - **File header banners:** **`622 / 622` C/C++ files (`100.0%`)** + **`504 / 504` `meta/*.h` headers (`100.0%`)** (`+332` header banners added).
  - **Zero-IP & Syntax Audits:** All `159/159` `.cmt` files passed `audit_cmt` (`ok=True`, `code_lines=0`, `warnings=0`, pure 7-bit ASCII); `0` syntax or backslash-continuation issues across all `622` C/C++ files.
  - **Security Patches (`001`–`007`):** All `7/7` Zero-IP `.zpatch` files re-anchored and verified `applied_clean` + materialized cleanly.
  - **Full 48-DLL MSVC Rebuild Gate:** **`48 / 48` PASSED (`0` failed)** — all `47/47` byte-exact standalone MSVC DLLs (`43` MSVC `14.29`, `3` MSVC `14.44`, `1` MSVC `14.28`) at literal **`cmp -s` exit 0** (exact stock R34 SHA-256), plus `worlnk.dll` at exact `19 B` diff.

## [1.1.0] - 2026-12-31

### Added
- **Stage-2c Deterministic C/C++ Source Humanizer (`engine/byo_replay/humanize.py`) — Zero Binary Regression:**
  - **Type-Preserving Hex → Decimal:** Converts non-bitmask human integers (`0x200` → `512`, `0x118` → `280`, `0x37` → `55`) across all 622 generated C/C++ files (`11,552` → `1,985`, `-9,567` hex literals converted) while preserving hex for data tables (`107,622`), bitwise masks (`2,419`), flags, addresses, and control bytes (`0x1B`, `0x7F`, `0xFF`).
  - **ASCII Char Literals:** Converts printable `'\xNN'` escapes (`0` remaining) and numeric ASCII comparisons/assignments on char expressions (`*s == 0x22` → `*s == '"'`, `'\r'`, `'\n'`, `'\t'`, `'\0'`).
  - **Zero-IP `.MSG` Prompt/Option Symbolization:** Generates `msginc/*.H` from the user's own `.MSG` files before module replay and symbolizes unshadowed raw numeric `.MSG` IDs at replay time without storing any `.MSG` names in Git.
  - **Clean Idiomatic C/C++ Spacing:** Normalizes operator and `} else` spacing across `26,700+` sites (`if (*s == '"')`, `} else if (...)`) while preserving exact line counts and comment anchors.
  - **Dropped Remaining Disassembly Address Tags:** Removed all `91` `/* 10001D10 */` address comments from `galgsbl.cmt` (`79`) and `wgsprv.cmt` (`12`).
  - **Full 48-DLL MSVC Rebuild Gate Passed:** Independently rebuilt all **47/47** byte-exact standalone MSVC DLLs (`43` MSVC `14.29`, `3` MSVC `14.44`, `1` MSVC `14.28`) straight from Stage-2c humanized output at literal **`cmp -s` exit 0** (exact stock R34 SHA-256), plus `worlnk.dll` at exact `19 B` diff (`0` regressions).
  - **Security Patches Re-Anchored:** All **7/7** opt-in Zero-IP security `.zpatch` files (`001`–`007`) re-anchored and verified `applied_clean`.

## [1.0.3] - 2026-12-30

### Changed
- **3× Faster First-Run Lifting via LPT-Balanced Batch-JVM Ghidra Headless:**
  - Upgraded `run_ghidra_batch_lift` in `engine/byo_replay/ghidra.py` to pack uncached binaries across up to `--jobs` persistent Ghidra headless JVMs (default 4) using `-import <dir> -recursive -readOnly` with one isolated subdirectory per binary and Longest-Processing-Time-First (LPT) size balancing — eliminating ~143 redundant JVM cold starts while preserving exact per-binary isolation and streaming each completed lift atomically to `lifts_cache/` as it finishes.
  - Hardened `check_engine()` and `find_ghidra_home()` to strictly require Ghidra `12.2 PUBLIC` (preventing accidental pickup of non-PUBLIC `12.2 DEV` builds).

## [1.0.2] - 2026-12-30

### Fixed
- **Standalone Windows EXE PyInstaller bundling & console output:** Added explicit top-level stdlib networking/SSL/archive imports in `mbbs10_studio.py` so `--onefile` PyInstaller builds bundle `urllib.request`, `ssl`, `tarfile`, and `concurrent.futures` cleanly, and switched auto-bootstrap status messages to pure ASCII for clean Windows `cmd.exe` output. Verified end-to-end on clean Windows 11 (no preinstalled Python, Java, or Ghidra).

## [1.0.1] - 2026-12-30

### Added
- **Automatic First-Run Portable Ghidra 12.2 PUBLIC + Eclipse Temurin JDK 25 Bootstrapping:**
  - Users no longer need to manually install Java/JDK or Ghidra. When neither is already installed locally, `mbbs10-agent-studio` automatically downloads, SHA-256 verifies, and atomically extracts portable **Eclipse Temurin JDK 25** and official **NSA Ghidra 12.2 PUBLIC** into a per-user portable cache (`%LOCALAPPDATA%\mbbs10-studio\tools\` on Windows, `~/.cache/mbbs10-studio/tools/` on Linux/macOS) with zero admin rights or system `PATH`/`JAVA_HOME` changes.
  - Added persistent SHA-256-verified `lifts_cache` reuse across runs (so re-running Studio finishes in ~6 seconds instead of re-lifting all 147 binaries) and parallel headless lifting (`--jobs`, auto up to 4 workers).
  - Added `--java-home`, `--no-auto-download`, and `--jobs` CLI flags, plus live download/lift progress in both CLI and GUI.
  - Improved JDK detection to resolve the real `java.home` via `-XshowSettings:properties -version` (handling version-manager shims cleanly) and require `javac` so Ghidra headless never fails on JRE-only installations.

## [1.0.0] - 2026-12-30

### Added
- **Complete 147-Module MajorBBS v10 (R34) Workspace Generator (159 Zero-IP BYO Recipes):**
  - Covers every first-party MajorBBS v10 R34 binary: `WGSERVER.EXE` (`198` C files across all `14` subsystems, `1,354/1,354` exact exports + extracted `wgserver.res`), all `82` module DLLs (`52` MSVC + `30` Borland C++ 5.0), and all `64` console/GUI administration, conversion, and maintenance utilities.
  - **100% Zero MajorBBS v10 IP:** All recipes use `byo-replay` token-matrix deltas + Stage-2 symbol/comment overlays, verified by automated Zero-IP, negative-control canary, and 1-token Ghidra drift checks.
  - **67 Literal Whole-PE Byte-Exact DLLs (`cmp -s 0` / Exact Stock R34 SHA-256, Zero Post-Link PE Patching):** `43/43` MSVC `14.29.30133` DLLs, `3/4` MSVC `14.44.35217` DLLs (`galfil.dll`, `galdma.dll`, `galrlgn.dll`, plus `worlnk.dll` at `19 B` whole-PE diff), `1/1` MSVC `14.28.29915` DLL (`wgsmsgs.dll`), and `20/30` Borland C++ 5.00/5.01 DLLs (full per-module table in `byte_exact.md`).
  - **Full Human-Readable Source & Comments Across All 622 C/C++ Files:** Clean human identifiers (`0` decompiler placeholders), `14,294` Zero-IP `.cmt` documentation entries (`19,025` comment lines / `6.63%` comment density) covering every C/C++ file banner, all `11,903` functions, and all `56/56` `__declspec(selectany)` string-pool tables.
  - **Unified Click-and-Run Windows GUI & Headless CLI (`mbbs10-agent-studio.exe`):** Pre-generates all `.MSG` → `.H` headers, extracts PE `.res` resources and VGA screen tables locally from the user's own install, preserves existing local edits via `.studio_updates/`, and generates pure-CMD build scripts (`build_all.cmd`, `build_module.cmd`, `build_bc5_utils.cmd`, zero Python required to build).
  - **Zero-IP Patch Engine (`.zpatch`) with 3-Way Merge + 7 Opt-In Security Patches (`patches/security/001`–`007`):** Stock R34 parity by default; opt-in hardening patches for `GALGSBL.DLL` (`001`), `WGSFSE.DLL` (`002`), `WGSMAINM.DLL` (`003`), `GALQWK.DLL` (`004`), `WGSERVER.EXE` (`005`), `GALRSY.DLL` (`006`), and `GALREG.DLL` (`007`) with automatic 3-way merge and local unified `.patch` export.
  - **AI-First Agent Playbook:** Ships with `AGENTS.md`, `CLAUDE.md`, `MODULE_MAP.md`, `byte_exact.md`, and step-by-step `skills/` for workspace setup, MSVC installation, headless reconfiguration, module modding, and patch management.
