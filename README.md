# Shin Sangoku Musou (Japan) / Dynasty Warriors 2

An exact function-matching project for the unstripped PS2 executable `SLPM_620.05`. The ELF contains 3,704 distinct defined functions, including game and SDK/library code. `progress.json` records the current verified count and byte coverage; only complete function-byte equality from `tools/check.py` counts.

The user authorized necessary checker, relocation/linking and toolchain improvements after checkpoint003. Existing exact sources and original inputs stay unchanged. Six separate local slot branches carry source units, concise claims and compiler profiles. Per-function attempts are bounded; tool failures are never reported as matches. No remote Git pushes are used.

## Restore from Drive

1. Extract the base `ee-gcc-2.9-991111-linux-x86_64.tar.gz` archive from `toolchain/`.
2. Extract `toolchain-relocation-addon-v2.tar.gz`, then `toolchain-compiler-variants-addon-v3.tar.gz` into the same directory.
3. Extract the newest `checkpoints/dw2-japan-checkpoint-NNN.zip` LAST, so its shared tool scripts take precedence.
4. Extract `reference/dw2-japan-reference.zip` there; the boot executable lands in `inputs/extracted/SLPM_620.05`.

Source snapshots are in `slots/A` through `slots/F`. Slot profiles/claims specify compiler build, G setting, relocation option and any address map. Examples:

```
python tools/ee-gcc/compile.py slots/A/src/slot_A.c -o build/slot_A.o
python tools/check.py --original inputs/extracted/SLPM_620.05 --object build/slot_A.o --all
python tools/ee-gcc/compile.py slots/C/src/slot_C04.c -o build/slot_C04.o --small-data 8
python tools/check.py --original inputs/extracted/SLPM_620.05 --object build/slot_C04.o --all --relocate
```

The default frontend remains authentic GNU 2.9-ee-991111. Some units explicitly use `--compiler-version 2.9-ee-990721`; the assembler defaults to 991111. Optional `--assembler-version 2.9-ee-991111a` selects the unmodified assembler from the separately recorded decomp.me variant archive; it emits different floating-point hazard padding. This is an explicit per-unit profile, and the original game's precise assembler build remains unconfirmed. `--language c++` selects the corresponding C++ frontend. No compiler patching is used. Precise historical compiler provenance for every game unit remains unconfirmed.

Exit0 means all selected functions are exact, 1 means mismatches, 2 means invalid/unsupported input. `--original-address` disambiguates one named function; `--address-map` supports batches. `--relocate` resolves supported MIPS object relocations from observed original symbol addresses and compares the resulting complete bytes without ignoring relocation fields. Unknown, ambiguous, malformed, out-of-range or unsupported bindings fail closed. Optional explicit bindings must identify observed original symbols/sections. Referenced data defined in the candidate object, including literals and jump tables, must also match the original after supported pointer relocations. Bindings supply addresses, never replacement bytes.

The archive includes checker outputs, attempted code, objects/assembly, tests and validation fixtures. Attempts and mixed units can contain mismatches; only MATCH records count. The `all-branches.bundle` preserves local Git history and the six separate branches; no slot merging is required to inspect the exported sources. Original game files and vendor runtimes are excluded from Git and supplied separately in Drive. This is a matching project, not a complete game rebuild.
