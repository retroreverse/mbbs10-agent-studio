# MajorBBS v10 Architecture & Module Map (`MODULE_MAP.md`)

Use this map to jump straight to the right source file, `.MSG` text catalog, or `.MDF` module definition whenever you want to understand, modify, or debug a MajorBBS v10 (R34) feature.

> **Important:** All generated source in `modules/` is **100% stock R34** by default (zero unasked bug fixes baked into the recipes). Opt-in MIT security fixes live in [`patches/security/`](patches/security/README.md).

---

## Quick "Where Do I Go To Change X?" Lookup

| What you want to change or inspect | Where to look | Notes |
|---|---|---|
| **Channel Layer / GSBL / Registration Hook** | `modules/galgsbl/galgsbl.c` (`GALGSBL.DLL`) | Low-level channel I/O, echo, paging, license decode, and legacy `.&\|:{#s10*z@k$>q` hook (see security patch `001`) |
| **Core Host: Accounts, Channels, Keys, Service, GUI, Video, Transfer** | `modules/wgserver/src/` (`198` C files across all 14 subsystems) | Complete `WGSERVER.EXE` host sources (requires official free MBBS v10 SDK headers via `MBBS_SDK_INC`; see security patch `005`) |
| **Main Menus & Menu Editor** | `modules/wgserver/src/menuing.c`, `modules/wgsmainm/wgsmainm.c`, `modules/wgsmed/wgsmed.c` | Menu execution & Menuing Engine (see security patch `003`) |
| **Prompts, Banners, Text, Sysop Options** | `C:\BBSV10\*.MSG` + generated `msginc\*.H` | Edit `.MSG` directly; zero Python needed to compile |
| **Full-Screen Editor (FSE)** | `modules/wgsfse/wgsfse.c` | ANSI full-screen editor (see security patch `002`) |
| **Email, Forums, Message Engine, Text Vars** | `modules/galmsg/`, `modules/galme/`, `modules/galtext/`, `modules/galmhs/`, `modules/galfmeml/`, `modules/galfrmfl/`, `modules/galtxv/` | Email/forums UI, message engine, web gateways, text variables |
| **File Libraries (`GALFIL.DLL`)** | `modules/galfil/` (`galfil_*.c`, `galfilm.c`) | File libraries, search, upload/download, ZIP/tagging |
| **Teleconference & IRC** | `modules/galtlc/`, `modules/galirc/` | Multi-user teleconference & IRC gateway |
| **QWK Offline Mail** | `modules/galqwk/galqwk.c` | QWK packet builder & ZIP reader (see security patch `004`) |
| **TCP/IP Core, SMTP, POP3, Telnet, Rlogin, DMA** | `modules/galtcpip/`, `modules/galsmtp/`, `modules/galpop3/`, `modules/galtnt/`, `modules/galtntd/`, `modules/galrlgn/`, `modules/galrlgnd/`, `modules/galdma/`, `modules/galtcpat/` | Full Internet Connectivity Option (ICO) stack |
| **FTP Client & Server + Virtual Dirs** | `modules/galftp/galftp.c`, `modules/galftpd/galftpd.c`, `modules/galvdir/galvdir.c`, `modules/galchdir/galchdir.c` | FTP client/daemon, virtual directories, per-channel cwd |
| **Web Server & MIME** | `modules/galwebd/galwebd.c`, `modules/galmimeu/galmimeu.c` | Built-in HTTP server & MIME encoder |
| **NNTP / DNS / Alias / Finger / Ident** | `modules/galnntp/`, `modules/galdns/`, `modules/galalias/`, `modules/galfing/`, `modules/galfingd/`, `modules/galident/` | Internet protocol servers & clients |
| **Registry, Remote Sysop, WorldLink** | `modules/galreg/`, `modules/galrsy/`, `modules/worlnk/` | User registry (`patch 007`), remote sysop (`patch 006`), MajorLink/WorldLink |
| **Standalone Utilities & Config Tools** | `modules/wgscnf/`, `modules/wgsswzd/`, `modules/wgsint/`, `modules/wgsdmod/`, `modules/wgsdraw/`, `modules/wgsrpt/`, `modules/wgsridx/`, `modules/wgsappgo/`, `modules/wgsmsgc/`, `modules/setuphlp/`, `modules/wgscolor/`, `modules/wgssvc/` | All 64 MajorBBS v10 R34 utility EXEs + `wgsmsgc.dll` (GUI `.res` resources & VGA screen tables extracted from stock EXEs automatically) |
| **Message Catalogs & User Extensions** | `modules/wgsmsgs/wgsmsgs.c`, `modules/wgsuext/wgsuext.c`, `modules/galsmb/`, `modules/galuie/` | `.MCV` runtime, user extensions, SMB/UIE helpers |
| **GUI Utilities (`WGSPRV`, `WGSUTIL`)** | `modules/wgsprv/wgsprv.c`, `modules/wgsutil/wgsutil.cpp` | Win32 print/preview & control-panel utility DLLs |

