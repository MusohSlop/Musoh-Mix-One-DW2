# Handoff: the native conversion (updated 2026-12-03, main at the commit that changes this file)

A fresh session continues from this file, NATIVE_PLAN.md's Progress (top of section "Progress"), AGENTS.md's last
section and docs/pc_port/native/lanes/. Read them in that order.

## The task and Daniel's standing instructions

- Work on the native conversion on your own, without waiting for Daniel, until NATIVE_PLAN.md section 15's final
  audit passes. His decisions in section 16 stand: pixel-identical, no software renderer, bit-identical VU0 maths,
  keep the reverb, 64-bit with Step 9, leave the C++ object model. Make every other call yourself and record it in
  Progress as "Decided (agent): ..." with the reason. Stop only for something that cannot be undone and could go
  either way, or that would change gameplay or the look against his decisions: add a line at the top of Progress
  starting "**Waiting on Daniel:**" and carry on with something else. Never sit idle.
- Never push. Never delete the tags `clean-decomp-2026-11-29`, `pre-native-2026-11-30`, `last-packet-renderer`.
  Never commit game data or output derived from it (frames, dumps, disc bytes). No attribution trailers or model
  names in commits or files. Local commits only.
- Game sources change only under `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1`, and every edited unit still
  matches the PS2 in five releases (`tools/pc_port/verify5.sh`, on the guest).
- Parallel work runs as lanes (subagents) in `..\worktrees\<lane>` on branch `<lane>`, with a brief at
  docs/pc_port/native/lanes/<lane>.md (Goal, Files it owns, Hand-back, State, Log); ownership is recorded in
  AGENTS.md; main integrates after each lane's exit test. Commit each finished change with its test results;
  keep Progress current (done, lanes, next items); log stuck items and move on; write a handoff before limits.
- Windows Defender removes/blocks `dw2.exe` outside the Downloads folder Daniel excluded: build the Windows host,
  do not run it there, never work around Defender (no renames, repacks, exclusions), never change security
  settings; report it. Refreshing `Downloads` (and `pc-windows`) needs Daniel's word each time. Do not inject
  keystrokes into the desktop. The docs call the user Daniel; keep his details private.
- Measure CPU per thread after Step 6 and after Step 9 (on the guest: real-time runs under the lock; on Daniel's
  PC `run_profile.ps1` if he runs it).

## Where things are (2026-12-03)

Done: Steps 1-8, 9 (Linux: main adec08c9, 620c0659; Windows: native-win), 10.1-10.3, 14.4 (a native Windows
executable per release, native-win merged a55fc1a7), the feedback blur (native-blur merged d36f7c03; frames for
Daniel's by-eye check in the session scratchpad `native-blur\png\`). Merged lanes: native-layouts, -effects, -tests,
-vu0, -memory, -stage, -vu1, -scenes, -textures, -hw, -hw2, -vu0b, -gpu, -libs, -lists, -map, -win, -blur, and the
64-bit lanes' first runs. **Main's baselines: `~/dw2-baselines/main/bc6c9a2b9/{us_free,us_soak,opening}`**, and
standing5's records for five releases (free, soak) in `~/dw2-baselines/native-bc6c9a2b9` (since 2583725d the digest
is reproducible run to run: NATIVE_PLAN Progress, "Main, 2026-12-03 (afternoon)"; older baselines are kept for older
trees, but never trust 620c06595's soak digest). Daniel approved Wine and the 64-bit MinGW compiler on the guest
(installed 2026-12-03). The other four releases' discs are on the guest in `/tmp/maingf/<r>/disc.bin` (main's;
they vanish when the guest restarts: copy them again from `pc-windows\gamefiles\<r>\disc.bin`).

Running when this was written (subagents of this session, workflows; they stop when the session ends):
- **native-initwords**, second run (first merged at 737290f9: census 363 -> 0 outside the exceptions, 102 words
  still read on the PC listed with their readers in docs/pc_port/native/memory/packetwords.md for main's port-side
  step): the census's two gaps a review found (GIF tags written as 32-bit words; whole-file exceptions).
- **native-m64-types**, fourth run from ee79a9f5 (64-bit, game side: three views a review found missed, the list
  objects sharing Sheet's node, the other C types, the casts' rest; run 3 merged at 81e34a85).
  native-m64-data is done (second run merged 0b1a0149; native-m64-types' second run merged f7abc34d).
- **native-m64-port** (from 478f74ce: the `-m64` switch, the link's x86-64 checks, port/src for 64-bit, a digest
  that compares a 64-bit run with the 32-bit baselines; owns port/ and the build tools for its run).
- **native-libm** (from 478f74ce: the game's float maths as the port's own, newlib's, so Linux and Windows agree bit
  for bit).

**To resume a lane**: look at its branch (`git log main..<lane>`) and its brief's State; start a new subagent with
the same prompt shape as before (work only in its worktree; its brief; the rules above; the guest rules below;
temporary files in a scratchpad subfolder of its own; hand-back = commits, State, a Progress entry, a final
message). If a lane's work looks finished, run its exit test yourself and merge it (`git merge --no-ff <lane>`,
resolve NATIVE_PLAN.md conflicts by keeping both entries), then record baselines at the merge.

