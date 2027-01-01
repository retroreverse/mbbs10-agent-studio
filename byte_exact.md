# Byte-Exact Verification Status (`147` Modules / `159` Zero-IP Recipes)

This ledger tracks the exact binary parity status of every first-party **MajorBBS v10 (R34)** executable and DLL reconstructed by `mbbs10-agent-studio`.

> **Everyday modding vs. deterministic SHA-256 verification:** Normal builds with `build_all.cmd` / `build_module.cmd` use whatever Visual Studio Build Tools you have installed and produce fully compatible drop-in binaries with zero extra setup. Literal `cmp -s` exit `0` (100% SHA-256 file identity) verification uses the exact historical MSVC toolset (`14.29.30133`, `14.44.35217`, or `14.28.29915`) and Windows SDK (`10.0.18362.0` / `10.0.22621.0`), deterministic link timestamp, and two-pass PDB GUID/age seeding — with **zero post-link PE patching** (`LINK.EXE` writes every byte directly).

## Summary

| Category | Total | Literal Byte-Exact Whole-PE | High-Parity / Functional | Notes |
|---|---:|---:|---:|---|
| **MSVC DLLs** (`14.29` / `14.44` / `14.28`) | 50 | **47** (`cmp -s` exit `0`, SHA-256 identical) | 3 | `worlnk.dll` is `19 B` diff (`99.983%`), `galgsbl.dll` is `0 B` raw `.text`, `wgsmsgc.dll` links 46 pre-compiled `19.27` `gcommlib` OBJs |
| **Legacy MSVC 6.0 / MFC DLLs** | 2 | 0 | 2 | `wgsprv.dll`, `wgsutil.dll` — recompiled cleanly on modern MSVC |
| **Borland C++ 5.00 / 5.01 DLLs** | 30 | **20** (`0 B` whole-PE after clearing 4 B timestamp) | 10 | All **30/30** have 100% exact stock import & export tables |
| **Core Host (`WGSERVER.EXE`)** | 1 | 0 | 1 | `198` C units across 14 subsystems, `1,354/1,354` exact exports, **`1,630/1,678` (`97.14%`)** split-compiler (`14.44` + `14.50`) parity (`176/194` objects at 100%; only **17 real unmatched funcs** left = `98.99%` real parity) |
| **Borland C++ 5.00 Utility & Service EXEs** | 51 | — | 51 | `14/49` console/GUI EXEs at `100.00%` MAP parity, `30/49` ≥ `90%`, `37/49` ≥ `80%`, plus `wgssvc` & `wgswelog` |
| **MSVC / MFC Utility EXEs** | 13 | 0 | 13 | `setuphlp`, `wgsappgo`, `wgscolor` (core 100% / 90.6%, static `19.27` `gcommlib`) + 10 legacy MFC admin utilities |
| **Total** | **147** | **67 whole-PE exact** | **80** | **100%** of first-party MajorBBS v10 R34 binaries covered with strict Zero-IP recipes |

---

## 1. MSVC DLLs (`50` Modules)

### 1A. Literal `cmp -s` Exit `0` — 100% SHA-256 Whole-PE File Identity (`47` DLLs, `1,617,920 B`)

Every DLL below was cold-replayed from `mbbs10-agent-studio` and verified at literal `cmp -s` exit `0` against stock MajorBBS v10 R34 (exact PE headers, Rich Header, `.text`, `.rdata`, `.data`, `.rsrc`, `.reloc`, and padding — zero post-link PE edits):

