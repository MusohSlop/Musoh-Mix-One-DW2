# Lane native-tests: five-release tests, then Step 8 and Step 10.3

Read first: docs/pc_port/native/lanes/README.md, NATIVE_PLAN.md sections 12 (Step 8), 14.3 (Step 10.3) and 15
(verification).

## Goal

1. **Pad scripts to a battle on every release.** `tools/pc_port/pads/us_free.txt` reaches a Free Mode battle on the
   US disc; with movies off (`DW2_NOMOVIE=1`) it also reaches one on the European, French and German discs, but
   stops at the briefing in the Japanese release. Write `pads/<region>_free.txt` and `pads/<region>_soak.txt`
   (a 10-minute battle) for jp, eu, fr, de, each reaching the battle under lockstep (`DW2_LOCKSTEP=1
   DW2_FIXED_SEED=1`) and without it. A pad script is `tick:buttons` pairs, `-` releasing (see the US ones and
   `DW2_PAD` in port/src/platform.c). Check by screenshots (`DW2_TICKSHOTS`) and by the log's `native stage` lines.
2. **The standing tests on five releases** (NATIVE_PLAN section 15): a script that runs, per release, the lockstep
   Free Mode run (frames and digest against a recorded baseline of main), the soak battle, the attract loop with
   movies, and the float-trap survey (`DW2_FPESITES`), and reports pass or fail per release. Record baselines of
   main's current build. Run it whenever main asks, and on each lane branch before integration.
3. **Step 8, the rest of sound**: decoding each sample to PCM at load with its loop points, bank handles in
   `045_msnd` under the PC switch instead of IOP/SPU addresses, the fixed set-up instead of `kesSndSdProcBatch`
   register batches, mixer calls for `kesSndProcessBatch` words, voice status from the mixer. Exit test: NATIVE_PLAN
   Step 8 (a `DW2_WAV` capture of the lockstep run equal to the baseline: same events at the same sample positions,
   residual rounding only; no beep after a sound).
4. **Step 10.3, prototypes**: the link's `abi_report.json` (in a build's `--out` directory) lists about 190 calls
   whose caller and definition disagree. Correct each declaration under the PC guard so both sides agree, a unit at
   a time, until the report is empty; then remove the shims and `port/src/passthrough.c`. Exit: the report is
   empty on all five releases, the tick digest unchanged.

## Files

May edit: `tools/pc_port/pads/**`, new test scripts under `tools/pc_port/`, `port/src/audio.c`,
`port/src/passthrough.c`, `tools/pc_port/abi_shims.py`, `port/src/platform.c` (pad and sound hunks only), game
units under the PC guard (`045_msnd` and the declarations the ABI report names). Must not edit: `port/src/gs.c`,
`gs_gpu.h`, `render.c`, `render_pk.c`, `dmac.c`, `vu.c`, `native_*.c`, `port/include/dw2_render.h`.

## Exit test

Items 1 and 2 done and their results in this file; Step 8's and Step 10.3's exit tests as above.

## Hand-back

Commits on `native-tests` (pads and test scripts first, so main can merge them early), this file's State section
updated, a final message to main with the per-release results and anything that failed.

## State

- 2026-12-02. Commits: pads 6354d9cc, 5e799219; 10.3 5af63fb8; step 8 819ee333; stage-clear hang and
  sceVu0Normalize e1e34171; scripts and brief 5e7936c8 and later.
