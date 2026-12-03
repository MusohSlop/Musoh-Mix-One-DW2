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
- 2026-12-03: the port owns the maths: `port/src/newlib_libm.c` (newlib's float functions, the text of the PS2's own
  units 260-285) and `mathfix.c` (the public names with the finite edges). The list (US): acosf asinf atanf fmodf
  powf sinf sqrtf tanf, the same in the Linux and Windows objects; owned also cosf and sincosf. Test tool
  `tools/pc_port/libm_agree.sh` (+ `libm_agree.c`). US results in the Log ("Results").

## Log

- Decided (agent): **the implementations are the matched text of the PS2's own newlib units** (`src/library/260_sf_atan`
  ... `285_sf_copysign`: sf_sin, sf_tan, sf_atan, ef_acos, ef_asin, ef_fmod, ef_pow, ef_sqrt, ef_rem_pio2, kf_sin,
  kf_cos, kf_tan, kf_rem_pio2, sf_floor, sf_scalbn, sf_copysign, sf_fabs), which is newlib's text (Sun's notice and
  Cygnus's conversion line kept), copied into `port/src/newlib_libm.c` under the port's names (`dw2_nl_*`, the helpers
  static), each original file's constants inside its function. Changes: ef_fmod's and ef_sqrt's `ee_div_s` (the EE
  division macro the matching needed) is newlib's plain `/`; fabsf, floorf, scalbnf and copysignf are the file's own
  static copies (`nl_*`: GCC would treat those names as its built-ins); cosf is newlib's sf_cos.c (the PS2 program has
  no cosf). The library units themselves are not compiled for the PC (`PC_LIBRARY_TUS` is empty, and their wrappers
  return NaN through matherr/errno), so a copy in port/src was the way that keeps game sources and pc_link untouched.
- Decided (agent): **the functions owned are the ones the objects use**: `nm -u` of every object of the US link
  against glibc's libm gives acosf asinf atanf fmodf powf sinf sqrtf tanf (the game; port/src calls only sqrtf), and
  win_undef.txt the same eight. No double function is used by the game or the port (mathfix.c's own acos, asin,
  atan2, tan, log and sqrt calls went with it), so no fdlibm double code is needed. Owned besides: cosf, and sincosf
  (GCC turns a sinf and a cosf of one argument into one sincosf call where the C library has it, glibc: it would
  otherwise reach glibc on Linux only). **mathfix.c's atan2f and logf are dropped**: no object uses them, and newlib's
  ef_atan2.c / ef_log.c are not among the PS2's units (their text would come from elsewhere). `libm_agree.sh` checks
  the list for any release: a maths name of glibc's libm used by an object (or left to MinGW in win_undef.txt) that
  the port does not define fails it.
- Decided (agent): **finite edges for every owned function** (the brief: mathfix.c's PS2 edge behaviour stays, no NaN
  or infinity out): acosf/asinf clamp to [-1, 1] (NaN as 0), sqrtf reads |x|, a NaN argument of a one-argument
  function counts as 0, and every result passes mathfix.c's rule (NaN -> 0, beyond the float range -> the largest
  float with its sign): powf's overflow, 0**negative, negative**non-integer; fmodf(x, 0). (The PS2's own wrappers,
  _LIB_VERSION = _XOPEN_ in its s_lib_ver.c, return 0 for acosf/asinf out of the domain and NaN bit patterns
  elsewhere; mathfix.c's rule was kept as the brief says.)
- Decided (agent): **no link-order hunks**: the port's objects already come before libstdc++ and `-lm` in the Linux
  link (pc_link.py, host_linux/build.sh), and on Windows a name the port defines is not in win_undef.txt, so
  build.sh never aliases it to MinGW's. Checked: the Linux program's `nm -u` has no maths name left and its acosf
  etc. are its own (`t`); the Windows win_undef.txt has none of the eight.
- Decided (agent): **a compile guard** in newlib_libm.c: `#error` under fast-math, FMA (`__FMA__`, `__FMA4__`) or
  `__FLT_EVAL_METHOD__ != 0` (x87): the agreement holds only for SSE arithmetic rounded per operation. Both files
  compile for x86-64 (gcc -m64, x86_64-w64-mingw32) too.
- Found: GCC folds newlib's rounding-direction test in sqrtf (`one-tiny >= one`, `one+tiny > one`) at compile time as
  round-to-nearest, so the port's sqrtf rounds to nearest under the game thread's MXCSR (round toward zero), where the
  earlier mathfix.c (glibc's double sqrt, rounded to float) truncated. The PS2's own `__ieee754_sqrtf` is the same:
  its code (US 0x310ab8) has no add.s/sub.s of those constants, GCC 2.9 folded them too. Only negative arguments reach
  sqrtf in the game (GCC compiles sqrtf to sqrtss and calls the function only for a NaN result).
- Decided (agent): **the agreement test links the programs' own port objects** (`PC_LINK_DIR/port/*.o` for Linux,
  `PC_LINK_DIR/obj_win/port/*.o` for Windows) with a driver (`libm_agree.c`, which reaches them by their assembler
  names and the C library's through dlsym on Linux), runs it natively and under Wine in a prefix of its own, under
  the game thread's MXCSR (0xffc0: round toward zero, FTZ, DAZ) and the C runtime's (0x1f80), and compares a hash of
  all results per function; the counts against glibc / msvcrt and against the program before are printed beside.