| # | Module | Toolchain | Size (B) | Stock & Rebuilt SHA-256 | Notes |
|---:|---|---|---:|---|---|
| 1 | `galalias.dll` | MSVC `14.29.30133` | 17,920 | `6bb16908e9bc8bcaf13822eb9505ca12432541c32bb678fd898fb801f14503ee` | Exact whole-PE |
| 2 | `galchdir.dll` | MSVC `14.29.30133` | 11,264 | `9bca7a04b1ece543e442c472251ab972b58318d0492720c1d970e9199b1c59f8` | Exact whole-PE |
| 3 | `galdns.dll` | MSVC `14.29.30133` | 20,992 | `4f6b201156660306dd04a0d40b1f60b944bf1b80f68dcaaf354262940d4d4f7e` | Exact whole-PE |
| 4 | `galfing.dll` | MSVC `14.29.30133` | 13,824 | `7701ada7c1da1d5044772ade167ae432ca0702feca5e95977199b467c3af1383` | Exact whole-PE |
| 5 | `galfingd.dll` | MSVC `14.29.30133` | 13,312 | `7b457f4b442f4135edb0ccb0b1070f5417b8a8b0d507b56ca9cd4ed708bd2e9f` | Exact whole-PE |
| 6 | `galfmeml.dll` | MSVC `14.29.30133` | 11,776 | `283cd9f5220dda3e229983481b26ee7730d70c3430a5f37c3a0557fca3de6ab2` | Exact whole-PE |
| 7 | `galfrmfl.dll` | MSVC `14.29.30133` | 10,752 | `f39824110fb8ba9d514309978f48571dbc932010766739fc73e0dae203cc3ca8` | Exact whole-PE |
| 8 | `galftp.dll` | MSVC `14.29.30133` | 34,304 | `a25a238096de02cbfa2900d3e6df01820d8bd10a004ac7820a2f7fd2b07099ea` | Exact whole-PE |
| 9 | `galftpd.dll` | MSVC `14.29.30133` | 32,768 | `a2b264e606a6eac00aa85b0cd524fea0e61ade4c681a3029ff80d45af8473659` | Exact whole-PE |
| 10 | `galident.dll` | MSVC `14.29.30133` | 12,800 | `41717129ee9275db55de0faa610c0e5df2d74d274cdfe08bbd7e9b54c05be53b` | Exact whole-PE |
| 11 | `galinv.dll` | MSVC `14.29.30133` | 9,216 | `e69f37afaf096ed7af2032bfc898428c5aa83c0c2be242aadcc3a374519c2ba6` | Exact whole-PE |
| 12 | `galirc.dll` | MSVC `14.29.30133` | 36,864 | `d252a77cfd8e989afede99d7cbbd50be80efdea4d9a02058d30f98834e079695` | Exact whole-PE |
| 13 | `galme.dll` | MSVC `14.29.30133` | 127,488 | `2ff390f94c4237c6af8f55bb3e4a1f57fc68a589f704440eb42b5af8be7d95af` | Exact whole-PE |
| 14 | `galmhs.dll` | MSVC `14.29.30133` | 22,528 | `4efc5ed3ba119fe77e608ed2f73f9a3748c3c0add2a33ec68399be76cd7663f3` | Exact whole-PE |
| 15 | `galmimeu.dll` | MSVC `14.29.30133` | 13,312 | `218a8113a068644afa4cd74e57af9288ce0f19a2cf604240c175765035481866` | Exact whole-PE |
| 16 | `galmjd.dll` | MSVC `14.29.30133` | 34,816 | `f4ab8fba5ac6d4f3812203750d4a25fbf97ee60d561b8cbb60f65e96d4945635` | Exact whole-PE |
| 17 | `galmsg.dll` | MSVC `14.29.30133` | 152,576 | `94e73e0e9918f6d2bc97b8be03fa01b4dfc9c68b6cfbd4006674dc859c677c01` | Exact whole-PE |
| 18 | `galnntp.dll` | MSVC `14.29.30133` | 53,248 | `fee8f613426c9a7ff39ef76c1da0c8d4e7cce42fabe4cd002b1d3d9986ffecb3` | Exact whole-PE |
| 19 | `galnote.dll` | MSVC `14.29.30133` | 11,776 | `c727ea0eb8c86c27f5278bdad798d3319157c92a24e2a7b31d78a6e29ede0607` | Exact whole-PE |
| 20 | `galpnq.dll` | MSVC `14.29.30133` | 84,992 | `3daec88a3549e84d16caa34a887022f285264bf43c9542b2fdb113506a28deff` | Fixed hidden `annopoll.ackey` -> `lgkey` bug |
| 21 | `galpop3.dll` | MSVC `14.29.30133` | 29,696 | `6cf5861cac3b0f1c651b9599c929e409754c9baf62d4c40980a853f2adea32f6` | Exact whole-PE |
| 22 | `galqwk.dll` | MSVC `14.29.30133` | 46,080 | `51bd3192214051f2592120e41b67117cd28ea014fedd5b0e6bc46708ea9fe50e` | Opt-in patch `004` (stock R34 preserved) |
| 23 | `galreg.dll` | MSVC `14.29.30133` | 20,992 | `8ace82dec932388cfcba39ebc46076eda073d93cfd74793ddbb26cc788b737dc` | Opt-in patch `007` (stock R34 preserved) |
| 24 | `galrlgnd.dll` | MSVC `14.29.30133` | 13,312 | `a4aeaa93e2f061f7aafa60d8cc4fed274d8fba2a8d6fa311668c586624d983b4` | Exact whole-PE |
| 25 | `galrsy.dll` | MSVC `14.29.30133` | 83,456 | `00a9bd11fa958eeb5cba3c80dcc703f374cba1cf9302d21ef319f737250a1310` | Opt-in patch `006` (stock R34 preserved) |
| 26 | `galscr.dll` | MSVC `14.29.30133` | 16,384 | `4d1a2b91e55fce71c9a8509acd17b385d6e0a3be2e51e6d42df9bcc8a3a1fd15` | Exact whole-PE |
| 27 | `galsmb.dll` | MSVC `14.29.30133` | 17,408 | `1c7322c91425ed49b95ca816d4bf484c2a6a64ceca9d1fdc52181b852cb059a1` | Exact whole-PE |
| 28 | `galsmtp.dll` | MSVC `14.29.30133` | 59,904 | `2df0f688153ceed2cecae31ea0102c2ebf9a175d5a6563bbfd03719b8ad564a4` | Exact whole-PE |
| 29 | `galtcpat.dll` | MSVC `14.29.30133` | 16,896 | `15d882d18aeb7a1003c12963798f86f48e004138c1adae93d72661ed2b3066ee` | Exact whole-PE |
| 30 | `galtcpip.dll` | MSVC `14.29.30133` | 30,720 | `bc5b88645fdcb9a52d09cdffde03a2a864763a6dd3d55f41599707f4df247e8d` | Exact whole-PE |
| 31 | `galtext.dll` | MSVC `14.29.30133` | 20,480 | `834702fc4081e626fd0b59e18a1e3f9f8d1e9ee77a47ecd4126ad9660fdc4324` | Exact whole-PE |
| 32 | `galtlc.dll` | MSVC `14.29.30133` | 35,328 | `90584867970467d3bd48103948d7adc4e40a570ab2cf05fdc2cd364683ed2cd4` | Exact whole-PE |
| 33 | `galtnt.dll` | MSVC `14.29.30133` | 19,968 | `31a9e8b4b3ebc8cb7240fad1c4aa1d593b0352e08a4307e724899c67abfe1a2e` | Exact whole-PE |
| 34 | `galtntd.dll` | MSVC `14.29.30133` | 19,968 | `1e98770f89494ebbeb2fb66900d40b23c181f752cc4bcf3d13053e247f7b59a6` | Exact whole-PE |
| 35 | `galtxv.dll` | MSVC `14.29.30133` | 13,312 | `62a0c5a5ee5af35e6d7df15b1ec78d637f6a967eea864c7b6e428df760d2e9eb` | Exact whole-PE |
| 36 | `galuie.dll` | MSVC `14.29.30133` | 20,480 | `7a1549a006deb5bb4ea05c889db9d44339fee996c75c5d88d40b55f92501f5e6` | Exact whole-PE |
| 37 | `galvdir.dll` | MSVC `14.29.30133` | 20,480 | `97fdf5b2598c80419371db054d146cda139854f1c80faf1694177539b7ef4f11` | Exact whole-PE |
| 38 | `galwebd.dll` | MSVC `14.29.30133` | 28,160 | `9b3646799961258c853cfc9eec22cd7519913d0d894cff506a628c5cd824b190` | Exact whole-PE |
| 39 | `galxit.dll` | MSVC `14.29.30133` | 9,216 | `501125b2391850776a6600a6c5a512ecc289cfc008c5f11e65092a1dde9c20ba` | Exact whole-PE |
| 40 | `wgsfse.dll` | MSVC `14.29.30133` | 43,008 | `1562556b66530b28bd7f1e2038db35f43ceb3628aeb235113e2fa4bce68f456c` | Opt-in patch `002` (stock R34 preserved) |
| 41 | `wgsmainm.dll` | MSVC `14.29.30133` | 33,280 | `571d64dc3040273a26e6ca3f2154942f6e3d1bb4d6dcb64be50ddac748110abf` | Opt-in patch `003` (stock R34 preserved) |
| 42 | `wgsmed.dll` | MSVC `14.29.30133` | 22,528 | `5b2d134d40ab71702eb0b522bbb3948ee4e09c7d7f0be135291fddbe1f4dffb5` | Exact whole-PE |
| 43 | `wgsuext.dll` | MSVC `14.29.30133` | 8,704 | `1946eaa79e6f82ef96701c571a301841b26abfa8ae827c8b992ab63aea3ae6a4` | Exact whole-PE |
| 44 | `galdma.dll` | MSVC `14.44.35217` | 18,944 | `30b2b62215275d5d83680d58be88f0453bea4fc142f9d54beafa1c4d9f8a7352` | Exact whole-PE |
| 45 | `galfil.dll` | MSVC `14.44.35217` | 212,992 | `788fe6e6745e3be3f4a87412f02a32bf989ab329bcd38c833884988b8e11bc3f` | Exact whole-PE |
| 46 | `galrlgn.dll` | MSVC `14.44.35217` | 18,944 | `4cfa495159045a3923c2426c13faae123a692679251eb31fb7cc87a5e2bc02f5` | Exact whole-PE |
| 47 | `wgsmsgs.dll` | MSVC `14.28.29915` | 10,752 | `14be54c4cb5206e2da7039e10375549120e7316a118548a3a8c771bb274df933` | Exact whole-PE (`/GL /LTCG /sdl`) |

