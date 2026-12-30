# Contributing to `mbbs10-agent-studio`

Contributions — especially community mods, bug fixes, and security patches under `patches/` — are warmly welcome!

## License Terms for Contributions

1. **Patches (`patches/`):**
   All contributions placed under `patches/` are licensed under the **MIT License**. By opening a Pull Request modifying or adding files under `patches/`, you agree to license your patch contribution under the MIT License.

2. **Core Project (everything outside `patches/`):**
   The rest of this repository is licensed under **GNU AGPLv3 (AGPL-3.0)**.
   By submitting a Pull Request or contribution to the AGPL-3.0 portions of this repository, you grant the project maintainer the right to relicense the AGPL-3.0 codebase — including your contributions — to any other **OSI-approved open-source license** (e.g., MIT, Apache-2.0, BSD-3-Clause, GPL-3.0), **subject to an all-or-nothing rule**:
   - Any relicensing must apply uniformly to **all** AGPL-3.0 code in the repository as a whole.
   - The maintainer will never selectively relicense individual contributions or cherry-pick contributor code into a closed/proprietary-only license.

## Zero-IP Contribution Rule

Never commit copyrighted MajorBBS binaries (`.EXE`, `.DLL`), original proprietary source code, `.DAT` databases, `.MCV` files, `.MSG` files, or binary/resource assets (`.RC`, `.ICO`, `.BMP`, `.RES`) to this repository.

- **Always submit patches as Zero-IP `.zpatch` files** generated with `mbbs10-agent-studio.exe --make-zpatch --workspace <dir> --out patches\community\<mod>.zpatch` (never submit raw unified `.patch` files containing stock MajorBBS context lines).
- Keep patches minimal, clean, and self-contained.
