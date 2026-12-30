---
name: mod-mbbs10-module
description: Safely modify a MajorBBS v10 module, rebuild its DLL/EXE with exact MSVC flags, verify it in a staging copy (never harming live .DAT files), and optionally export a PR-ready patch.
---

# Modify & Rebuild a MajorBBS v10 Module

1. **Navigate efficiently:** Use `spannercg explore -p mbbs10 "<symbol>"` (if indexed), per-module `.h` headers, or (if you cloned the free official MBBS v10 SDK from `https://github.com/themajorbbs/MBBS-v10-module-SDK`) `MBBS_SDK_INC` (`MAJORBBS.H`, `GCOMM.H`, `TCPIP.H`) to check exported APIs and struct layouts before editing.
2. **Preserve ABI & exports:**
   - Never change exported ordinals in `<mod>.def` unless intentionally adding a new export at the end.
   - Preserve struct sizes/layouts shared across DLL boundaries (`usracc`, `module`, `gsblinf`, `lgndinf`).
3. **Rebuild the module:**
   - Run `modules\<mod>\build.cmd` (uses pure `cmd` + MSVC x86 — no Python required).
   - Confirm 0 compiler/linker errors.
4. **Test safely in a staging copy:**
   - NEVER test an unverified build directly against live `C:\BBSV10\*.DAT`.
   - Clone `C:\BBSV10` to `C:\BBSV10_Staging`, copy `modules\<mod>\out\<mod>.dll` there, and verify startup, login, and feature behavior.
5. **Deploying to a live BBS (Shutdown -> Backup -> Install -> Restart):**
   - **Shut down cleanly first:** Ask the sysop (or gracefully stop `WGSERVER.EXE` / the MajorBBS service, e.g. `net stop "MajorBBS"` if running as a service, or graceful shutdown from the console; never `taskkill /F` unless hung, and confirm `WGSERVER.EXE` has exited via `tasklist /FI "IMAGENAME eq wgserver.exe"` so Btrieve `W32MKDE.EXE` releases `.DAT` locks!).
   - **Verify backup:** Ensure stock `<mod>.dll` / `<mod>.exe` exists in `C:\BBSV10\backups\stock_r34\`.
   - **Install updated binary:** Copy `modules\<mod>\out\<mod>.dll` (or `.exe`) into `C:\BBSV10\`.
   - **Restart & verify:** Launch via `wgsappgo.exe` (or `net start "MajorBBS"`), check the audit trail / console for clean module initialization, and immediately roll back from `backups\stock_r34\` if any error occurs.
6. **Share cool mods & skill updates back:**
   - If the user wants to share a mod, generate a Zero-IP `.zpatch` directly from the modified workspace (`mbbs10-agent-studio.exe --make-zpatch --workspace C:\BBSV10\src --out patches\community\<mod-name>.zpatch --description "..."`) + short `.md` guide and offer to open a PR against `retroreverse/mbbs10-agent-studio`.
   - If you hit any gap or missing detail in this skill, offer to PR an updated `SKILL.md` back to `retroreverse/mbbs10-agent-studio`!
