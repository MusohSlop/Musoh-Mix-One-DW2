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
- 2026-12-03: main b01a9873 merged (9c07ce9c). **Done; handed back.** Goals 1-4 done: the list (the same eight
  names in all five releases, Linux and Windows), the implementations, the agreement (identical bit for bit, both
  MXCSRs), the lockstep tests (Log, "Results after merging main" and "Results, the other four releases").
  Not equal tick for tick: the Windows program's digest in short windows of the opening and the soak (a game
  number hashed as a pointer, the host's canonical words; frames identical) and the opening's blur frames (not
  repeatable in either program): both main's (Log, "For main"). Next (main): merge, record new baselines.
- 2026-12-03: main f98bbc80 (native-initwords' first run) merged (7bd2c388). US again: Free Mode every one of
  15,405 ticks and 30/30 frames equal to this lane's run before that merge (28/30 against bc6c9a2b9: 2000, 5400 as
  above); Windows under Wine against Linux every one of 20,360 ticks, 30/30 frames; libm_agree.sh list OK and all
  9 functions identical under both MXCSRs.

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
- Found (the agreement test, US objects at bb5c5871): the Linux and Windows programs' results are identical for all
  9 functions under both MXCSRs (4,206,564 inputs per one-argument function, 4,429,504 pairs for powf and fmodf,
  edges included). The change to the Linux program (results that differ from what it computed before), under the
  game thread's MXCSR, where the earlier result was finite: acosf 17.8 % (none by more than 1 ulp), asinf 12.2 %
  (8.5 % by 2-3 ulp), atanf 43.4 % (4 by more than 1 ulp: denormals flushed), sinf 18.3 % and cosf 18.4 % (0.3 % and
  0.2 % by more than 1 ulp: huge arguments, newlib's float reduction), tanf 9.1 % (0.5 % by more than 1 ulp), sqrtf
  50.0 % (newlib rounds to nearest where the earlier truncated; 2,249 denormal arguments), powf 13.3 % (1.6 % by
  more than 1 ulp; old newlib's `t = x-1` for x near -1 with a huge y gives the largest float where glibc gives 0, the
  PS2's library too), fmodf 0.7 % (denormal results flushed to zero by the edge rule's comparisons under DAZ). Under
  the C runtime's MXCSR (round to nearest): acosf 2.3 % and atanf 2.5 % (none by more than 1 ulp), asinf 11.8 %
  (8.2 % by 2-3 ulp), sinf 8.1 %, cosf 8.1 % and tanf 3.5 % (0.1-0.3 % by more than 1 ulp), powf 10.7 %, sqrtf and
  fmodf 0. The rest of each count is the finite
  edges where the library gave NaN or infinity. Windows before (MinGW's sinf/cosf = (float)sin(double) of msvcrt's
  x87 code) differed more: sinf 52 % under the game's MXCSR, wrong by up to the whole range for huge arguments.
- Found: **which function changes the US Free Mode run: tanf alone.** A scratch build whose mathfix.c takes the earlier
  implementation per function from `DW2_LIBM_OLD=mask` (one program, one layout): all old = the baseline's frames;
  new sinf+cosf, atanf, powf+fmodf, or acosf alone change nothing in 9,000-12,000 ticks; new tanf alone gives
  exactly the full change (frames 2000 and 5400, digest ticks 8086-8235). tanf is SetView's (the view's projection)
  among others: a last-bit change of the projection moves edges by a pixel.