---

## Complete Module Inventory (147 Generated Modules / 159 Recipes)

### 1. Core Host, Channel Layer & MSVC Utilities (13)
- **`modules/wgserver/`** (`WGSERVER.EXE`, all 14 subsystems / 13 recipes, `198` C files) — Complete MajorBBS v10 kernel sources, internal headers (`wgs_int.h`, `part01_int.h`, `part02_int.h`, `part06_int.h`, `sysagt_int.h`, `xref/*.h`), `wgserver.ord`, and full link step (`1,354/1,354` exact R34 exports + stock `wgserver.res`).
- **`modules/galgsbl/`** (`GALGSBL.DLL`) — Galacticomm Software Breakthrough Library (channel I/O, virtual adapters, paging, echo, stock license decode & `keychk` hook).
- **`modules/wgsappgo/`** (`WGSAPPGO.EXE`) — Application launcher and startup supervisor.
- **`modules/wgsmsgc/`** (`WGSMSGC.DLL`) — `.MSG` / `.MCV` message compiler runtime DLL.
- **`modules/setuphlp/`** (`SETUPHLP.EXE`) — Non-interactive setup & configuration helper utility.
- **`modules/wgscolor/`** (`WGSCOLOR.EXE`) — ANSI SGR color editor utility.
- **`modules/wgsmainm/`** (`WGSMAINM.DLL`) — Main menu & page parser (`eatpage`, `eatobj`).
- **`modules/wgsmed/`** (`WGSMED.DLL`) — Menu editor module.
- **`modules/wgsfse/`** (`WGSFSE.DLL`) — Full-Screen ANSI Editor (`xmtcnt`).
- **`modules/wgsmsgs/`** (`WGSMSGS.DLL`) — Shared `.MCV` message-file runtime.
- **`modules/wgsuext/`** (`WGSUEXT.DLL`) — Extended user-account metadata API.
- **`modules/wgsprv/`** (`WGSPRV.DLL`) — Win32 print/preview helper DLL.
- **`modules/wgsutil/`** (`WGSUTIL.DLL`) — Win32 GUI utility DLL (C++).

### 2. Core BBS, Messaging, Files & Community Modules (21)
- **`modules/galmsg/`** (`GALMSG.DLL`) — Email & Forums interactive module.
- **`modules/galfil/`** (`GALFIL.DLL`) — File Libraries module (`20` C files including `galfilm.c`).
- **`modules/galtlc/`** (`GALTLC.DLL`) — Multi-user Teleconference module.
- **`modules/galreg/`** (`GALREG.DLL`) — User Registry module.
- **`modules/galrsy/`** (`GALRSY.DLL`) — Remote Sysop module.
- **`modules/worlnk/`** (`WORLNK.DLL`) — WorldLink / MajorLink networking module (requires `MBBS_SDK_INC`).
- **`modules/galme/`** (`GALME.DLL`) — Message Engine (email & forums core).
- **`modules/galmhs/`** (`GALMHS.DLL`) — MHS mail gateway.
- **`modules/galtext/`** (`GALTEXT.DLL`) — Text/message body storage helper.
- **`modules/galsmb/`** (`GALSMB.DLL`) — Shared memory block / lookup database helper.
- **`modules/galtxv/`** (`GALTXV.DLL`) — Text variable library.
- **`modules/galuie/`** (`GALUIE.DLL`) — User-interface / input extension helper.
- **`modules/galqwk/`** (`GALQWK.DLL`) — QWK offline mail reader/packer.
- **`modules/galnote/`** (`GALNOTE.DLL`) — Notepad / personal notes module.
- **`modules/galpnq/`** (`GALPNQ.DLL`) — Polls & Questionnaires.
- **`modules/galinv/`** (`GALINV.DLL`) — Inventory / sysop utility module.
- **`modules/galmjd/`** (`GALMJD.DLL`) — MajorDIR / directory helper.
- **`modules/galscr/`** (`GALSCR.DLL`) — Screen / ANSI display helper.
- **`modules/galvdir/`** (`GALVDIR.DLL`) — Virtual directory layer.
- **`modules/galchdir/`** (`GALCHDIR.DLL`) — Per-channel working directory manager.
- **`modules/galxit/`** (`GALXIT.DLL`) — Clean exit / logoff handler.

