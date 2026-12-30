---
name: apply-security-patches
description: Apply opt-in Zero-IP .zpatch security patches from patches/security/ (with automatic 3-way merge) to a generated MajorBBS v10 workspace and rebuild cleanly.
---

# Apply Security Patches

1. **Confirm with the user:** The generated workspace starts 100% stock R34. Always confirm before applying any patch from `patches/security/`.
2. **Inspect & dry-run first:**
   - Review the locally materialized unified diff `patches\security\<patch>.patch` (or run `mbbs10-agent-studio.exe --export-patch patches\security\<patch>.zpatch --workspace C:\BBSV10\src`) so the user can see the exact lines changing.
   - Dry-run before writing:
     ```cmd
     mbbs10-agent-studio.exe --apply-patch patches\security\001-galgsbl-remove-backdoor.zpatch --workspace C:\BBSV10\src --dry-run
     ```
3. **Apply cleanly (with automatic 3-way merge):**
   ```cmd
   mbbs10-agent-studio.exe --apply-patch patches\security\001-galgsbl-remove-backdoor.zpatch --workspace C:\BBSV10\src
   ```
   - If the sysop already modded another section of the same file (or stacked another patch), `--apply-patch` runs a 3-way merge (`OURS` + local stock `BASE` from `.studio_base.zip` + `THEIRS`) automatically.
   - If a true overlapping conflict occurs (exit code `1`), inspect the standard `<<<<<<< / ======= / >>>>>>>` markers, resolve them cleanly, and confirm with the user.
4. **Commit, rebuild & verify in staging:**
   - Rebuild each affected module with `build_module.cmd <module>`:
     - Standalone (zero external SDK headers): `galgsbl` (`001`), `wgsfse` (`002`), `wgsmainm` (`003`), `galqwk` (`004`), `galrsy` (`006`), `galreg` (`007`).
     - SDK-linked (`MBBS_SDK_INC` set to `MBBS-v10-module-SDK\inc`): `wgserver` (`005`).
   - Verify exports (`galgsbl.def` — all 88 ordinals intact), commit the patch cleanly in the local workspace Git repo, and test in a staging copy before deploying to production (following shutdown -> backup -> install -> restart in `skills/mod-mbbs10-module/SKILL.md`).