### 1B. Remaining MSVC DLLs (`3` DLLs)

| Module | Toolchain | Size (B) | Current State |
|---|---|---:|---|
| `worlnk.dll` | MSVC `14.44.35217` | 109,568 | **99.983% whole-PE exact (`19 B` diff):** `HEADER: 0`, exact Rich header, `.rdata: 0`, `.data: 0`, `.rsrc: 0`, `.reloc: 0`, `362/363` exact functions (only 2 instruction-schedule spots in `_agtrd`) |
| `galgsbl.dll` | MSVC `14.44.35229` | 29,184 | **0 B raw `.text` diff (`20,480 / 20,480 B`)**; stock R34 preserved (opt-in patch `001` removes legacy RegNo disclosure trigger) |
| `wgsmsgc.dll` | MSVC `14.28.29915` + `19.27` `gcommlib` | 22,016 | **100% core parity (`7/7` core funcs, `289/289` exact exports, `0` import diffs)**; stock links 46 pre-compiled `19.27.29112` `gcommlib.lib` objects |

### 1C. Legacy MSVC 6.0 / MFC DLLs (`2` DLLs)

| Module | Original Era | Size (B) | Current State |
|---|---|---:|---|
| `wgsprv.dll` | Legacy MSVC 6.0 / MFC | 158,208 | Legacy pre-Rich MSVC DLL; clean C reconstruction compiling on modern MSVC |
| `wgsutil.dll` | Legacy MSVC 6.0 / MFC | 146,432 | Legacy pre-Rich MSVC/MFC C++ DLL; clean C++ reconstruction compiling on modern MSVC |

