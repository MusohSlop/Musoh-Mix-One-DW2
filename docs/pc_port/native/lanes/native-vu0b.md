# Lane native-vu0b: Step 7.2's rest (the VU0 interpreter deleted)

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 1, 11 (Step 7) and 15 and its Progress
status block, AGENTS.md's last section, docs/pc_port/native/lanes/native-vu0.md (State and Log: what the first run
switched and what it left replayed, and why), `port/src/native_vu0.c`, `port/src/vu.c` (now only the VU0
interpreter and its helpers), `port/include/ee_macros_native.h`, `include/ee_macros.h`, `port/tests/vu0_equal.c`.

## Where things stand (main 8ffe73f5)

The first run (native-vu0, merged at ca1cd5aa) put 22 inline VU0 primitives in plain C (`ee_macros_native.h`),
proved equal by `port/tests/vu0_equal.c` and traces. Main's `native_vu0.c` runs the resident VU0 program's routines
(sin, cos, sincos(_nomem), atan2, rotzyx(_trans), rot_matrix_x/y/z) in C, but on the interpreter's register file
(`dw2_vu0`) and with INIT_REGS's constants read from there. VU1 and the VIF are gone (native-hw); vu.c keeps only
the VU0 interpreter.

## Goal (NATIVE_PLAN Step 7.2's rest; Daniel: bit-identical VU0 maths)

1. **Pure entry points** in `native_vu0.c`: each resident-program routine as a C function of its inputs, with
   INIT_REGS's constants (VF21-VF31) as a C constant table (`static const`), no register file. The game's calls
   (the EE_VU0_* macros of the routines, under the PC branch of `ee_macros.h` / `ee_macros_native.h`) call them.
2. **The remaining sequences**: the Euler cloth macros (they load VF29-VF31 over the constants and store a stale
   VF4.w / VF7.w: keep exactly what they store), the cylinder collision (`EE_VU0_LOAD_MATRIX_BLOCK19`, VF10-VF28),
   `ee_vu0_store_vumem(_viadd)` (VU0 data memory: a C array or the caller's own storage), `EE_VU0_INIT_REGS`. Where a
   sequence carries a register value from one macro to the next, give the value a name (a local, or a small static
   struct per caller) under the PC guard, unit by unit, with verify5. A trace that reaches the cloth is needed (the
   first run's traces did not: the attract opening shows cloth, `PAD=/dev/null`).
3. **Delete** the VU0 interpreter (what is left of `vu.c`), `dw2_vu0.h` / `dw2_vu0` and the generated PC macro layer
   (`ee_macros_pc.h` and its generator, if nothing includes them any more), and `vu0lib.c` if only the interpreter
   used it. EE kernel macros (EE_DI/EI/SYNC/SYSCALL/MFC0/UMUL) are not VU0: leave them to their own place.
4. Exit test: `vu0_equal.c` extended to every new entry point and sequence (0 differ, random and edge inputs:
   denormals, ±0, the clamps the VU0 does); US Free Mode and soak against main's baselines of 40b703d4
   (`~/dw2-baselines/main/40b703d4/{us_free,us_soak}`) every tick equal and 30 of 30 frames identical; the opening
   (`PAD=/dev/null`) against `~/dw2-baselines/native-hw2/91efbdaa/opening`; EU, FR, DE, JP Free Mode the same
   simulation as builds of 40b703d4; every edited game unit matching the PS2 in five releases; `nm`: no symbol of
   the interpreter left.

## Files

For this lane's run, **native-vu0b owns** `port/src/vu.c`, `port/src/native_vu0.c`, `port/src/vu0lib.c`,
`port/include/ee_macros_native.h`, `dw2_vu0.h` and the PC macro layer, `port/tests/vu0_equal.c`, and the game units
whose VU0 sequences it changes (cloth, collision, the callers of the resident routines). Shared: `include/ee_macros.h`
(PC branch only), `platform.c`, `runtime.c` (small separate hunks). Must not edit the renderer files (lane
native-gpu) or the library-call sites of lane native-libs; where one game unit has both, edit only the VU0 lines
and say so in the commit (the merges then stay hunk-separate).

## Hand-back

Commits on `native-vu0b` (merge main before the final A/B), this file's State updated, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message to main: what is deleted, the results, what is left.

## State

- 2026-12-02: lane opened by main (branch `native-vu0b` from 8ffe73f5, worktree `..\worktrees\native-vu0b`).

## Log
