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

5. **Added by main (2026-12-02):** section 15's final audit forbids any `nm` symbol matching
   `sce(Dma|Vif|Gif|Gs|Dev|Vu0|Vpu)` or `dw2_vu`. In main's US build at 40b703d4 this lane's area still has `dw2_vu0`,
   `dw2_vu0_callms`, `dw2_vu0_code_load`, `dw2_vu0_micro_gen`, `dw2_vu0_micro_is`, `dw2_vu_fmac`, `dw2_vu_in`,
   `dw2_vu_out`, `dw2_vu1_reg_word` (native_stage.c: that function and its callers may be edited, small hunk),
   `sceVpu0Reset` and about 40 `sceVu0*` functions (libvu0: `port/src/vu0lib.c`; the game's own
   `sceVu0ParallelLight__2CS...`, `sceVu0ViewVolumeClip__2CS...`). The game's calls reach bit-identical native C
   functions under port names (a PC-guard header mapping the SDK names, or edits at the call sites: the lane's call,
   recorded), and the libvu0 units leave the PC link (pc_link.py's lists, shared: small hunk). `sceDevVu0*`,
   `sceDevVu1*`, `sceDevVif*` are native-libs'.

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
- 2026-12-02: Goal 1-3 and 5 done (commit 4840ded6 and after): `native_vu0.c` has the nine routines as `dw2m_*`
  functions of their arguments, the constants a table; `ee_macros_native.h` defines every primitive without the
  replay; vu.c, dw2_vu0.h, ee_macros_pc.h leave the build (frozen in `port/tests/ref/` as the test's oracle);
  ee_macros_pc.py and vu0_liveness.py deleted; the libvu0 names renamed at the link (`pc_link.py libvu0_names`);
  dw2_vu1_reg_word is native_stage.c's `dw2_stage_vu1_word`. The US image has no `sceVu0*`, `sceVpu0*` or `dw2_vu*`
  symbol. `vu0_equal.c` (`tools/pc_port/vu0_equal.sh N ELF [only]`): 48 forms, 0 differ.
  Done; handed back (2026-12-02, main 50be5a61 merged at 1c83f634). Final results (Log, last entries): the
  equality test 0 differ; US Free Mode, soak, opening and EU, FR, DE, JP Free Mode every frame identical, the digest
  differing only by pointers the change moved (the heap -64 KB in every release, static data -4 KB in FR and -64 B
  in JP: DIGESTDUMP words all by those amounts); verify5 all five releases; the Windows host builds (not run).
  Left: the sceDev* device units and sceVu0MemReadQ/WriteQ (native-libs') still use the raw VU0 register
  macros, now a logged no-op; main's baselines after this merge differ in heap pointers (re-record them).
  Guest leftovers: none (removed at hand-back).

## Log

- 2026-12-02, traces (DW2_VU0TRACE builds of the replay at 8ffe73f5 plus a check in vu.c's VCALLMS that compared
  VF21-VF31 with init_vu0_regs's values at every call; the edges dumped every 16K primitives, so a run killed at
  its end loses almost nothing): the attract opening (`PAD=/dev/null`, 420 s, the cloth's Euler and collision
  blocks running: 1.0 million GLOBAL_FORCE reads, 7.8 million SPRING reads) and US Free Mode (330 s). Found:
  - Every constant a resident routine read was init_vu0_regs's (about 7 million calls, the check found no other
    value; no edge into a routine from EE_VU0_LOAD_MATRIX_BLOCK19, the Euler blocks or CS::InterpolateNode, which
    all load over VF21-VF31 on the PS2).
  - Carried between functions: EE_VU0_LOAD_MATRIX_BLOCK19's VF10-VF28 into CollideWithParticle's blocks; VF4.w
    into EE_VU0_EULER_GLOBAL_FORCE (the force's w) from EE_VU0_EULER_SPRING or COLLISION_PROJECT_FLAGS only;
    VF7.w into SPRING's scratch from SPRING, COLLISION_LERP or COLLISION_PROJECT_FLAGS only. Within
    CollideWithParticle: VF2-VF5, VF7 from block to block.
  - Soft reads only otherwise (QMFC2 of VF2's y/z/w in sincos).
  Earlier traces (lane native-vu0: Free Mode 15059 ticks, the soak 34113, the attract loop 13290) agree.
- Decided (agent): the resident routines keep the interpreter's float arithmetic (SSE under the game thread's
  MXCSR, round toward zero with denormals flushed, exceptions masked inside the call as VCALLMS had them) rather
  than the dw2n_ double forms: the same operation sequence as the interpreter's FMAC, proved by vu0_equal.c
  against the interpreter running the game's own VU0_MPG_Start (read from the release's executable).
- Decided (agent): INIT_REGS's constants are a static table in native_vu0.c; EE_VU0_INIT_REGS compares the game's
  rows with it and logs a difference once (the traces: no other value ever reached a routine).
- Decided (agent): the frozen replay and interpreter (port/tests/ref/: vu.c's VU0 part, ee_macros_pc.h,
  dw2_vu0.h) stay as vu0_equal.c's oracle, outside the build (nothing in the PC build includes or links them):
  without them the equality test has nothing to prove the C against. The generator ee_macros_pc.py and
  vu0_liveness.py (which read the live replay) are deleted.
- Decided (agent): the libvu0 names go at the link: pc_link.py renames every object's sceVu0<Name> (and
  sceVpu0Reset) to dw2m_<Name>, which vu0lib.c defines (frame_parity.c's one call too). A header that renames
  them in the sources would rename the game's own C++ function CS::sceVu0ViewVolumeClip before stage 2 pairs its
  Itanium name with the GCC 2.9 one, and the unpaired name is then made local (unresolved in its caller); edits at
  the call sites would touch about 296 game files.
- Decided (agent): what the cloth's blocks pass on is named state in native_vu0.c (dw2n_collision: VF10-VF28;
  dw2n_cloth: VF4.w and VF7.w, written by exactly the blocks the traces saw write them); within CollideWithParticle
  the registers are its PC branch's local `dw2n_cyl_state` (one declaration under the PC guard; the macros keep
  their names).
