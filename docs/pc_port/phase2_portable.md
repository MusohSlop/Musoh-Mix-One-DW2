# DW2 PC port phase 2: portable source (PS2 build unchanged)

Status 2026-11-27: **exit test passed, and more: every built game unit and every data unit now compiles to real
32-bit x86 objects (`--compile`, not only `-fsyntax-only`) in all five regions.** Before the `ee_macros.h` PC branch,
367 JP units failed that real compile. The five-region PS2 proof is re-run after each change. Plan: [BUILD_PLAN.md](BUILD_PLAN.md) phase 2.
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

## The PC branch of `include/ee_macros.h`

`include/ee_macros.h` (92 primitives, each one `asm` statement modelling an EE/VU0 instruction sequence) now
starts with `#include "platform.h"`. On the PC it includes `port/include/ee_macros_pc.h`; its PS2 text sits
unchanged in the `#else /* PS2 */` branch.

* **`port/include/dw2_vu0.h`**: the VU0/EE state as C, header-only. It has VF0..VF31 (VF0 fixed at (0,0,0,1)),
  ACC, VI0..VI31 (status, MAC, CLIP, I, Q and the other control registers), the EE GPRs the primitives name, LO/HI
  and the 4 KB VU0 data memory. On it, one function per instruction family: FMAC (add/sub/mul/madd/msub/max/mini
  with ACC, broadcast, Q and I forms, MAC Z/S flags), VOPMULA/VOPMSUB, VMOVE/VMR32/VABS, VFTOI/VITOF, VCLIPw
  (24-bit CLIP history), VDIV/VSQRT/VRSQRT into Q, VMTIR, VIADD, VSQI/VLQI, QMTC2/QMFC2/CFC2/CTC2, PROT3W and
  the EE FPU divide. Arithmetic follows the VU rules as far as they are portable: denormal operands read as 0,
  Inf/NaN patterns read as the largest finite value, and results round toward zero, flush and clamp. The product
  of VMADD/VMSUB is rounded before the add. This is a model to be measured against the original (plan
  section 11), not a proven bit-exact one.
* **`tools/pc_port/ee_macros_pc.py`** generates `ee_macros_pc.h` from the PS2 header. It expands the
  function-defining macros the header instantiates and #undefs, substitutes the `EE_VSQRT_*` string macros,
  drops the `register ... __asm__("$N")` bindings, and replaces every `asm` statement by C that runs the same
  instructions in the same order on that state. Operands become locals, outputs are written back. The one
  hand-scheduled loop (`1:` ... `bnez`, with its delay slot) becomes a C loop that keeps the delay-slot order.
  Persistent registers (clip matrices in VF1..VF8, the cloth pipeline, the VU0 constants VF21..VF31) therefore
  behave as on the PS2. An unknown instruction is an error. `--check` reports whether the generated file is
  current. Regenerate after any edit to `ee_macros.h`.
* **VU0 microprogram calls** (`vcallms` 0x0..0x80: sin, cos, sincos, atan2, rotation matrices) call
  `dw2_vu0_callms(address)`. That function, the EE kernel hooks (`dw2_ee_syscall`, `dw2_ee_status`,
  `dw2_ee_di`/`ei`) and the `dw2_vu0` state object are declared but not yet defined: they belong to the port
  runtime (phase 3). The microprogram must compute exactly what `VU0_MPG_Start` computes (see `vu1_programs.md`);
  the natural form is a small VU0 micro-mode interpreter running the program read from the user's executable.
* **The four whole-function assembly sources** (`165_NdimGeometry` MulAdd, `166_CoreShader` ClipCheck,
  sceVu0ViewVolumeClip, InterpolateNode) gained a hand-written `#if DW2_PLATFORM == DW2_PLATFORM_PC` branch.
  It performs the same VU0/MMI operations in the same order on the emulator, including MulAdd's
  one-vector-at-least behaviour and InterpolateNode's PROT3W loop. The PS2 text is unchanged in `#else`.
* **Harness**: `pc_syntax.py` adds `-I port/include` and, for SDK-assisted units, compiles a copy whose
  `sdk_*.h` includes read `ee_macros.h`, exactly as `verify_all.build` does for the PS2.

Result of `--compile`: 0 failures in JP (2,057 units), US (2,109), EU, FR and DE (2,121 each), including the 180
data units.

