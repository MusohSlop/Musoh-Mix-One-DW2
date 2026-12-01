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

- 2026-12-01: lane opened by main. Nothing done yet.

## Log
