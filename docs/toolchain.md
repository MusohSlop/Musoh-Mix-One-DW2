# Matching toolchain

Pinned GNU C and assembler **2.9-ee-991111**, run using user-local QEMU i386 and a Debian 32-bit libc loader. This compiler produced exact leaf-function matches. It is a compatible candidate; the game's precise original compiler build is not established.

From the project root:

```sh
python tools/ee-gcc/compile.py src/slot_A.c -o build/slot_A.o --keep-asm
python tools/check.py --original inputs/extracted/SLPM_620.05 --object build/slot_A.o --symbol SYMBOL
```

This batch freezes `-O2 -G0` for cc1 and `-G0` for as. Sources are self-contained C; the wrapper invokes cc1 directly without a preprocessor or source rewriting. Global relocations are not resolved. `DW2_EE_TOOLCHAIN` can select another extracted runtime directory; do not silently change compiler artifacts or flags for recorded matches.

The runtime archive restores `tools/ee-gcc` and `tools/python_libs` beneath the project root. Linux x86_64 and Python 3 are required; neither root nor host i386 support is needed. `tools/setup_toolchain.py` re-downloads the pinned compiler/QEMU/libc artifacts and checks SHA-256; it requires `dpkg-deb`. Artifact URLs and checksums are in `tools/ee-gcc/PROVENANCE.json`; QEMU/glibc notices are in `tools/ee-gcc/licenses`.

Capstone 5.0.6 is available by setting `PYTHONPATH=tools/python_libs`; it can decode ordinary MIPS instructions, but is not authoritative for PS2 R5900 multimedia/vector extensions. The verifier checks instruction bytes directly.

Ghidra 11.4.2 was downloaded during initial exploration but never used in this milestone. It is not a project dependency or part of the shipped runtime.