- Found: **the digest's long stretches against main's baseline are pointer moves, not the game.** The port's added
  code moves the image's data by 64 bytes, and the digest hashes a pointer into the image's data as its offset in
  the image (heap.c dw2_canon_word), so every such pointer (group_info's 102 entries x 5 words, one word per
  unit_group entry) hashes differently from the first tick it is set (US Free Mode: tick 2555). Dumps
  (DW2_DIGESTDUMP) of the branch point's build and this lane's at ticks 3000 and 11000: 510 and 536 words differ,
  every one by -0x40 (canonical 0x00267d40 -> 0x00267d00 ...). With the layout the same (the scratch build, earlier
  maths against this lane's maths), the state differs only at ticks 8086-8235 of Free Mode: unit_group[7]'s matrix
  and position at 8100 (17 words: 0.983181 -> 0.983574, x 70522.9 -> 70520.9), equal again from 8236.
- Found (for main): **the opening's frames 2700 and 2800 (the feedback blur, scene 06) are not repeatable run to run.**
  Two runs of one Linux build: digest equal on all 11,637 common ticks, frame 2700 differs in 169 pixels by 1,
  frame 2800 in 865 pixels by up to 2. The same frames differ against main's baseline (2,303 and 690 pixels) and
  between the Windows program under Wine and the Linux one (32 and 11,113 pixels, by 1-2), with the digest equal:
  the differences there are this, not the maths (and probably what native-win saw before its merge, Log of
  lanes/native-win.md). The rest of the opening's 55 frames are identical in every pair.
- Found (test harness): the Windows runs need `LINUXPROG` (or `OUT`) set for win_ab.sh, or the Windows program hashes
  without DW2_DIGESTMAP (its own canonical words, "without DW2_DIGESTMAP" in its dw2.log) and its digest differs
  from the Linux one wherever a pointer is hashed. A first queue of runs after merging main lacked it; those Windows
  runs were repeated.
- **Results after merging main b01a9873** (US; Linux lockstep on the guest; "base" = this tree with main's
  mathfix.c and no newlib_libm.c, i.e. main's program; "earlier maths" = the scratch build with every function the
  earlier one, `DW2_LIBM_OLD=0x1ff`, which has this lane's layout):
  - base against `~/dw2-baselines/main/bc6c9a2b9`: Free Mode all 11,789 ticks equal and 30/30 frames; opening all
    12,095 ticks equal, 53/55 frames (2700, 2800: the blur's run-to-run differences); soak all 29,330 ticks equal
    and 30/30 frames. So main's baselines still hold for b01a9873.
  - Free Mode, this lane against base: digest differs from tick 2555 to the end (15,393 compared) = pointer moves
    (dump at 6000: 529 words, every one -0x40), except ticks 8086-8235 where the game differs (against the earlier
    maths with the same layout: only those 150 ticks differ, all 15,405 others equal); frames 28 of 30 identical:
    2000 (3 pixels by 1), 5400 (4,268 pixels, largest 117: edges moved by a pixel all over the picture, tanf's
    projection; identical to the eye).
  - Opening, this lane against base: digest from tick 5573 = pointer moves (dump at 7000: 533 words, every one
    -0x40); against the earlier maths with the same layout every one of 15,252 ticks equal: **the maths change
    nothing in the opening**; frames 53 of 55 (2700, 2800: the blur, as between two runs of one program).
  - Soak, this lane against base: digest from tick 1657 to the end (30,917 compared) = pointer moves (dump at
    16100: 538 words, every one -0x40); frames 23 of 30 identical: 1000 (7 pixels by 1), 4800 (2,264 pixels,
    largest 160), 5000 (2,720, 203), 5200 (3,798, 138), 5400 (6,475, 93), 5800 (294, 87), 6000 (395, 40): the
    same kind of one-pixel moves of edges (identical to the eye; PNGs below). Against the earlier maths with the
    same layout: the game differs only at ticks 26386-26389 (4 of 30,942), the frames as against base; the earlier
    maths against base: 30/30 frames.
  - Soak, the Windows program under Wine against the Linux one (both this lane's): 30/30 frames identical; digest
    equal but for windows 15477-15713, 15721-15957, 15965-16206, 16209-16395, 16453-16639, 16941-16974,
    23325-23341 (31,488 compared). Dumps at 16100: **one word** differs, group_info+0xc60, 0x60010200 in the Linux
    program, 0x131d4220 in the Windows one: a game number that lies inside the Windows image (preferred base
    0x60000000) and was hashed as a code pointer. Not the maths (for main below).
  - Free Mode, Windows against Linux: every one of 15,405 ticks equal, 30/30 frames. Opening, Windows against
    Linux: 53/55 frames (2700, 2800: the blur); digest equal to tick 16882, then 16883-18123 and 22495-23402
    differ (23,402 compared): dumps at 17000, three words of group_info (+0xbc0, +0xc10, +0xc60), 0x600101xx /
    0x600102xx hashed by the Windows program as code pointers, the soak's case. Two Linux runs of the opening: all
    17,856 common ticks equal.
  - Frames for Daniel (PNG, main's program / this lane's / the difference, white where it differs; session
    scratchpad `native-libm\png\`): `free_main_5400.png`, `free_libm_5400.png`, `free_diff_5400.png` (and 2000),
    `soak_{main,libm,diff}_{1000,4800,5000,5200,5400,5800,6000}.png`. Each is the same picture with edges one
    pixel apart (largest channel difference at an edge: 203); nothing appears, vanishes or moves visibly.
  - libm_agree.sh on the merged US objects: list OK (Linux and Windows); all 9 functions identical on both
    programs under 0xffc0 and 0x1f80 (the counts against before as at bb5c5871).
- **Results, the other four releases** (after the merge; `standing5.sh check "jp eu fr de" free` against
  `~/dw2-baselines/native-bc6c9a2b9`, and the scratch build with the earlier maths and this lane's layout run the
  same way): the list of every release is the same eight names, list OK. standing5: 0 passed, 4 failed, no float
  trap, no crash; the scratch build with the earlier maths gives 30 of 30 frames equal to standing5's for all four.
  Against it (same layout):
  - JP: digest equal on all 9,115 ticks; frames 29/30 (5600: 14 pixels by 1). (standing5's digest stretch, 4,163
    ticks, is the pointer move.)
  - EU and FR: the game differs from tick 7263 to the end of the run (9,104 / 9,011 compared); frames 25/30: 1800 (10
    pixels by 1), 5400 (about 5,260 pixels, largest 114), 5600 (about 6,980, 198), 5800 (8,014, 198), 6000 (about
    7,770, 198), one-pixel edge moves as in the US frames (`eu_{main,libm,diff}_5800.png`: identical to the eye).
  - DE: the same five frames with the same counts; digest differs from 2552, a pointer move in this pair (dumps at
    5000: 510 words of group_info, one raw delta) and the game from about 7263 as EU/FR (dump at 8000: 6,755 words,
    unit_group and maindata values).
- For main: (1) the opening's blur frames 2700/2800 are not repeatable run to run (above); (2) the Windows program
  hashes game numbers 0x600xxxxx (group_info +0xbc0, +0xc10, +0xc60 in the opening and the soak) as code pointers
  because its preferred image base is 0x60000000: its digest then differs from the Linux one in windows although
  the dumps agree; a base elsewhere (or excluding such words) would fix it; (3) the digest's data pointers are
  offsets in the image, so any change to the port's size moves them (every lane adding port code will see the
  long stretches of pointer moves); new baselines at the merge of this lane are needed anyway (the maths change
  the US Free Mode at ticks 8086-8235, the soak at 26386-26389, EU/FR/DE from 7263, and frames everywhere by a
  pixel at edges).
