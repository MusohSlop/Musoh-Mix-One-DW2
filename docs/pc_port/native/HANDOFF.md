# Handoff: the native conversion (updated 2026-12-08, main at the commit that changes this file)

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

## Where things are (2026-12-06, night)

The final audit (NATIVE_PLAN section 15) passes every line a program or a reading can check, 32- and 64-bit, five
releases, Linux and Windows (Progress, "Main, 2026-12-06 (night)"). Every step is done and every lane merged; **no
lane runs**. Main's tree: f316e21e7 and the docs and host-message commits after it. Standing5's records:
`~/dw2-baselines/native-db4edd218` (valid for f316e21e7: us and jp's 32-bit objects identical, eu/fr/de differ only
by the event camera fix, checked against these records). The audit's run folders on the guest:
`/tmp/audit-db4edd218` (32-bit half) and `/tmp/audit-f316e21e7` (64-bit half, its summary.txt); both are scratch.

After the audit, main fixed Daniel's report of the 64-bit build (launcher, menus, input delay; Progress, "Main,
2026-12-06 (late night)"); Downloads holds that build (a641a3df4) in all four folders since his word.

2026-12-07: Daniel's mods EVERY UNIT DRAWN (1afa5ef18) and NO FOG with the widescreen sky fix (eb0f4774b) are
committed and tested (Progress, "Main, 2026-12-07"); Downloads holds their build (4836be2e6) since Daniel's word. Standing5's records are now
`~/dw2-baselines/native-eb0f4774b` (FR re-recorded after a proved 0x1000 page shift; the other releases' records
are native-db4edd218's). The sky fix still needs Daniel's eye in game. Waiting on his answer: Japanese voices for the
US release. The guest's /tmp is a 16 GB RAM disk: delete finished runs.

2026-12-08: EVERY UNIT DRAWN now puts every group on the field (912 group slots, 16-bit slot numbers through
include/field_slots.h) and has 3072 display slots, and each frame packet buffer has 32 MB of its own outside digest
runs (the crash it found; NO FOG alone overflowed the PS2's 448 KB too, the build in Downloads before 2026-12-08 had that
latent bug; Downloads holds 18185f890's build since Daniel's word). Progress, "Main, 2026-12-08". Daniel: focus on the 64-bit build; the 32-bit
one stays the mod-off reference. Mod-on behaviour is judged from unlocked runs (`LOCK=0` region_run.sh): a digest
run keeps 128 display slots and the PS2 packet layout. The guest has gdb now. If the guest refuses ssh after a PC
restart: start it, then `ln -sfn ~/gf /tmp/maingf; ln -sfn ~/regions /tmp/regions`.

2026-12-09: Daniel's report of vanishing models with the mods on is fixed in port code (Progress, "Main, 2026-12-09"):
the stage's block table (1,024 a frame, silently dropping the rest) and the near cut, which NO FOG's far plane had
moved to 311+ in front of the camera (native_stage.c dw2_near_range). dw2.log now has a `timing:` line every 10 s
(platform.c timing_line); his report of a slow battle waits on his log from a crowded battle (`Downloads\Dynasty
Warriors 2\Windows\dw2.log`): on the guest both mods spend nearly all their time in the drawing thread's recording.

2026-12-10: on Daniel's "Move it to the GPU", the battle's models are skinned by the host's GPU whenever EVERY UNIT
DRAWN or NO FOG is on and fps is below 120 (Progress, "Main, 2026-12-10"; native_model.c skin_ready, render_gpu.c
g_skin, vk.c gpu_skin_draw, port/host_windows/skin.vert; `DW2_SKIN=0` turns it off). Mods off: unchanged. Whether it
is fast enough on his PC waits on his next battle log (the timing lines); Downloads holds 4405247fa's build since
Daniel's word. His answer: "Framerates are still choppy and slow" (21 a second at 160 models, from 16). That task's
own handoff is docs/pc_port/native/PERF_HANDOFF.md: the game's thread waits for the render thread every picture
(r_send_settle), so a picture costs both, and vsync rounds it to 3 refreshes. Standing5's records are now
`~/dw2-baselines/native-745d31a37` (US free and soak re-recorded after a proved page shift from the larger port code;
jp/eu/fr/de still eb0f4774b's and expected to show the same shift).

Left, all Daniel's: a hand-played battle (Downloads holds the newest build he gave his word for, 32- and 64-bit,
Windows and Linux; a later refresh needs his word again), the blur frames by eye (session scratchpad `native-blur\png\`), and any geometry, texture or
text bug he reports, traced and fixed (game code under the PC guard, verify5 in five releases) before the audit is
called done. To answer a report: reproduce it headless where it can be (region_run.sh, `DW2_SHOTS`), fix it, then
`standing5.sh check` and m64_check for the release it touches, and if the 32-bit objects change, record new
baselines (`tools/pc_port/baselines.sh SHA PREV`).

## Where things were (2026-12-03, kept for its history)

Done: Steps 1-8, 9 (Linux: main adec08c9, 620c0659; Windows: native-win), 10.1-10.3, 14.4 (a native Windows
executable per release, native-win merged a55fc1a7), the feedback blur (native-blur merged d36f7c03; frames for
Daniel's by-eye check in the session scratchpad `native-blur\png\`). Merged lanes: native-layouts, -effects, -tests,
-vu0, -memory, -stage, -vu1, -scenes, -textures, -hw, -hw2, -vu0b, -gpu, -libs, -lists, -map, -win, -blur, and the
64-bit lanes' first runs. **Main's baselines: `~/dw2-baselines/main/271856a98/{us_free,us_soak,opening}`**
(native-m64-run's second merge; newlib's maths), and standing5's records for five releases (free, soak) in
`~/dw2-baselines/native-db4edd218` (271856a98's with its outlier US soak digest replaced: Progress, "Main, 2026-12-06")
(since 2583725d the digest is reproducible run to run: NATIVE_PLAN Progress, "Main, 2026-12-03 (afternoon)"; older
baselines are kept for older trees, but never trust 620c06595's soak digest). Daniel approved Wine and the 64-bit MinGW compiler on the guest
(installed 2026-12-03). The five releases' discs are kept on the guest's disk in `~/gf/<r>/disc.bin` (since
2026-12-05; they survive a restart), linked as `/tmp/maingf` (after a guest restart: `ln -sfn ~/gf /tmp/maingf` and
`ln -sfn ~/regions /tmp/regions`). The guest is started with `local-runtime\Start-Dw2BuildGuest.ps1` (PowerShell)
when ssh refuses the connection (this PC restarted).

Running when this was written (subagents of this session, workflows; they stop when the session ends):
- **native-m64-run** (the 64-bit program runs Free Mode, the soak and the opening with its wide digest equal to the
  32-bit runs, five releases, Linux and Windows), third run since 2026-12-05: runs 1 and 2 merged cb2d72e3 and
  04f8f0d4 (US Free Mode, soak, opening headless digest-equal on every tick; EU/FR/DE Free Mode; the 64-bit
  Windows US program under wine64 equal to 64-bit Linux, 30/30 frames). Run 3: the hosted 64-bit program's crash
  in the stage draw without DW2_DIGESTHEAP (found by main's CPU measurement), its frames and speed, JP, wine64 for
  five releases, m64_check.sh all PASS, the 64-bit CPU measurement. The first session of run 3 was cut off after
  commits 14 (0684870c9, the hosted crash) and 15 (adac42204: fog, item timers, the opening's speed, jp to its
  end); run 3 was started again on 2026-12-05 for what is left (frames 30/30, wine64 five releases, m64_check
  PASS, the 64-bit CPU measurement).

**If this session was cut off (usage limit)**: the lane's subagent died with it. Its worktree keeps whatever it
committed (`git log main..native-m64-run`) and maybe uncommitted edits (`git status` there: finish or commit them
as the lane would, after its tests). Start its run again with the prompt in
`docs/pc_port/native/lanes/prompts/native-m64-run-run3.js` (a Workflow script; set SCRATCH; the same goal list: the hosted crash in draw_stage_by_link_base_main first; Progress,
"Main, 2026-12-05", has the crash's stack), telling it where its last commit left off. Stop nothing on the guest by
name; leftover guest processes of the lane are under `~/wt/native-m64-run` (`ps -eo pid,args | grep native-m64-run`).
Daniel's open points for the very end: a hand-played battle (Downloads holds the 32-bit build of 271856a9 since
2026-12-05, on his word; a later refresh needs his word again), the blur frames by eye;
and he asked (2026-12-05) that geometry, texture and text bugs get fixed: the 64-bit frames must be 30 of 30 (item 2
of the lane's run 3), and any he reports from playing are traced and fixed before the audit is called done.
Done and merged today: native-byname (three runs, last d484b2f0: section 1 item 1's port side; `packet_words.py`
and `final_audit.py port` PASS, no read rows left), native-m64-data, native-m64-types (four runs, last 9711c122), native-m64-port (b7c663dd),
native-libm (8b534069: newlib's float maths, Decided (agent)), native-initwords (b602c3d6). The guest has
`wine64`, `libsdl2-2.0-0:amd64` and `mesa-vulkan-drivers:amd64` (2026-12-03, Daniel's standing approval).

**To resume a lane**: look at its branch (`git log main..<lane>`) and its brief's State; start a new subagent with
the same prompt shape as before (work only in its worktree; its brief; the rules above; the guest rules below;
temporary files in a scratchpad subfolder of its own; hand-back = commits, State, a Progress entry, a final
message). If a lane's work looks finished, run its exit test yourself and merge it (`git merge --no-ff <lane>`,
resolve NATIVE_PLAN.md conflicts by keeping both entries), then record baselines at the merge.

Main's next items: integrating native-m64-run's third run (exit test, merge, new baselines with
`tools/pc_port/baselines.sh SHA PREV`; regenerate docs/pc_port/native/memory/pointers64.md with its
memory_report.py, as its runs did); the 64-bit half of the measurement after Step 9 (the 32-bit half done at
04f8f0d4: Progress, "Main, 2026-12-05"; the lane measures 64-bit once its program runs hosted); the 64-bit programs
in both host READMEs; then the final audit on five releases, Linux and Windows, 32- and 64-bit
(`tools/pc_port/final_audit_all.sh SHA BASE "32 64"` in a guest copy of the commit runs every program-checkable
line: builds, `final_audit.py image|run|source|port`, `packet_words.py scan`, standing5 on Linux and under Wine;
its 32-bit dry run at d484b2f0 passed every line, about five hours with the baselines before it;
Windows under Wine on the guest, and a run on Daniel's PC from Downloads, which needs his word to refresh). Done by
main this round: the 30-minute attract loop (PASS at f98bbc80: five openings, everything freed); the Windows mmap at
Windows' own places outside digest runs, the crash report without the old RAM window and on its own stack,
frame_parity.c's second check_hit_part gone, the launcher's renderer box and `renderer=` gone, host_linux.c's header
(main's commit after 9711c122). The SDK-assisted units stay outside the repository; their PC changes are
`PC_SDK_PATCH` entries (Decided (main)).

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
- The Windows programs against the Linux baselines: `WIN=DIR LIN=... BASE=~/dw2-baselines/native-<sha> GF=...
  OUT=... sh tools/pc_port/standing5.sh check "us jp eu fr de" "free soak"` after `port/host_windows/build.sh DIR
  $B/pc-<r> <r>` for each release (under Wine, xvfb, a prefix per release; about two hours for all ten). At
  93883442 with the code-range rule in win_canon: 10 passed.
- Baselines per main commit: `tools/pc_port/base_run.sh SHA` in a guest copy of that commit (check it out in
  `..\worktrees\mainbase`, sync with `guest.sh mainbase`), stored in `~/dw2-baselines/main/<sha>/<pad>/`. Current:
  **`~/dw2-baselines/main/271856a98/{us_free,us_soak,opening}`**, all three and standing5's records made by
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
