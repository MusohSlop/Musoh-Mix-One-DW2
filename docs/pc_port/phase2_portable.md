# DW2 PC port phase 2: portable source (PS2 build unchanged)

Status 2026-11-27: **exit test passed: every built game unit and every data unit compiles syntax-only for 32-bit x86
in all five regions, and the five-region PS2 proof still passes.** A real compile to x86 objects still fails in 367 JP units, all in sources that go through the
preprocessor; 348 of those failures are inline MIPS assembly. Plan: [BUILD_PLAN.md](BUILD_PLAN.md) phase 2.
Numbers are *measured*.

## Harness

`tools/pc_port/pc_syntax.py --out DIR [--region R] [--data] [--compile]` selects exactly the units the link
builds: `config/units.json` legacy units, `src/**/<name>.unit.json` units and SDK-assisted units, taken from the
ledger's exact rows of `game_c` and `game_cpp`, plus every `src/**/_data.c` with `--data`. It compiles each one
with the host GCC for `-m32`, using the project include path, `-D DW2_PLATFORM=1` and the plan's
forgiving-compiler flags (`-fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -fsigned-char`), as
gnu89 C or gnu++98 C++ with `-fpermissive`. By default it runs `-fsyntax-only`; with `--compile` it runs
`-c -O1` to a discarded object. It writes nothing into the project. `tools/pc_port/p2_guest.sh 'CMD'` copies
the working tree to the build guest's `~/wt/p2` and runs `CMD` there.

The compiler is the guest's GCC 14 with 32-bit multilib, which is already installed, so nothing new was
installed. Choosing the PC compiler (the plan says clang) is still the phase 3 toolchain decision.

## Changes so far

1. **`include/platform.h`**: `DW2_PLATFORM_PS2` (default) and `DW2_PLATFORM_PC`, the one switch PC code tests.
2. **128-bit integers.** The EE's `__attribute__((mode(TI)))` integer (`u_long128`, `u128`, `UI80`, `Quad`
   and other local names, in headers and in self-contained legacy sources) has no 32-bit x86 equivalent. The PC
   build passes `-D TI=V4SI`, which turns every such typedef into a 16-byte, 16-aligned vector of four ints
   without editing any typedef. Copies and `sizeof(u128)` packet counts work unchanged.
3. **Zero stores of a 128-bit word**: 60 sites in 26 sources (11 of them legacy) changed from `x = 0` to
   `x = (u128){0}`, using each site's own type name. The EE compilers 2.9-ee-990721, 991111 and 991111-01 emit
   identical assembly for both forms (tested), and the PC accepts the compound literal for a vector. The legacy
   sources' `source_sha256` values in `config/units.json` were updated.
4. **`include/053_ending.h`** (US and later arm): three character constants that held a raw newline
   (`'` line break `'`) are now `'\n'`, the same value. Old cpp accepted the raw form; modern GCC rejects it.

Result: syntax-only, 0 errors in JP (2,057 units), US (2,109), EU, FR and DE (2,121 each), all including the
180 data units.

**PS2 proof of these changes (2026-11-27):** all five regions rebuild SHA-identical from fresh compiles of every
unit. JP `link-20261127-174744-2112b558` (`--data`) and US `link-20261127-175522-9406743b` (`--region us --data`)
each have 0 non-zero retained data bytes. EU `link-20261127-180235-299fe48c`, FR `link-20261127-182033-8207fa13`
and DE `link-20261127-182737-a93c92dd` link 3,737 functions each. So the phase 2 exit test passes at this point:
the five-region proof passes, and the syntax-only PC compile passes.

## Real compile (`--compile`), JP: what phase 2 still has to do

1,690 of 2,057 units compile to x86 objects. The 367 that fail:

| Cause | Units | Where |
|---|---|---|
| MIPS register names in `asm` (clobbers `$8`/`$9`/`$10`, register variables) | 288 | `include/ee_macros.h` (222 `src/game_c`, 65 SDK-assisted, 1 C++) |
| VU0 instructions inline (`lqc2`, `vsub.xyzw`, `vcallms`, …) | 71 | `include/ee_macros.h` and a few sources |
| Other (output constraints, `sync`) | 8 | `src/game_c` |

No legacy source fails. Every failing unit is preprocessed, so `#if DW2_PLATFORM` branches can fix it without
touching the PS2 text. `include/ee_macros.h` holds 92 primitives, each with one `asm` statement: 16-byte copies,
dot products, VU0 micro-routine calls (sin, cos, atan2, rotation matrices), syscalls.

## Next steps

1. **PC branch of `include/ee_macros.h`.** A C body for each of the 92 primitives, selected by `DW2_PLATFORM`.
   The VU0 routines must compute exactly what the game's VU0 program computes (see `vu1_programs.md`:
   `VU0_MPG_Start` uses custom polynomials set by `init_vu0_regs`). They are tested against the original with
   random inputs (plan section 11). The register-clobber barriers become nothing on PC.
2. **The 8 other units.**
3. **`long` is 64-bit on the EE and 32-bit on x86** (551 uses in 60 units, `hardware_touch.md`). A syntax check
   cannot see the size change, so add `static_assert(sizeof(T) == N)` for every struct that is read from disc or
   laid over a buffer, with N from the PS2 build, then typedef the 64-bit uses.
4. **Linking the C++ units on PC.** The matched C++ sources declare classes per file and call each other by
   their GCC 2.9 mangled names through `extern "C"` (for example `Unit__7CVector`). A PC link needs those names
   to resolve: either define the PC symbols under the same names, or map them at link time. GCC 2.9 also places
   the vtable pointer after a class's first members, where modern GCC puts it at offset 0. Any code that relies
   on raw offsets inside such classes must be found before phase 3.
5. Exit test for phase 2: the full five-region PS2 proof passes, and the syntax-only PC compile passes. The
   second part passes today; the first is re-run after each change.
