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

- 2026-12-01: lane opened by main.
- Item 1 (pads), done but for JP and real time: `tools/pc_port/pads/<r>_free.txt` and `<r>_soak.txt` for all five
  (committed 6354d9cc, 5e799219). Lockstep (DW2_FIXED_SEED=1) checked by frames: EU, FR, DE free reach Hu Lao Gate
  (~5300) and fight on; the PAL soaks (= us_soak) reach the Yellow Turban battle (~3900). JP: `jp_free` = us_free
  (the JP title confirms with circle; it reached the battle at ~6200 once), but the JP program dies with "vulkan:
  more than 4096 textures" depending on timing (**known main bug**, main is fixing it: model natives read the unit
  slot late); re-check JP and the real-time runs (same death in an EU real-time battle) after main's fix.
  `tools/pc_port/region_run.sh` runs one release (lockstep or real time, STOP=N, frames by tick, own run folder).
- Item 2: `tools/pc_port/standing5.sh` written (free + float-trap survey, soak, attract), not yet run; baselines
  not yet recorded.
- Item 4 (10.3): declarations corrected under the PC guard (main, legacy, game_cpp units; sdk units through
  `pc_syntax.PC_SDK_PATCH`); `abi_shims` counts C++ as prototyped and classes with a copy constructor or destructor
  as passed by reference. The report was empty on all five releases with two units failing to compile (fixed,
  relinking). verify5: every edited unit matches in all five (the legacy failed claims, US 8 and PAL 10, are the
  same at the base). Next: digest unchanged, then delete passthrough.c and the shim generation.
- Item 3 (Step 8): written, not yet tested: PCM decoded once per sample (pcm_sample), bank handles from
  045_msnd LoadBankData (dw2_snd_bank_load/bind), no register batches (dw2_snd_master_volume from slot_C11,
  InitSnd's list left out). Test: `DW2_WAV` of the base and new US lockstep runs, `tools/pc_port/wav_compare.py`.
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