PS2 proof of this change (2026-11-27): all five regions rebuild SHA-identical from fresh compiles of every unit.
JP `link-20261127-185343-98d859ec` and US `link-20261127-185841-b2c84dd4` ran with `--data`; EU
`link-20261127-190444-b514b321`, FR `link-20261127-191041-ecc60668`, DE `link-20261127-191700-3881d294`.

## The EE data model on the PC (`long`, alignment, `bool`)

The EE compilers do not lay data out like a 32-bit x86 GCC. The PC build reproduces the EE layout without editing
any source, legacy files included: `tools/pc_port/pc_model.py` rewrites each unit's preprocessed text, and the PC
compile adds `-malign-double`. Each rule below was measured on the EE compilers.

| EE rule | PC treatment |
|---|---|
| `long` is 64-bit (ILP32 with 64-bit long); `1L` is 64-bit | the keyword `long` becomes `long long` (not in `long long` / `long double`); literal suffixes `L`/`UL` become `LL`/`ULL` |
| 8-byte members are 8-aligned | `-malign-double` |
| `typedef struct T {...} Name __attribute__((aligned(N)));` aligns the struct type, not only the typedef | the attribute is moved in front of the declarator, where modern GCC gives it to the type |
| 2.9-ee-990721 frontends only: `typedef T Name[N] __attribute__((aligned(A)));` sets the alignment of the shared array type `T[N]`, so every later `T[N]` (and `T[k][N]`) in the unit is A-aligned; the 991111 frontends fixed this | for units built with a 990721 frontend, later array declarations of that type get the attribute explicitly |
| C++ `bool` is 4 bytes, 4-aligned | each `bool` declaration (also in comma lists) takes a 4-aligned slot with 3 padding bytes; the value stays a native bool in the low byte |
| local register bindings `asm("$N")` | dropped on the PC |

**Verification** (`tools/pc_port/layout_audit.py`, build guest). For every built unit, every struct, union and
class defined at file scope in both preprocessings gets a `sizeof`/`__alignof__` probe. The probe is compiled
with the unit's own EE compiler and flags, and with the PC compiler under the model. JP: 6,535 type definitions
in 2,057 units; US: 6,761 in 2,109 (`docs/pc_port/layout_audit_jp.json`, `layout_audit_us.json`). Without the
model (`--no-model`, `-malign-double` still on), 59 distinct types differ in 117 units. With it, only **5
polymorphic C++ classes** differ: `CBaseObj`, `CFixModelObj`, `CEffect2D`, `CEffect3D` and `CLocus`, each 16
bytes larger on the PC. That is the vtable-pointer placement difference: GCC 2.9 puts the vptr after the first
members, modern GCC puts it at offset 0. It is the C++ ABI item below. Sizes and alignments are compared, not
every member offset. A shift that keeps both size and alignment equal would not show here.

All five regions still compile to x86 objects with the model on (`pc_syntax.py --compile`, the model is the
default; `--no-model` disables it).

## Next steps

1. **Port runtime for VU0** (phase 3): define `dw2_vu0`, `dw2_vu0_callms` (run `VU0_MPG_Start`, loaded from the
   user's executable), and the kernel hooks. Then test every primitive with random inputs against the original
   (the header's `EE_MACROS_PROBE` functions are a ready list), which measures the arithmetic model.
2. **Member offsets.** Extend the layout audit from size/alignment to every member offset (`offsetof` probes),
   and keep it as a regression check for later PC-only changes.
3. **Linking the C++ units on PC** (measured and planned in [cxx_abi.md](cxx_abi.md)). The matched C++ sources declare classes per file and call each other by their
   GCC 2.9 mangled names through `extern "C"` (for example `Unit__7CVector`, and the new PC MulAdd). A PC link
   needs those names to resolve: either define the PC symbols under the same names, or map them at link time.
   GCC 2.9 also places the vtable pointer after a class's first members, where modern GCC puts it at offset 0.
   Any code that relies on raw offsets inside such classes must be found before phase 3. The layout audit names
   the five classes affected (`CBaseObj`, `CFixModelObj`, `CEffect2D`, `CEffect3D`, `CLocus`); the matched
   sources' per-file "view" structs with padding arrays (`char pad[0x80b0]`) depend on the PS2 offsets.