---

## 2. Core Host (`WGSERVER.EXE` — `1` Binary / `13` Subsystem Recipes)

- **`wgserver.exe`** (510,976 B — stock links `140` MSVC `14.44.35217` library OBJs + `48` MSVC `14.50.35725` core OBJs with `14.50` `LINK.EXE`):
  - **198 / 198 C translation units** across all 14 subsystems, building & linking cleanly with `MBBS_SDK_INC`.
  - **`1,354 / 1,354` exact R34 exports**, `0` source-level import differences.
  - **`1,630 / 1,678` (`97.14%`)** normalized function matches overall (**`1,644 / 1,678` = `97.97%`** effective counting 14 verified verifier-span/twin-stub/jump-table quirks — only **17 real unmatched functions** left out of 1,678 = **`98.99%` real parity**!), with **`176 / 194` (`90.72%`)** objects at literal **100.0%** exact normalized parity!
  - **MSVC `14.44.35217` Library Region (`135` C units, `RVA >= 0x41a00` + `actchk` + `aprmod`):** **`559 / 569` (`98.24%`)** matched (only **3 real misses** remaining: `_trrcvp`, `_edtval`, `_dfaOpen` — all 3 at exact 0B size delta; `actchk.c` is at 100% of all real functions).
  - **MSVC `14.50.35741` Core Region (`63` C units, `RVA < 0x41a00`):** **`1,071 / 1,109` (`96.57%`)** matched — only **14 real misses** remaining (`vidapi` 5, `menuing` 3, `fsd` 2, `signup` 1, `service` 1, `page` 1, `sysagt_ui` 1), with `cnc.c`, `wgsgui.c`, `mbbs_init.c`, `ftfxy.c`, `shosys.c`, `ftfzmd.c`, `mbbs_api.c`, `winui.c`, `cvtapi.c`, `vbdatim.c`, `aprmod.c`, `ftfexit.c`, `keys.c`, `valpsw.c`, `scnedit.c`, `events.c`, `fsdbbs.c`, `ftfvew.c`, `credit.c`, `autsns.c`, `galds.c`, `galdlink.c`, `chan.c`, `audit.c`, `rip.c`, `swtcls.c`, `sysabt.c`, `sysagt_core.c`, `ftghdl.c`, `ftgmenu.c`, `ftfatx.c`, `account.c`, and `accmcu.c` all at 100% exact (plus `ftfkm.c` at 34/34 effective, `majorbbs.c` 94/95, and `sysagt_dpk.c` 92/97 at 100% of all real functions).
  - Stock R34 behavior preserved; opt-in hardening lives in `patches/security/005-wgserver-fileup-and-pseudokey-bounds.zpatch`.

