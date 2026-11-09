# Shin Sangoku Musou (Japan) / Dynasty Warriors 2

A function-matching project for PS2 executable `SLPM_620.05`. This is not a complete decompilation or a playable rebuild. Exact means the checker compared the complete symbol bytes with a compiled C function; decompiler output and semantic similarity do not count.

The user supplied the HW:DE fast-matching workflow. Its matching/claims/commit rules apply, but its AArch64 compiler flags, addresses and pre-existing tools do not. This new target required a minimal ELF extraction, legacy EE compiler and exact-byte checker bootstrap. Subsequent matching uses frozen `-O2 -G0`, six isolated branches, bounded attempts, no linker and no emulator.

## Restore a Drive checkpoint

Unzip the checkpoint. Extract the runtime archive from `toolchain/` into the checkpoint root; it restores `tools/ee-gcc` and `tools/python_libs`. Unzip `reference/dw2-japan-reference.zip` into the same root; the boot executable lands in `inputs/extracted/SLPM_620.05`. Game inputs and runtime binaries are excluded from Git.

Example for a source unit in the exported slot snapshots:

```
python tools/ee-gcc/compile.py slots/A/src/slot_A.c -o build/slot_A.o
python tools/check.py --original inputs/extracted/SLPM_620.05 --object build/slot_A.o --all
```

Exit 0 means all selected functions match exactly; 1 means mismatches; 2 means invalid input or an unsupported comparison such as an unresolved relocation. Read `progress.json` and the slot claims for completed functions. Files with `nearmiss` or `candidate` in their names are not counted as exact.

The checkpoint contains an `all-branches.bundle` for local Git history. `main` holds shared tools; `codex/slot-A` through `codex/slot-F` keep slot commits separate. No branches are merged and no remote is used. To inspect history, clone the bundle locally. The `slots/` snapshots provide the ready-to-check unit sources without requiring worktree setup.

Unresolved object relocations are deliberately rejected; those rows are parked under the no-linker rule. The specific historical compiler revision is unconfirmed, although this preserved compiler produces demonstrated exact matches. Matching coverage counts original symbol bytes, not overall game completeness.

Latest checkpoint: **003**, with **206 exact functions / 7,808 unique text bytes (0.641%)**, out of **3,704 defined function symbols** (including game and SDK/library code). Six agents contributed. All exact matches use the original frozen C pipeline. Other bounded frontend, assembler and compiler-setting probes produced no additional matches. The screened frontier now requires unresolved-relocation support, duplicate-symbol selection, or revisiting capped misses; a focused checker exception has been requested from the user.