Main's next items: integrating the running lanes (exit test, merge, new baselines); once native-m64-port hands port/
back, the port items NATIVE_PLAN Progress "Main, 2026-12-03 (evening)" lists (section 1 item 1's port side: the
natives write draws instead of GIF data for `gif_scan`, `env_mark` without VIF codes; the Windows mmap at random
places; the crash report's old RAM window; frame_parity.c's second check_hit_part); the final audit's checks:
`tools/pc_port/final_audit.py image|run|source` (and native-initwords' packet_words.py for item 1); the 30-minute attract loop
(heap where it started; standing5's attract test, under the lock); the measurement after Step 9 (CPU per thread,
`tools/pc_port/cpu_threads.sh`, real time under the lock, on a quiet guest); the docs and settings items of the
final audit (BUILD_PLAN.md and effects/README.md row 5 done at dc147cfd; left, all in port/, after lane
native-m64-port hands port/ back: host_linux.c's header names `dw2host.dll`; `native=` / `DW2_NATIVE`
(`dw2_native_on` in native_model.c and native_stage.c, host_linux.c's `ini_get("native")`) still switches families
whose packet path is gone since Step 6: make them always on and drop the setting; the launcher's renderer box has
one entry and `settings.c` writes `renderer=vulkan`, which nothing reads: drop both; then re-read the two host
READMEs against the program); then the final audit on
five releases, Linux and Windows, 32- and 64-bit (Windows under Wine on the guest, and a run on Daniel's PC from
Downloads if he does it). Four SDK-assisted units compile from `artifacts/sdk_assisted` outside the repository
(native-m64-types' hand-back: shift_same_lifetimes.c, set_damage_effects.c, player_move_pointer.c,
battle_archer_direct.c); their views still pad over pointers: bring them into the repository or type them there.

## Tools

- The Linux build guest (QEMU VM on this PC): ssh port 22647, user dw2, key and known_hosts in
  `F:\Claude Decomps\DW2\local-runtime\` (`dw2-vm-ssh`, `known_hosts`; copy them to a path without spaces, ssh
  splits paths). 14 cores, 31 GB, 63 GB disk, /tmp tmpfs 16 GB. If it was restarted: `ln -sfn ~/regions /tmp/regions`.
- `sh tools/pc_port/guest.sh NAME 'CMD'`: copies the checkout it lives in to `~/wt/NAME` and runs CMD there with
  `OUT=/tmp/NAME`. Main's own copies: use names like `main...`; `~/wt/mainbase` is for baselines.
- Build: `python3 tools/pc_port/pc_link.py --out $OUT/pc-us --evidence /tmp/regions/link-us --region us --jobs 6`
  then `sh port/host_linux/build.sh $OUT/lin $OUT/pc-us us` (Windows host: `port/host_windows/build.sh $OUT/win
  $OUT/pc-us us`). Watch for "1 failed" in pc_link's output: it links the old object of a unit that failed.
- Lockstep A/B: `LIN=... AB=... PAD=tools/pc_port/pads/us_free.txt sh tools/pc_port/tick_ab.sh TAG SECS "ENV"`
  (us_soak.txt 700 s; the opening: `PAD=/dev/null TICKS=tools/pc_port/pads/opening_ticks.txt`, 420 s, run alone);
  then `digest_compare.py A/digest.txt B/digest.txt` and `shot_compare.py A B`. Other releases: region_run.sh,
  standing5.sh, pads/<r>_free.txt. A digest that differs only by pointer moves: `DW2_DIGESTDUMP=N` in both runs and
  compare the dumps (every differing word off by the same amount).
- Baselines per main commit: `tools/pc_port/base_run.sh SHA` in a guest copy of that commit (check it out in
  `..\worktrees\mainbase`, sync with `guest.sh mainbase`), stored in `~/dw2-baselines/main/<sha>/<pad>/`. Current:
  **`~/dw2-baselines/main/bc6c9a2b9/{us_free,us_soak,opening}`**, all three and standing5's records made by
  `tools/pc_port/baselines.sh SHA` (builds five releases, runs the three side by side, `standing5.sh record`).
- Only real-time runs take the guest's lock (`flock /tmp/dw2-vm.lock`); lockstep runs and builds do not. At most
  two heavy processes per lane. Lanes stop their guest processes and delete bulky files before handing back.
- No Python on Windows: run Python on the guest. Use the Edit tool for source edits (sed with `\n` in a replacement
  mangles backslashes in Git Bash; some files are CRLF).
- Real-time diagnostics: `DW2_LATELOG=1` (vertical blanks run late), `DW2_PROFILE=1`, `DW2_WATCHDOG=N`,
  `DW2_BACKTRACE_AT`, `DW2_PEEK`, `DW2_POKE`, `DW2_D2CHECK=1` (draw2d recordings against the packets, until
  native-lists removes it).

## Audit symbols (US `nm`, the final audit's patterns)

None at 620c0659 (`dw2_ps2mem_*` went with ps2mem.c).
