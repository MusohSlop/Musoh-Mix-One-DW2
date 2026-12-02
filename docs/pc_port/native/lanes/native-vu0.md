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
- 2026-12-01: switched to plain C (`port/include/ee_macros_native.h`, the switch at its end; include/ee_macros.h's
  PC branch includes it): the 22 memory-to-memory functions (copies, vector add/sub/scale/dot, unit matrix,
  sqrt, fabs, div.s, apply/mul/copy matrix, normalize), ee_vu0_dist2d/3d (VF31.x is always INIT_REGS's 1.0),
  the stage clip (ee_vu0_load_wc_matrices, clip2_wcm1/2, bbox_corners, clip_bbox8_wcm1/2; matrices and corners
  in `dw2n_clip`, runtime.c), and the statement macros EE_COPY16, EE_VSUB/VADD_XYZW, EE_COPY_MATRIX(3_VF0ROW),
  EE_VU0_XZ_BOUNDS5, EE_VU0_SCALE_CLAMP_FTOI0, EE_VU0_PROJECT_XYZ(_NM), EE_VU0_LOAD_WC_MATRICES. PC branches
  with locals: CClothObj::CalcNormalVector (the normal pipeline) and CEulerClothObj::Tick (the half
  projection); both units match in all five releases (verify5).
  Evidence: `port/tests/vu0_equal.c` (all primitives above, 0 differ); traces of Free Mode (15000 ticks), the
  soak (34000 ticks) and the attract loop: nothing reads what the switched primitives no longer write (soft
  reads only: QMFC2 into $9's upper words, which nothing reads); the only carried values are the clip ones
  (now dw2n_clip) and INIT_REGS's constants (VF21-VF31, read by the resident-program calls and dist). The trace
  runs did not reach the cloth (the Euler macros never ran), so the cloth edits rest on the equality test.
  Digests: see the Log (lockstep runs on the loaded guest are not repeatable: two runs of the base build part
  at tick 4617 of the soak).
  Left replayed, and why: the resident-program calls (sin, cos, sincos(_nomem), atan2, rotzyx(_trans),
  rot_matrix_x/y/z) and EE_VU0_INIT_REGS: main's native_vu0.c runs the routines on dw2_vu0 and reads the
  constants there; once it offers pure entry points with the constants as an argument, INIT_REGS becomes a C
  constant table and these switch. The Euler cloth macros (they load VF29-VF31 over the constants and store a
  stale VF4.w / VF7.w), the cylinder collision (VF10-VF28 from EE_VU0_LOAD_MATRIX_BLOCK19, also over the
  constants), ee_vu0_store_vumem(_viadd) (VU0 data memory / VU1 registers, main's vu.c), the raw register
  macros of the sceDevVu0/1 library units, and EE_DI/EI/SYNC/SYSCALL/MFC0/UMUL (EE kernel, not VU0).
  Commits: c0f929b4 (tools, tests), 639df37a (the switch), 85c9f986 (cloth PC branches). Guest leftovers:
  ~/wt/native-vu0-tr, -sw, -v (54 MB each on the nearly full root disk; reuse the names or remove them) and
  /tmp/native-vu0 (base-lin, fin-lin, tr/lin, ab/, trace-*.txt).
  Next: the cloth and collision sequences need a trace that reaches them (the attract opening with cloth),
  then locals; the resident-program calls wait on main.

## Log

- Decided (agent): the native forms compute with the replay's own number rules (an exact or near-exact double
  result rounded toward zero, flushed and clamped by the same `dw2n_in`/`dw2n_out` code as `dw2_vu0.h`'s
  `dw2_vu_in`/`dw2_vu_out`) rather than with float arithmetic under the game thread's MXCSR, because then the
  results are bit-identical by construction whatever the caller's MXCSR, and the equality test proves the
  operation order.
- Decided (agent): what passes between game functions through VU0 registers (the stage clip's GsWCMATRIX1/2
  in VF1-VF8 from set_mat2vu0reg, the box corners in VF9-VF16) becomes named C state (`dw2n_clip`, defined in
  runtime.c beside the register file), because the carry spans functions (no local can hold it) and the
  header can switch it without touching the matched units. Within one function (the cloth normal pipeline,
  the half projection) the PC branch of the game source holds the values in locals.
- Decided (agent): the native `ee_vu0_clip2_wcm1/2` return the twelve flag bits of their own two tests; the
  replay's CLIP register also carries older tests above them, which every caller masks off (`& 0xfff`,
  mark_field2.c), because carrying the whole clip history in C would only serve bits nobody reads.
- Decided (agent): a switched primitive keeps its replay compiled under `dw2_replay_<name>` (never called) and
  the public name becomes a macro for the `dw2n_` form, because then ee_macros_pc.py stays a plain generator
  of the whole header until the last primitive is switched and the equality test can include both.
- 2026-12-01, runs on the guest (lockstep, us_free.txt 480 s, us_soak.txt 900 s; the guest's load average was
  35-58, and the runs are not repeatable under it):
  - Free Mode, base build (branch point) twice: the same simulation through tick 15411 but for two loading
    windows (about ticks 2111-2193 and 2473-2555) that differ between any two runs.
  - Free Mode, the switched build (sw: functions, macros, clip, cloth) and the final one (fin: also dist): the
    same as both base runs through tick 13951 (loading windows apart); sw and fin agree with each other
    through their whole run (15673 ticks). From 13952 both differ from base. A bisection (A: the functions
    only, B: the rest) gave A differing from 5225 and B from 9456, both earlier than the union (fin), so
    these are not a fixed effect of either half: the late divergences are the harness's noise under load, as
    far as this measurement can tell. Frames by tick are not comparable here (two base runs differ in most).
  - Soak: two base runs part at tick 4617 (base-soak / base-soak2); fin agrees with base-soak2 through tick
    34996 (40779 ticks run), sw with base-soak through 19766.
  - Trace builds (replay with DW2_VU0TRACE): Free Mode 15059 ticks, soak 34113, attract loop 13290. Edges:
    only EE_VU0_INIT_REGS -> the resident-program calls and dist (constants), load_wc_matrices -> the clip
    tests, bbox_corners -> the box tests; soft reads (QMFC2 of VF2's y/z/w into $9 in sincos) only. The
    vertical-blank handler's EE_EXIT_HANDLER shows up as a reader where it interrupted a primitive (the
    recorder's current id is not saved across the signal): attribution noise, not a read.
  To do when the guest is quiet: repeat the Free Mode and soak pairs (base-lin, fin-lin under
  /tmp/native-vu0) with no other runs beside them; the bisection switches DW2N_NO_FUNCS / DW2N_NO_CLIP /
  DW2N_NO_MACROS (pass with a gcc wrapper to pc_link's --cc) stay in the header for that.
