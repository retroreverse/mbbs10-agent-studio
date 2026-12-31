"""Zero-IP 2-Stage Replay + Humanization Pipeline (`byo_replay`).

Stages:
  - Stage 0: Deterministic binary unpack (PKLITE 1.15) + Borland TD16 (FB52)
             metadata extraction + batched headless Ghidra 12.2 lift.
  - Stage 1: Zero-IP plaintext Token-Matrix Patch (`*.tmpatch`) deterministic
             zero-compiler replay with strict per-function SHA-256 drift gating.
  - Stage 2a: Automatic binary debug-symbol (TD16) + distributable/BYO header
              symbol recovery pass (runs before Stage 2b).
  - Stage 2b: Clean-room identifier-scoped rename map (`*.sym`) + line-anchored
              pure-comment map (`*.cmt`) with 0 lines of C code.
"""
from __future__ import annotations

__version__ = "1.3.0"

from .codec import (
    BinaryImage,
    CodecError,
    GLUE_ALL,
    GLUE_CTRL,
    GLUE_OPS,
    GLUE_TYPES,
    Patch,
    PatchBlock,
    TokenDriftError,
    UnencodableTokenError,
    UnitPatch,
    apply_stage2,
    decode_patch,
    detokenize_auto,
    detokenize_line_exact,
    encode_function_ops,
    encode_recipe,
    parse_patch,
    render_decoded_files,
    tokenize_c,
    tokens_sha256,
)
from .ghidra import (
    DEFAULT_GHIDRA_CACHE_DIR,
    GHIDRA_RELEASE_URL,
    PINNED_GHIDRA_VERSION,
    MIN_JDK_MAJOR,
    check_engine,
    default_tools_dir,
    ensure_engine,
    run_ghidra_batch_lift,
    run_ghidra_lift,
    validate_ghidra_project_path,
)
from .humanize import humanize_source
from .inspector import (
    audit_cmt,
    audit_recipe,
    audit_sym,
    audit_tmpatch,
    run_canaries,
    run_drift_test,
)

__all__ = [
    "__version__",
    "BinaryImage",
    "CodecError",
    "TokenDriftError",
    "UnencodableTokenError",
    "Patch",
    "UnitPatch",
    "PatchBlock",
    "GLUE_OPS",
    "GLUE_TYPES",
    "GLUE_CTRL",
    "GLUE_ALL",
    "tokenize_c",
    "tokens_sha256",
    "detokenize_auto",
    "detokenize_line_exact",
    "parse_patch",
    "decode_patch",
    "render_decoded_files",
    "apply_stage2",
    "humanize_source",
    "encode_function_ops",
    "encode_recipe",
    "audit_tmpatch",
    "audit_sym",
    "audit_cmt",
    "audit_recipe",
    "run_canaries",
    "run_drift_test",
    "check_engine",
    "default_tools_dir",
    "ensure_engine",
    "run_ghidra_batch_lift",
    "run_ghidra_lift",
    "validate_ghidra_project_path",
    "PINNED_GHIDRA_VERSION",
    "MIN_JDK_MAJOR",
    "GHIDRA_RELEASE_URL",
    "DEFAULT_GHIDRA_CACHE_DIR",
]