### 3. Internet & Networking Modules (22)
- **`modules/galtcpip/`** (`GALTCPIP.DLL`) — Core TCP/IP transport & Winsock layer.
- **`modules/galsmtp/`** (`GALSMTP.DLL`) — SMTP outbound/inbound mail transfer agent.
- **`modules/galpop3/`** (`GALPOP3.DLL`) — POP3 mail server.
- **`modules/galirc/`** (`GALIRC.DLL`) — IRC client/server gateway.
- **`modules/galdns/`** (`GALDNS.DLL`) — Asynchronous DNS resolver.
- **`modules/galalias/`** (`GALALIAS.DLL`) — Email/internet username aliasing.
- **`modules/galdma/`** (`GALDMA.DLL`) — Direct Module Access (trusted rlogin-style module entry).
- **`modules/galtcpat/`** (`GALTCPAT.DLL`) — TCP/IP Hayes AT modem emulation driver.
- **`modules/galtnt/`** (`GALTNT.DLL`) & **`modules/galtntd/`** (`GALTNTD.DLL`) — Outbound Telnet client & inbound Telnet daemon.
- **`modules/galrlgn/`** (`GALRLGN.DLL`) & **`modules/galrlgnd/`** (`GALRLGND.DLL`) — Outbound Rlogin client & inbound Rlogin daemon.
- **`modules/galftp/`** (`GALFTP.DLL`) & **`modules/galftpd/`** (`GALFTPD.DLL`) — Outbound FTP client & inbound FTP server.
- **`modules/galwebd/`** (`GALWEBD.DLL`) — Built-in HTTP Web Server.
- **`modules/galmimeu/`** (`GALMIMEU.DLL`) — MIME encoding/decoding utilities.
- **`modules/galfmeml/`** (`GALFMEML.DLL`) & **`modules/galfrmfl/`** (`GALFRMFL.DLL`) — Web-to-Email & Web-to-Forum gateways.
- **`modules/galnntp/`** (`GALNNTP.DLL`) — NNTP Usenet news client/server.
- **`modules/galfing/`** (`GALFING.DLL`) & **`modules/galfingd/`** (`GALFINGD.DLL`) — Finger client & Finger daemon.
- **`modules/galident/`** (`GALIDENT.DLL`) — RFC 1413 Ident client.

### 4. Borland C++ 5.0 Active HTML, Teleconference & Utility DLLs (30)
All 30 Borland C++ 5.0 DLLs are generated and include portable `build.cmd` scripts (auto-detecting `BC5=C:\BC5` via `build_bc5_env.cmd`, cleanly skipped if Borland C++ 5.0 is not installed):
- **Active HTML Framework & Modules (19):** `galacth`, `galemlah`, `galfilah`, `galflmah`, `galfmah`, `galforah`, `galmsgah`, `galpmah`, `galpnqah`, `galregah`, `galrsyah`, `galscwah`, `galsesah`, `galsupah`, `galuieah`, `galwebhd`, `galwebv`, `galxrfah`, `wgsacth`.
- **Teleconference, Fax, Video, SPX & Core Utilities (11):** `galtele` (`37` C++ files), `galtlcw`, `galfap`, `galfax`, `galspx`, `ttivid`, `wgsignup`, `wgsisvcd`, `wgsiutl` (`14` C++ files), `wgswcvod`, `wgswelog`.

