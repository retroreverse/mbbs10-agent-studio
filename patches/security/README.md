# Security & Hardening Patches (`patches/security/`)

The generated MajorBBS v10 R34 workspace is **100% stock R34** by default so you can verify exact stock behavior first. The opt-in Zero-IP `.zpatch` files below address known security and memory-safety issues present in stock R34 binaries without storing any stock source code lines in Git.

All patches in `patches/` are licensed under the **MIT License**.

## Included Ready-to-Apply Security Patches

| Patch | Target Module | Stock R34 Issue Fixed |
|---|---|---|
| [`001-galgsbl-remove-backdoor.zpatch`](001-galgsbl-remove-backdoor.zpatch) | `GALGSBL.DLL` (`modules/galgsbl/galgsbl.c`) | Disables the legacy 16-character hidden input sequence (`.&\|:{#s10*z@k$>q`, checked inside `btuinp()` via `keychk`) that reveals the system's registration number to any connected caller, zeroes `rnokey` in `btuitz()`, and preserves all 88 export ordinals and `struct gsblinf` layout. |
| [`002-wgsfse-xmtcnt-bounds.zpatch`](002-wgsfse-xmtcnt-bounds.zpatch) | `WGSFSE.DLL` (`modules/wgsfse/wgsfse.c`) | Bounds-checks `xmtcnt()` before copying into its 4096-byte stack buffer, rejecting `len <= 0` / `NULL` and chunking oversized transmits safely instead of overflowing the stack. |
| [`003-wgsmainm-negative-lengths.zpatch`](003-wgsmainm-negative-lengths.zpatch) | `WGSMAINM.DLL` (`modules/wgsmainm/wgsmainm.c`) | Rejects negative signed field lengths (`k1len`, `k2len`, `rlen`, `nlen`, `klen`) in `eatobj()` and `eatpage()` before copying or advancing pointers. |
| [`004-galqwk-unsigned-zip-lengths.zpatch`](004-galqwk-unsigned-zip-lengths.zpatch) | `GALQWK.DLL` (`modules/galqwk/galqwk.c`) | Guards negative/zero `len`, `compsize`, and `compsize - inread` in `unzip_read()` and `read_bits()` using unsigned length comparisons so `fread()` can never receive a negative count wrapped to `size_t`. |
| [`005-wgserver-fileup-and-pseudokey-bounds.zpatch`](005-wgserver-fileup-and-pseudokey-bounds.zpatch) | `WGSERVER.EXE` (`modules/wgserver/src/ftfexit.c`, `modules/wgserver/src/keys.c`) | Replaces the unbounded `prot` copy into `buf[256]` in `fileup()` with `stzcpy(..., sizeof(buf))` and switches `getPseudokey2()`'s signed `(INT)uKey >= npkeys2` check to an unsigned bounds check (`npkeys2 <= 0 \|\| uKey >= (UINT)npkeys2`). |
| [`006-galrsy-clsstt-null-check.zpatch`](006-galrsy-clsstt-null-check.zpatch) | `GALRSY.DLL` (`modules/galrsy/csrsy.c`) | Adds a `NULL` guard after skipping hidden classes in `clsstt()` to prevent a `NULL` pointer dereference when the trailing class has flags `0x14`. |
| [`007-galreg-reject-negative-answer-size.zpatch`](007-galreg-reject-negative-answer-size.zpatch) | `GALREG.DLL` (`modules/galreg/galreg.c`) | Changes `reginf[numfds].length != 0` to `reginf[numfds].length > 0` in `init__galreg()` so negative configured answer sizes are routed to the invalid-size handler. |

### Additional Stock R34 Findings (Candidates for Future Patches)
All **159 recipes (147 MajorBBS v10 R34 modules — 100% of first-party DLLs, `WGSERVER.EXE`, and utility EXEs)** ship **100% unmodified stock R34** with zero baked-in bug fixes (preserving stock binary parity). Additional stock R34 issues worth reviewing for opt-in community patches:
- **`WGSERVER.EXE` (`osname` helper in `modules/wgserver/src/sysabt.c`):** Stock binary returns a pointer to an expired local stack buffer (fix: `static CHAR str[0x104]`).
- **`WORLNK.DLL` (`worNodeBlurb`, `City`, `IP`, `Name`, `Phone`, `Sysop`, `WEB` in `modules/worlnk/`):** Stock binary returns a pointer into an expired stack frame (fix: per-getter `static WORNODE`).
- **`WORLNK.DLL` (`wtrst` in `modules/worlnk/wortrn.c`):** Stock binary frees `ch->esctbl` without setting `ch->esctbl = NULL`.

## Applying a Patch (With Automatic 3-Way Merge)

Recommended (automatically 3-way merges into customized or already-patched files):

```cmd
rem Preview first (dry run)
mbbs10-agent-studio.exe --apply-patch patches\security\001-galgsbl-remove-backdoor.zpatch --workspace C:\BBSV10\src --dry-run

rem Apply one patch
mbbs10-agent-studio.exe --apply-patch patches\security\001-galgsbl-remove-backdoor.zpatch --workspace C:\BBSV10\src

rem Or apply all 7 security patches in order
for %p in (C:\BBSV10\src\patches\security\*.zpatch) do mbbs10-agent-studio.exe --apply-patch "%p" --workspace C:\BBSV10\src
```

Or apply the locally materialized standard unified `.patch` directly with Git (Studio automatically creates `patches\security\*.patch` in your workspace from your local stock `BASE`, or export on demand with `--export-patch`):

```cmd
git apply --3way patches\security\001-galgsbl-remove-backdoor.patch
```

Then rebuild the affected module with `build_module.cmd <module>` (or `modules\<module>\build.cmd`):
- Patches `001`–`004`, `006`, and `007` (`galgsbl`, `wgsfse`, `wgsmainm`, `galqwk`, `galrsy`, `galreg`) rebuild standalone with MSVC Build Tools alone.
- Patch `005` (`wgserver`) requires `MBBS_SDK_INC` pointing at the free official `MBBS-v10-module-SDK\inc` headers.