---

## 3. Borland C++ 5.00 / 5.01 DLLs (`30` Modules)

### 3A. Literal `0-Byte` Whole-PE Exact (`20 / 30` DLLs)

Identical `CODE`, `DATA`, `.idata`, `.edata`, `.reloc`, and PE headers (timestamp-cleared SHA-256 identity) when built with Borland C++ 5.00 / 5.01:

| # | Module | Compiler | Size (B) | Verification Notes |
|---:|---|---|---:|---|
| 1 | `wgswelog.dll` | BC5.00 | 8,192 | 0B whole-PE exact |
| 2 | `wgsisvcd.dll` | BC5.00 | 12,288 | 0B whole-PE exact |
| 3 | `wgsacth.dll` | BC5.00 | 12,288 | 23/23 funcs, 0B CODE / 0B DATA / 0B PE |
| 4 | `wgsignup.dll` | BC5.00 | 12,288 | 11/11 funcs, 0B CODE / 0B DATA / 0B PE |
| 5 | `galscwah.dll` | BC5.00 | 20,480 | 19/19 funcs, 0B CODE / 0B DATA / 0B PE |
| 6 | `galsesah.dll` | BC5.00 | 20,480 | 96/96 funcs, 0B CODE / 0B DATA / 0B PE |
| 7 | `galwebhd.dll` | BC5.00 | 24,576 | 84/84 funcs, 0B CODE / 0B DATA / 0B PE |
| 8 | `galfap.dll` | BC5.00 | 28,672 | 35/35 funcs, 0B CODE / 0B DATA / 0B PE |
| 9 | `galxrfah.dll` | BC5.00 | 32,768 | 198/198 funcs, 0B CODE / 0B DATA / 0B PE |
| 10 | `galuieah.dll` | BC5.00 | 61,440 | 240/240 funcs, 0B CODE / 0B DATA / 0B PE |
| 11 | `galtlcw.dll` | BC5.01 | 36,864 | 100/100 funcs, 0B CODE / 0B DATA / 0B PE |
| 12 | `galmsgah.dll` | BC5.00 | 65,536 | 89/89 funcs, 260/260 exports, 0B PE |
| 13 | `galspx.dll` | BC5.00 | 16,384 | 31/31 funcs, 0B CODE / 0B DATA / 0B PE |
| 14 | `ttivid.dll` | BC5.00 | 40,960 | 133/133 funcs, 0B CODE / 0B DATA / 0B PE |
| 15 | `galfax.dll` | BC5.00 | 36,864 | 80/80 funcs, 0B CODE / 0B DATA / 0B PE |
| 16 | `wgswcvod.dll` | BC5.00 | 49,152 | 203/203 W1 funcs, 17/17 export RVAs, 0B PE |
| 17 | `galsupah.dll` | BC5.00 | 45,056 | 207/207 W1 funcs, 155/155 imports, 0B PE |
| 18 | `galfmah.dll` | BC5.00 | 61,440 | 181/181 W1 funcs, 0B CODE / 0B DATA / 0B PE |
| 19 | `galregah.dll` | BC5.00 | 114,688 | 288/288 W1 funcs, 5/5 export RVAs, 0B PE |
| 20 | `galflmah.dll` | BC5.00 | 69,632 | 317/317 W1 funcs, 13/13 export RVAs, 0B PE |

