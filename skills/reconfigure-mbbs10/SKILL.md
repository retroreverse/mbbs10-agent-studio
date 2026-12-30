---
name: reconfigure-mbbs10
description: Reconfigure a MajorBBS v10 R34 installation headlessly (prompts, banners, menus, CNF options, ports, modules, classes, colors) without hanging on interactive stock GUIs/TUIs or harming live .DAT files.
---

# Reconfigure MajorBBS v10 Headlessly

Use this skill whenever the sysop asks to reconfigure their MajorBBS v10 board without opening `WGSCNF.EXE` or other interactive Windows tools.

## 1. Golden Safety Rules
- **Stop the BBS first:** Never edit live `.DAT` / `.MCV` files while `WGSERVER.EXE` is running (Btrieve holds exclusive locks).
- **Always back up first:**
  ```cmd
  mkdir C:\BBSV10\backups\cfg_backup
  copy C:\BBSV10\*.MSG C:\BBSV10\backups\cfg_backup\
  copy C:\BBSV10\*.MCV C:\BBSV10\backups\cfg_backup\
  copy C:\BBSV10\*.MDF C:\BBSV10\backups\cfg_backup\
  copy C:\BBSV10\*.DAT C:\BBSV10\backups\cfg_backup\
  ```

## 2. WARNING — Stock Utilities That Hang Headless Agents
We empirically tested MajorBBS v10's stock `.EXE` utilities with `stdin=NUL` and `/?`:
- **DO NOT run these unattended without a timeout/PTY:** `wgsmsx.exe`, `wgslang.exe`, `wgsdmod.exe`, `wgsmtree.exe`, `wgssetcl.exe`, `wgsswtcl.exe`, `wgsridx.exe`, `wgsrbk.exe`, `wgscolor.exe`, `wgsrpt.exe`, `galfilin.exe`, `galfilkw.exe`, `wgszstat.exe`, `wgsrvcln.exe`, `wgscnf.exe`. They open interactive console prompts, wait for a keypress, or launch Win32 GUIs and **will hang an AI agent shell**.
- **Truly non-interactive stock binaries:** `wgspstat.exe` and `setuphlp.exe` (exit cleanly with `stdin=NUL`).

## 3. Reliable Headless Reconfiguration Paths (Zero Hanging)

### Path A — Edit Plaintext `.MSG` & `.MDF` Files Directly
Every module's prompts, banners, and CNF Level 1–6 defaults live in plaintext `<MOD>.MSG`:
```text
LEVEL3 {}

PORTNUM {Telnet primary port number: 23} N 1 65535
SECPORT {Secondary Telnet port (0=disabled): 0} N 0 65535
ADTCLR  {Audit trail color option: 15} N 0 15
WELCOME {~
Welcome to My Custom MajorBBS v10 Board!
~} T
```
- **Never reorder or delete existing entries** in `.MSG` files (C modules index them by 0-based ordinal). Only edit values/text inside `{...}`.
- **Applying `.MSG` changes:** Use `setuphlp.exe` (non-interactive!) or remove the stale `.MCV` in a staging test copy so MajorBBS rebuilds it cleanly from `.MSG`, or rebuild `.MCV` with a small compiled C helper.
- **Enable / Disable Modules (`.MDF`):** Edit `<MOD>.MDF` directly or move a module's `.MDF` to `C:\BBSV10\backups\disabled_mdf\` to disable it cleanly (check `Requires:` first).

### Path B — Build a Tiny Native C Helper in This Workspace (Full Headless Control!)
Because you have MSVC x86 and can pull the official free MBBS v10 SDK headers (`git clone https://github.com/themajorbbs/MBBS-v10-module-SDK` for `MAJORBBS.H`, `DFAAPI.H`, `CFGAPI.H`, `GCOMM.H`), you can write and compile a 40-line **non-interactive Win32 C CLI** in 1 second to perform arbitrary headless changes without any GUI:
- **Edit `.MCV` options directly** using the `.MCV` binary format or `CFGAPI.H`.
- **Edit `WGSMENU2.DAT`, `BBSUSR.DAT`, `BBSCLS.DAT` directly** via `WBTRV32.DLL` + `DFAAPI.H` (always test against a cloned staging copy of `C:\BBSV10` first!).
- **Modify compiled module behavior directly** in `modules\<mod>\` and rebuild with `build.cmd` (see `skills/mod-mbbs10-module/SKILL.md`).
