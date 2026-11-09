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

## Explicit profiles and independent linker

The wrapper now additionally accepts `--small-data N` (frontend AND assembler `-G N`), `--language c++`, and repeatable `--asm-flag=-OPTION`. Defaults are unchanged. All 206 original exact functions passed rebuilding with defaults and checking with the extended checker.

The v2 addon restores updated `tools/ee-gcc/compile.py` and `tools/mips-binutils`. Run `python tools/mips-binutils/run.py ld ...`, `objdump ...`, or `readelf ...`. GNU Debian binutils 2.44 supports R5900; its original package, runtime libraries, checksums and notices are included. Requires Linux x86_64/glibc >=2.38; tested on glibc2.41. The older compiler runtime archive remains required.

Modern ld rejects the legacy assembler's symbol-table `sh_info` bookkeeping. Independent relocation tests therefore reassemble synthetic compiler-generated fixtures through modern as before linking. No game bytes or candidate instructions are patched to satisfy the linker. `tests/test_linker_reference.py` verifies nine function outputs against genuine linked bytes and twelve malformed/range/binding rejections. The relocation checker remains strict by default; relocation is an explicit mode.

## Authentic alternative frontend

`--compiler-version 2.9-ee-990721` selects the preserved 990721 frontend in its real `tools/ee-gcc-variants` directory. It keeps the tested 991111 assembler and does not change the default frontend. A genuine empty variadic Trace function and an 80-byte packet-copy routine match with 990721 where 991111 does not. This is positive compiler evidence, not a claim that every game unit used the same build.

The v3 addon includes three unmodified archived frontends examined in the bounded comparison (990721, 991111a, 2.96), checksums and results. Only 990721 is exposed as an additional stable wrapper profile. The other builds remain exploratory; 991111a and 2.96 did not match Trace. Official GCC 2.95.3 stdarg/backend sources are included solely as reference material, with provenance.