### 3B. Large C++ STL / Active-HTML Borland DLLs (`10 / 30` DLLs — All Exact Import & Export Tables)

| Module | Compiler | Size (B) | Current State |
|---|---|---:|---|
| `galpmah.dll` | BC5.00 | 172,032 | 431/537 W1, 174/427 W2, exact DATA (19,968 B), exact imports & exports |
| `galacth.dll` | BC5.00 | 139,264 | 230/475 W1, 173/264 W2, 132/132 exact imports & exports |
| `galemlah.dll` | BC5.00 | 192,512 | 191/273 W1, 119/212 W2 (11,701 B emailAgent::synthesize matched), exact imports & exports |
| `galpnqah.dll` | BC5.00 | 204,800 | 337/559 W1, 198/448 W2, exact imports & exports |
| `galforah.dll` | BC5.00 | 360,448 | 216/400 W1, 154/301 W2, exact imports & exports |
| `galrsyah.dll` | BC5.00 | 151,552 | 100/155 W1, 67/117 W2, exact imports & exports |
| `galfilah.dll` | BC5.00 | 376,832 | 156/350 W1, 108/293 W2, exact imports & exports |
| `galtele.dll` | BC5.00 | 479,232 | 603/1,131 W1, 411/841 W2, 373/373 exact imports, 36 ordered OBJs |
| `wgsiutl.dll` | BC5.00 | 77,824 | 153/295 W1, 97/223 W2, 137/137 ordered imports, exact export identities |
| `galwebv.dll` | BC5.01 | 204,800 | 278/643 W1, 98/163 W2, 169/169 ordered imports, BC5.01 + BC5.00 c0d32.obj |

---

## 4. Standalone Utility & Service EXEs (`64` Modules)

### 4A. MSVC Utility EXEs (`3` Modules)

| Module | Toolchain | Size (B) | Current State |
|---|---|---:|---|
| `setuphlp.exe` | MSVC `14.29.30133` + `19.27` `gcommlib` | 55,808 | 100% core parity (`6/6` core funcs, exact RVAs/lengths, `0` import diffs); stock links 43 `19.27` `gcommlib` OBJs |
| `wgscolor.exe` | MSVC `14.44.35217` + `19.27` `gcommlib` | 57,856 | 100% core parity (`5/5` core funcs, `71/71` DATA exports, `0` import diffs, VGA tables extracted from stock); stock links 46 `19.27` `gcommlib` OBJs |
| `wgsappgo.exe` | MSVC `14.44.35217` + `19.27` `gcommlib` | 28,160 | `29/32` (`90.6%`), `32/32` exact byte sizes, all `5/5` `convert_*` exact, exact imports; stock links 41 `19.27` `gcommlib` OBJs |