- Decided (agent): the SDK device code's raw VU0 register macros (EE_CFC2_VI, EE_CTC2_VI, EE_QMFC2_VF, VSQI/VLQI,
  VCALLMSR, FBRST, SQC2_VF*) become one logged no-op that reads 0 (dw2m_cop2_gone): there is no VU0; those units
  (graphdev, devvu0, devvu1) are native-libs', and the port overrides the ones the game calls.
- Decided (agent): CS::ClipCheck and CS::sceVu0ViewVolumeClip return only their own tests' flags (12 and 6 bits;
  the CLIP register's older tests went with it): the one caller of each masks to those bits, and ClipCheck's
  caller never runs (g_scissorPlane.count is never set).
- Decided (agent): a store to VU0's own data memory (not VU1's register window) is logged and dropped: the game's
  two stores go to VU1's VF30, and nothing reads VU0 memory now that ROTZYX_TRANS keeps its scratch in C.
- Decided (agent): an angle whose reduction never ends (NaN, Inf, |x| beyond 2^20 or so) hangs the routine as main's
  native_vu0.c did (the interpreter's 500000-pair cut-off went with it); the test keeps |x| < 2^14.
- 2026-12-02, A/B at 4840ded6 (US, lockstep; base = 75f3c47f built on the guest, whose digest equals main's
  baselines of 40b703d4 and native-hw2/91efbdaa in every tick):
  - vu0_equal.c, 5000 cases a form: 48 forms, 347643 cases, 0 differ.
  - Free Mode 330 s: 30 of 30 frames identical with ~/dw2-baselines/main/40b703d4/us_free; the digest equal to tick
    5038 and different from 5039 on, by heap pointers only: the port's BSS is 38 KB smaller (the interpreter's
    decode cache, program memory and the register file), `_end` went from 0x4d1c44 to 0x4c8774, below a 64 KB line,
    so the heap (its start rounded up to 64 KB, ps2mem.c) starts at 0x4d0000 instead of 0x4e0000; DW2_DIGESTDUMP of
    tick 6000, this build against the base build: 618 words differ, every one by -0x10000.
  - The opening (`PAD=/dev/null`, 420 s, pads/opening_ticks.txt): against native-hw2/91efbdaa 27 of 55 frames
    identical, the simulation parting at tick 2810. The same build with a 40 KB array added to the port's BSS
    (heap back at 0x4e0000, nothing else changed): 55 of 55 frames identical and every tick equal (12127). So the
    VU0 code is the same, and under the signal-driven vertical blank of 8ffe73f5 the opening's simulation depended
    on where the heap starts. With main's Step 10.2 merged (50be5a61, the vertical blank on the game's thread) it no
    longer does (below).
  - verify5 (the five wave units and slot_A247): every release matches (5 of 5 functions, the legacy unit exact).
- Decided (agent): no padding to hold the heap where it was: an array that exists only to keep `_end` above a line
  would be dead weight, and the next change of the port's size (native-gpu, native-libs) moves the heap anyway; the
  padded run is the proof that the VU0 change itself is exact.
- 2026-12-02, hand-back A/B at 1c83f634 (main 50be5a61 merged; lockstep; base builds of 75f3c47f, for the opening
  of 50be5a61, on the guest; DIGESTDUMP words compared by their difference):
  - vu0_equal.c, 20000 cases a form: 48 forms, 1,390,284 cases, 0 differ.
  - US Free Mode 330 s against ~/dw2-baselines/main/40b703d4/us_free: 30 of 30 frames identical; digest equal to tick
    5038, then heap pointers only (tick 6000: 618 words, all -0x10000).
  - US soak 700 s against main/40b703d4/us_soak: 30 of 30 frames identical; digest equal to 4418, then heap pointers
    only (tick 20000 against the base build's soak: 926 words, all -0x10000). (The base build's own soak parts from
    the baseline at tick 21780, past this run's end: the long soak is not repeatable that far on the loaded guest.)
  - The opening (`PAD=/dev/null`, 420 s, opening_ticks.txt) against native-hw2/91efbdaa: 55 of 55 frames identical
    (the build of 50be5a61 also 55 of 55 and every tick equal); digest equal to tick 5572, then heap pointers only
    (tick 7000 against the 50be5a61 build: 783 words, all -0x10000). No divergence at 2810 any more.
  - EU, FR, DE, JP Free Mode (region pads, lockstep, to tick 7000) against builds of 75f3c47f side by side: 30 of 30
    frames identical in each; dumps of tick 6000: EU 807 and DE 807 words all -0x10000; FR 1343 words, -0x10000 (807)
    and -0x1000 (536: FR's .rodata shrank by 0x778 bytes and the page-aligned data moved down one page, maindata
    0x2c15a0 -> 0x2c05a0); JP 518 words all -0x40 (JP's static data 64 bytes lower). No other difference.
  - verify5: the five wave units and slot_A247 match in all five releases. nm (US): no sceVu0*, sceVpu0*, dw2_vu*,
    no symbol of the interpreter (vu0_dec, vu0_micro, dw2_vu0_callms ...). The Windows host builds (not run).