### 5. Standalone Utility Executables (61 Additional EXEs — 64 Utility EXEs Total)
All 61 remaining MajorBBS v10 R34 utility EXEs are generated with portable `build.cmd` scripts (plus automatic stock `.res` and VGA screen-table header extraction at generation time — zero binary assets stored in Git):
- **GUI Configuration, Setup, Packaging & Launcher EXEs (13):** `wgscnf`, `wgsswzd`, `wgsint`, `wgscmaps`, `wgsmkwgm`, `wgsmsx`, `wgsumenu`, `wgsdraw`, `wgsruncd`, `wgsrunmt`, `wgsrunwz`, `wgssvc` (BC5), `wgswelog_exe` (BC5).
- **Database, Conversion, Cleanup & Index Utilities (24):** `galemcvt`, `galflcvt`, `galfmcvt`, `galnncvt`, `galqscvt`, `wgsadcvt`, `wgsdfcvt`, `wgsflgcv`, `wgsgdcvt`, `wgsmncvt`, `wgsnogcv`, `wgsvbcvt`, `wgsrbk`, `wgsrbt`, `wgsrbx`, `wgsridx`, `wgsrvcln`, `wgsinccf`, `wgsinchf`, `wgsisvc`, `wgsdmod`, `wgsmup`, `wgssetcl`, `wgsswtcl`.
- **File Library, RIP, Font, Report, Menu, Language & Control Utilities (24):** `galfilin`, `galfilkw`, `galfnt`, `galfoman`, `galfxi`, `galfxp`, `galiarip`, `galpfnc`, `galpnqr`, `galrfc`, `galttf`, `wgsaref`, `wgsfndo`, `wgsilang`, `wgslang`, `wgsmref`, `wgsmtree`, `wgspstat`, `wgsrdrln`, `wgsrpt`, `wgsstart` (BC5), `wgsysdn`, `wgsysup`, `wgszstat`.

*Note:* Stock MajorBBS v10 R34 compiled **48** of these console/GUI utilities + **`wgsstart`**, **`wgssvc`**, and **`wgswelog_exe`** with **Borland C++ 5.0 (`cw3220mt.dll`)** and the remaining **10** GUI/MFC admin utilities (`wgscmaps`, `wgscnf`, `wgsfndo`, `wgsint`, `wgsmkwgm`, `wgsmsx`, `wgsswzd`, `wgsumenu`, `wgsysdn`, `wgsysup`) with **Visual C++ 4.2**. When Borland C++ 5.0 (`BC5=C:\BC5`) is installed, all **81** Borland targets (`30` DLLs + `3` services + `48` utilities) build natively with `bcc32`/`tlink32` (`build_bc5_utils.cmd` builds all 49 utilities); when Borland is absent, `build_all.cmd` asks whether to build the 49 Borland utilities with MSVC instead (`FALLBACK_MSVC=1`). Utilities that include public MajorBBS SDK headers require `MBBS_SDK_INC` (set to the `inc` folder of `https://github.com/themajorbbs/MBBS-v10-module-SDK`) and skip cleanly if unset.

---

## How Build & Header Resolution Works

1. **`msginc\*.H`** — Pre-generated automatically from your `C:\BBSV10\*.MSG` files during studio setup (0-indexed `#define MSG_ID N`). Every module `build.cmd` passes `/I..\..\msginc` so zero Python is needed to compile.
2. **`modules\<name>\*.h`** — Clean-room ABI/ordinal import headers bundled alongside each module's `.def` and `.ord` files.
3. **`MBBS_SDK_INC` (for `wgserver`, `worlnk`, and 56 SDK-linked utility EXEs)** — Clone the official free MBBS v10 SDK headers from `https://github.com/themajorbbs/MBBS-v10-module-SDK` locally and point `MBBS_SDK_INC` at its `inc` folder (or copy into `modules\wgserver\sdkinc\`).
4. **`build_env.cmd` / `build_module.cmd` / `build_all.cmd`** — Pure Windows `.cmd` scripts at the workspace root. Run `build_module.cmd <name>` to rebuild a single module in ~1–2 seconds; outputs are copied to `build\bin\`.