### 4B. Borland C++ 5.00 Console & GUI Utility EXEs (`49` Modules)

All 49 build natively with Borland C++ 5.00 (`build_bc5.cmd`) and also compile cleanly under MSVC (`FALLBACK_MSVC=1`) when Borland C++ 5.0 is not installed.

- **100.00% MAP-bounded normalized parity (`14` EXEs):** `wgsstart.exe`, `galfxi.exe`, `wgsruncd.exe`, `wgsrunmt.exe`, `wgsrunwz.exe`, `wgsinccf.exe`, `wgsinchf.exe`, `wgsrbk.exe`, `wgsisvc.exe`, `galfnt.exe`, `wgsrbx.exe`, `wgsmref.exe`, `galpfnc.exe`, `galttf.exe`
- **90%–99% MAP-bounded parity (`16` EXEs):** `wgspstat.exe` (98.54%), `galqscvt.exe` (97.45%), `wgsflgcv.exe` (97.19%), `wgsmncvt.exe` (96.96%), `wgsswtcl.exe` (96.90%), `wgszstat.exe` (96.71%), `wgsrdrln.exe` (96.37%), `galiarip.exe` (96.18%), `galfilkw.exe` (95.28%), `galfilin.exe` (94.55%), `wgsrvcln.exe` (93.17%), `wgsnogcv.exe` (91.72%), `wgsaref.exe` (91.50%), `wgsdmod.exe` (91.45%), `galfxp.exe` (91.02%), `wgsdraw.exe` (90.55%)
- **80%–89% MAP-bounded parity (`7` EXEs):** `galflcvt.exe` (87.28% (100% user coverage)), `wgsilang.exe` (83.61%), `wgslang.exe` (83.34%), `wgsadcvt.exe` (83.04% (100% user coverage)), `wgsgdcvt.exe` (82.59% (99% user coverage)), `wgsvbcvt.exe` (82.18%), `galnncvt.exe` (80.99%)
- **Functional / In-Progress BC5.00 parity (`12` EXEs — all verified compiling & string-matched):** `galemcvt.exe`, `galfmcvt.exe`, `galfoman.exe`, `galpnqr.exe`, `galrfc.exe`, `wgsdfcvt.exe`, `wgsmtree.exe`, `wgsmup.exe`, `wgsrbt.exe`, `wgsridx.exe`, `wgsrpt.exe`, `wgssetcl.exe`

### 4C. Borland C++ 5.00 Service EXEs (`2` Modules)

| Module | Compiler | Size (B) | Current State |
|---|---|---:|---|
| `wgssvc.exe` (`wgssvc`) | BC5.00 | 16,384 | Borland C++ 5.00 Windows service wrapper; builds natively under BC5.00 |
| `wgswelog.exe` (`wgswelog_exe`) | BC5.00 | 12,288 | Borland C++ 5.00 event-log utility; builds natively under BC5.00 |

### 4D. Legacy MSVC 6.0 / MFC Admin & Setup EXEs (`10` Modules)

Legacy GUI/console administration utilities reconstructed cleanly for modern MSVC (`MBBS_SDK_INC` / MFC where required):

| Module | Size (B) | Current State |
|---|---:|---|
| `wgscmaps.exe` | 195,072 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgscnf.exe` | 504,320 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgsfndo.exe` | 138,752 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgsint.exe` | 244,224 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgsmkwgm.exe` | 248,320 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgsmsx.exe` | 158,208 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgsswzd.exe` | 419,328 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgsumenu.exe` | 201,216 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgsysdn.exe` | 132,096 | Reconstructed C/C++ source; builds on modern MSVC |
| `wgsysup.exe` | 135,680 | Reconstructed C/C++ source; builds on modern MSVC |
