# Handoff: the native conversion (written 2026-12-02, main at the commit that adds this file)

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

## Where things are (2026-12-02)

Done: Steps 1, 2, 4, 5, 7 (VU0 interpreter deleted), 8 (sound; the command words stay, decided), 10.1, 10.2 (the
vertical blank run by the game's own waits, no timer signal), 10.3, and Step 6 but its last part. Merged lanes:
native-layouts, -effects, -tests, -vu0, -memory, -stage, -vu1, -scenes, -textures, -hw, -hw2, -vu0b, -gpu, -libs.

**native-lists is merged (e33f1882)**: no packet in the frame's lists, the opening records through draw2d, the
packet libraries and `iop_modules` out of the link; `nm` finds none of the audit's patterns but `dw2_ps2mem_*`.
Its digests differ from the 68b20760 baselines only by the static data's -0x1040 move (proved by dumps): **main's baselines at e33f1882 are
recorded (frames identical to 68b20760's): compare against those.** Left from it (small, main's or a later
lane's): `gif_scan` for the VU programs' kicks (`dw2_native_draw`: each translated program emits draws itself),
about 45 init functions' and per-frame builders' leftover packet words (list in its brief's Log; some tags are
still read), platform.c's `sceSif*` stubs perhaps without a caller. Step 6's measurement is in its Log (CPU no
worse). The Step 6 exit is met but for those.

Running when this was written (a subagent of the old session; it stops when the session ends):
- **native-map** (`..\worktrees\native-map`, brief native-map.md): Step 9 items 1-7, 32-bit. Had committed 9.1
  (register/VU pages unmapped), 9.2/9.3 (scratchpad, mirrors unmapped, cache calls deleted), 9.4 (locals zeroed,
  game thread on the host stack, --wrap=main gone). Left: heap arena, link without fixed addresses + the moved-data
  proof, ASLR, delete ps2mem.c/ps2mem.h/host.ld/the Windows reservation/DW2_WATCHPAGE.

**To resume a lane**: look at its branch (`git log main..<lane>`) and its brief's State; start a new subagent with
the same prompt shape as before (work only in its worktree; its brief; the rules above; the guest rules below;
temporary files in a scratchpad subfolder of its own; hand-back = commits, State, a Progress entry, a final
message). If a lane's work looks finished, run its exit test yourself and merge it (`git merge --no-ff <lane>`,
resolve NATIVE_PLAN.md conflicts by keeping both entries), then record baselines at the merge.

After those two: the **64-bit lane** (Step 9's 64-bit part: docs/pc_port/native/memory/layouts64.md, data64.md,
pointers64.md, files.md; BUILD_PLAN.md section 5.1); **Step 14.4** (native Windows executables per release, delete
linux_abi.c, the ELF loader in host_main.c, signals.c; crash log from a Windows exception filter; cannot be run here
because of Defender: ask Daniel for a run); the measurement after Step 6 and Step 9; the docs and settings items of
the final audit (BUILD_PLAN.md, host READMEs, dw2.ini defaults, the launcher); then the final audit on five
releases, Linux and Windows. Feedback blur (Daniel: add after Step 5, its own change, compared by eye) is also open:
its state is named in `r_display` (display.c).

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
  **`~/dw2-baselines/main/e33f1882/{us_free,us_soak,opening}`** (the opening recorded by hand with tick_ab.sh as
  above and copied there).
- Only real-time runs take the guest's lock (`flock /tmp/dw2-vm.lock`); lockstep runs and builds do not. At most
  two heavy processes per lane. Lanes stop their guest processes and delete bulky files before handing back.
- No Python on Windows: run Python on the guest. Use the Edit tool for source edits (sed with `\n` in a replacement
  mangles backslashes in Git Bash; some files are CRLF).
- Real-time diagnostics: `DW2_LATELOG=1` (vertical blanks run late), `DW2_PROFILE=1`, `DW2_WATCHDOG=N`,
  `DW2_BACKTRACE_AT`, `DW2_PEEK`, `DW2_POKE`, `DW2_D2CHECK=1` (draw2d recordings against the packets, until
  native-lists removes it).

## Audit symbols left at e33f1882 (US `nm`, the final audit's patterns)

`dw2_ps2mem_ctor`, `dw2_ps2mem_init` (native-map). (native-lists removed the rest at e33f1882.)
