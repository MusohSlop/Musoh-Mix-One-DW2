# Lane native-libm: the game's float maths as the port's own, the same in the Linux and Windows programs

Read first: docs/pc_port/native/lanes/README.md, docs/pc_port/native/HANDOFF.md ("The task" and "Tools"),
NATIVE_PLAN.md section 15 and its Progress, AGENTS.md's last section, BUILD_PLAN.md section 5.2,
`port/src/mathfix.c`, and lane native-win's brief (lanes/native-win.md, its Log on the float maths).

## Where things stand (main bc6c9a2b, 2026-12-03)

The program is built for Linux (glibc's libm) and for Windows (MinGW over msvcrt, Wine's on the guest). Lane
native-win found that they disagree: glibc's i386 `sinf` and `powf` are not `(float)sin(double)` /
`(float)pow(...)` (1.4 % and 0.06 % of 4 million inputs differ), MinGW's are, and msvcrt's `acos` and `tan` differ
from glibc's in the last bits (equal after mathfix.c's rounding to float on the inputs tried). Free Mode and the
opening show no difference yet, but nothing guarantees it. On the PS2 these functions are newlib's single-precision
ones (mathfix.c's header).

**Decided (main, 2026-12-03):** the port owns the maths functions the game calls, one implementation compiled into
both programs: newlib's single-precision functions (fdlibm-derived, the PS2's own library) where the game calls the
float versions, fdlibm where it calls double ones, keeping mathfix.c's finite results at the edges. Linux and
Windows then agree bit for bit, on any Windows, and the results are the PS2 library's wherever the PC's float unit
computes as the EE's does. Where glibc rounded otherwise, the Linux program's results change: that is accepted and
measured, not avoided.

## Goal

1. **The list**: every C maths function the game and the port call, in both programs (undefined symbols of the
   objects against libm / msvcrt: sinf, cosf, tanf, asinf, acosf, atanf, atan2f, sqrtf, powf, expf, logf, fmodf,
   floorf, ceilf, fabsf and the double ones).
2. **The implementations**: newlib's `sf_*.c` / `ef_*.c` (and fdlibm's `s_*.c` / `e_*.c` for the double ones the
   game uses) in the port (`port/src/mathfix.c` or a file beside it), with their copyright notices (Sun's fdlibm
   notice: keep it in the file), compiled with the same flags in both programs (-msse2 -mfpmath=sse; no x87, no
   fused multiply-add, no -ffast-math), defined so that both links take them before libm/msvcrt. The PS2 edge
   behaviour of mathfix.c stays (no NaN or infinity out).
3. **Proof of agreement**: a test program (tools/pc_port/, built for Linux with gcc -m32 and for Windows with
   i686-w64-mingw32-gcc, run under Wine) over at least 4 million inputs per function, including the edges: the two
   programs' outputs identical bit for bit; and how many differ from glibc's (the change to the Linux program).
4. **Lockstep**: US Free Mode, soak and opening on Linux against `~/dw2-baselines/main/bc6c9a2b9` (expect changes
   where glibc rounded otherwise: report each differing stretch of the digest and each differing frame with its
   pixel count and largest difference), the Windows program under Wine (`win_ab.sh`) equal to the Linux program tick
   for tick and frame for frame on all three, and standing5's Free Mode on the other four releases. A visible change
   (more than a few levels in a few pixels) goes in the hand-back with PNG paths for Daniel (scratch folder, not the
   repository).

## Files

**native-libm owns** `port/src/mathfix.c`, a new maths file beside it, the test tool, and small link-order hunks in
`pc_link.py`, `pc_win.py` and the hosts' build scripts (lane native-m64-port owns those files for the 64-bit
switch: keep hunks separate and small). Must not edit game sources or other port files.

## Hand-back

Commits on `native-libm` (merge main before the final tests), this file's State, a Progress entry in NATIVE_PLAN.md
on the branch, and a final message: the functions owned, the agreement test's numbers, the lockstep results, every
"Decided (agent)".

## State

- 2026-12-03: lane opened by main from bc6c9a2b (branch `native-libm`, worktree `..\worktrees\native-libm`).

## Log