- Item 1 (pads): `pads/<r>_free.txt`, `<r>_soak.txt` for all five. Lockstep checked by frames for US, EU, FR, DE.
  JP (`jp_free` = us_free: the JP title confirms with circle) reached the battle once, then died with "vulkan: more
  than 4096 textures" (**main bug**, PutKanji's LoadImage read late; main's fix pending): re-check JP after it.
  Not checked: real time (the EU real-time battle died the same way; main's lockstep and model fixes pending).
- Item 2 (standing tests): `tools/pc_port/standing5.sh record|check [regions] [free soak attract]`. Baselines
  in the guest's `~/dw2-baselines/native-tests/<r>` (README there): free us/eu/de from the branch base 3cf39e16,
  soak us from 3cf39e16, soak eu/de from e1e34171 (the base hangs after the won battle), fr from this branch.
  Not recorded: JP (texture crash), attract (real time, 21 min under the lock per release). Float survey: no trap
  in US free/soak, DE/EU free/soak (after e1e34171). Caveat: two lockstep runs of one build differed around
  character select on the busy guest (before main's lockstep fixes e7af6b18, d0630e6d); re-record after merging.
- Item 3 (step 8): PCM once per sample, bank handles from LoadBankData, no register batches, status from the
  mixer (it was already). Capture equal to the base's sample for sample through 21.5 s with DW2_SNDQUIRK=1 (the
  old block-boundary sample); later both differ by event timing like two base runs do. Not done: 045_msnd calling
  mixer functions directly instead of the batch words (the plan's "later"); a listening check.
- Item 4 (10.3): done. abi_report.json empty on all five; pc_link stops on a disagreement; passthrough.c gone.
  The narrow-return wrappers stay (vtable and pointer calls).
- Guest rules (main, 2026-12-01): the lock only for real-time runs; at most two heavy processes of this lane.

## Log

- Decided (agent): lane runs use the shared PS2 link evidence `/tmp/regions/link-<r>` (main's) when present, because
  a lane's own `link_build.py --data` run per release takes the guest's lock for minutes and gives the same objects.
- Decided (agent): 10.3 fixes say the definition's prototype in the caller and keep what the EE passed with a macro
  under the guard: reordered arguments (`#define f(a, b, x) (f)(x, a, b)`), the caller's narrow type kept by a cast
  where the caller declared a narrower integer than the definition (the EE caller truncated before passing), and an
  argument the caller did not pass given as the shim gave it (the calling function's own, or 0). Where most callers
  agree and the definition is the odd one (set_sheet_obj, set_situation_data, load_tim_to_adr, load_tim2_to_adr,
  load_color_to_adr), the definition changes instead, because the SDK-assisted units that call it cannot be edited.
- Decided (agent): `abi_shims.object_sigs` counts every signature of a C++ object as prototyped, because C++ has no
  unprototyped declarations and its DWARF just has no DW_AT_prototyped (pc_link already skipped C++ in the short-call
  check for this reason); the 58 "unprototyped" entries of C++ callers were false.
- Found (2026-12-01): two lockstep runs of the same build on the busy guest are not tick-identical: around
  character select (ticks ~2140-2160 and ~2500-2555 of us_free) 20-35 ticks differ, and once a run of the base
  build diverged for good at tick 5225. The load on the guest moves them (a wait loop that gets its vertical blank
  after a quarter of a second?). A digest comparison has to be read against two runs of the base.
- Found: the tick digest hashes a word in [heap start, heap top) as its offset, so a build whose program ends on
  another page hashes equal non-pointer words in between differently (a build with 13 KB more port data diverged
  "for good" at tick 5039 while the dumped state was equal after normalising the pointers). Decided (agent): port
  tables of this lane live outside the game's memory (dw2_big_alloc), so `_end` stays on the base's page.
- Found: the mixer before Step 8 interpolated the first sample of every 28-sample ADPCM block from the block
  before's second-to-last sample (it kept pcm[27] of pcm[1..28]): a one-sample step every 28 samples.
  DW2_SNDQUIRK=1 plays it that way again for comparing captures.
- Found and fixed (2026-12-02): the PAL soaks (EU, DE; FR the same data) hung at the stage-clear screen after the
  Yellow Turban battle was won (tick ~27780): KPuts' word wrap went round for ever on "Kampfmoral" (DE) in a window
  0 wide. Port-side, not on a PS2: stgclear0_init chose the width of a cl0_mj_xy row (9 shorts in the European
  data, 8 in the US) by `DW2_PAL`, which the PC build leaves 0 for every release (US timing), so the fourth
  heading read the row before's size as its position and a width of 0. Under the PC guard the European row width
  (and STG0_MOJI_ARG) follow DW2_REGION now; stgclear1_init's name-list y (156, the 512-line picture) likewise.
  Other `#if DW2_PAL` blocks that are about layout rather than time may have the same fault (121 files use it):
  not audited.
- Fixed: sceVu0Normalize (port/src/vu0lib.c) squared and multiplied in float and trapped once in the DE soak; it
  now computes in double and clamps (VM/VA), as the other functions there.
- Audit of region conditionals (2026-12-02; main asked). The PC build sets DW2_PAL 0 for every release (US
  timing, region.h), so a `#if DW2_PAL` block is right on the PC only if it is about time, and a
  `#if DW2_REGION >= DW2_REGION_EU` block only if it is about the release's content (text, data shapes, the
  512-line picture).
  * `#if DW2_PAL` (121 files): frame counts (FR(), HZ(), *_TIME, *_LIFE, timers 200/240, 1000/1200), per-frame
    speeds and steps (PAL_SCALE, TURN_STEP, BOW_STEP, CHARGE_RISE, particle gravity, the character speeds in
    data_only_chardata), motion rates (init_motion_table scale 1.2), the opening's 50 steps: time, stay off. Code
    shape only (set_motion_effect's arrow in pos[0], check_move's sincos order): same behaviour, either is fine.
    gMaxDispUnitGame (24 PAL, 20 US units drawn): gameplay, the US value stands (US logic on every disc).
    Layout (wrong on the PC, fixed e1e34171): stgclear0_init's cl0_mj_xy row width and heading flag,
    stgclear1_init's name-list y.
  * `#if DW2_REGION >= DW2_REGION_EU` (about 2000 blocks; screened for time): mostly the 512-line picture
    (menu rows, KPuts y, fades, ending credits, movie frame), text and data shapes: right. About time (wrong on
    the PC): 066_gameflow.h GAMEFLOW_FPS 50 (play time 6/5 too long; fixed: 60 under the PC guard). Looked at after:
    053_ending StillControl already splits it (schedule by DW2_PAL, screen height by DW2_REGION): right.
    048_event _SetEvScheduler.c:823 converts the release's camera keys (its file, in 50ths) by DW2_REGION and
    steps by DW2_PAL: right. 010_motion interpolate_motion's European body clamps the step to the frames left;
    with the US step of 1.0 it can change only the last interpolation step of a blend. Decided (agent): left as the
    release's code, because it matches that release's binary and the difference is one step of a pose blend.
- FR baselines (2026-12-02, this branch's build): free recorded (no trap); soak to tick 42158, but the float survey
  caught three sites, once each: SetView (004_view/SetView.c:70) and the SDK unit setScreenClipMatrix
  (screen_projection_corrected.c:8, 9): the 10.1 sites of the European releases seen once more in France; not
  fixed here. The FR free baseline file did not land (the guest's root disk was full at the time); re-record.
