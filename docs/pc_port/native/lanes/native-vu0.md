# Lane native-vu0: the inline VU0 primitives (NATIVE_PLAN Step 7.2)

Read first: docs/pc_port/native/lanes/README.md (rules, the build guest), NATIVE_PLAN.md sections 11 (Step 7) and 3
(ground rules), docs/pc_port/cop2_forms.md.

## Goal

The PC build stops replaying VU0 macro-mode instructions on a register file. `include/ee_macros.h` holds about 90
assembly statements (`ee_vsub_xyzw`, `ee_vadd_xyzw`, `ee_copy16`, ...), and a few game units hold assembly of their
own; on the PC `tools/pc_port/ee_macros_pc.py` turns each into a replay on the global VU0 state
(`port/include/ee_macros_pc.h`, `port/include/dw2_vu0.h`, the state in `port/src/runtime.c`).

1. `tools/pc_port/vu0_liveness.py`: per primitive, the registers it reads before writing and those it leaves
   written. Self-contained: reads nothing another primitive left and writes all its outputs to memory. The rest
   are stateful.
2. Self-contained primitives become plain inline C on `float[4]` in `port/include/ee_macros_native.h`, with the
   VU's arithmetic where it differs from IEEE (products and sums rounded one at a time toward zero under the
   game thread's MXCSR, which is already round-toward-zero with denormals flushed; no Inf/NaN results: see
   `port/src/vu0lib.c` for the patterns). Bit-identical results are Daniel's decision 3.
3. Stateful primitives: trace the call sequences in game code that pass values in registers between macros, and
   rewrite each sequence's PC branch with locals (game source, under the PC guard; the PS2 branch keeps the macro
   calls).
4. `cfc2` and `vclipw` reads: each becomes the comparison it performs.
5. An equality test per primitive against the replay, with random inputs including zeros, denormals, huge values
   and the all-ones exponent; keep the tests (`tools/pc_port/` or `port/tests/`) runnable on the guest.
6. Switch per primitive, then delete `ee_macros_pc.h`, `ee_macros_pc.py`, `dw2_vu0.h` and the VU0 state in
   `runtime.c`. The resident VU0 program's interpreter and `vu.c` belong to main: list in the hand-back what can go
   from `vu.c` once nothing calls it.

## Files

May edit: `include/ee_macros.h` (PC branch only), new `port/include/ee_macros_native.h`, `port/include/ee_macros_pc.h`,
`port/include/dw2_vu0.h`, `tools/pc_port/ee_macros_pc.py`, `tools/pc_port/pc_link.py` (only where it runs
ee_macros_pc.py), new tools and tests, `port/src/runtime.c` (the VU0 state only), `port/src/vu0lib.c`, game units under
the PC guard. Must not edit: `port/src/gs.c`, `gs_gpu.h`, `render.c`, `render_pk.c`, `dmac.c`, `vu.c`, `native_*.c`,
`port/include/dw2_render.h`.

## Exit test (NATIVE_PLAN Step 7)

- The tick digest identical to main's build at the lane's branch point over the US Free Mode run
  (`tools/pc_port/tick_ab.sh`, 6000 ticks) and the soak battle (`pads/us_soak.txt`), and frames identical. Other
  releases as native-tests provides their pad scripts.
- The equality tests pass.
- No `dw2_vu0` symbol in the linked image, `vcallms` nowhere in the PC build's preprocessed sources (the resident
  program part is main's).
- Every edited game unit matches the PS2 in five releases.

## Hand-back

Commits on `native-vu0`, this file's State section updated, and a final message to main listing: what was switched,
the test results, what is left, and what main must remove from its own files.

## State

- 2026-12-01: lane opened by main.
- 2026-12-01 (in progress): `tools/pc_port/vu0_liveness.py` classifies the 92 primitives (49 self-contained by
  the static reading, 43 stateful) and reads the edges of a trace build. Trace build: `-DDW2_VU0TRACE` (a `gcc`
  wrapper passed to pc_link's `--cc`), hooks in `dw2_vu0.h`'s helpers, recorder in `runtime.c`, the primitive
  ids `DW2_TR_BEGIN(n)` emitted by `ee_macros_pc.py`; `DW2_VU0TRACE=file` at run time. Native forms in
  `port/include/ee_macros_native.h` (`dw2n_*`), equality test `port/tests/vu0_equal.c` run by
  `tools/pc_port/vu0_equal.sh`. Guest outputs under /tmp/native-vu0 (base-pc/base-lin: the branch point's build).
  Next: trace Free Mode and the soak, switch the primitives nothing reads after, digest and frames against
  base-lin, then the stateful sequences.

## Log
