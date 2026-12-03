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

Done: Steps 1-8, 9 for Linux (no PS2 address mapped, a relocatable image with address randomisation, ps2mem.c gone:
main adec08c9 and 620c0659 after native-map's merge e300363f), 10.1-10.3. Merged lanes: native-layouts, -effects,
-tests, -vu0, -memory, -stage, -vu1, -scenes, -textures, -hw, -hw2, -vu0b, -gpu, -libs, -lists, -map. **Main's
baselines: `~/dw2-baselines/main/620c06595/{us_free,us_soak,opening}`** (the data moved at 620c0659; e300363f's
baselines are kept for comparing older trees). Daniel approved Wine and the 64-bit MinGW compiler on the guest
(installed 2026-12-03). The other four releases' discs are on the guest in `/tmp/maingf/<r>/disc.bin` (main's;
they vanish when the guest restarts: copy them again from `pc-windows\gamefiles\<r>\disc.bin`).

Running when this was written (subagents of this session, workflows; they stop when the session ends):
- **native-m64-data** and **native-m64-types** (64-bit, game side: the data units' pointer words and file-backed
  structures; one definition per object and the pointer casts). Main then does the `-m64` switch (pc_link.py, the
  hosts' build scripts, pc_model.py, abi_shims.py: memory/port.md "The link").
- **native-win** (Step 14.4: native Windows executables per release; it also takes the Windows side of Step 9.7, the
  launcher's reservation and the RAM section, which live in the ELF loader it deletes). Test under Wine on the guest.
- **native-blur** (the feedback blur, Daniel's decision, compared by eye).

**To resume a lane**: look at its branch (`git log main..<lane>`) and its brief's State; start a new subagent with
the same prompt shape as before (work only in its worktree; its brief; the rules above; the guest rules below;
temporary files in a scratchpad subfolder of its own; hand-back = commits, State, a Progress entry, a final
message). If a lane's work looks finished, run its exit test yourself and merge it (`git merge --no-ff <lane>`,
resolve NATIVE_PLAN.md conflicts by keeping both entries), then record baselines at the merge.

Main's next items: Step 9's exit test on the other four releases (a base-against-new Free Mode comparison was
running: /tmp/r5.sh on the guest) and the 30-minute attract loop (heap where it started); the measurement after Step 9
(CPU per thread, real time under the lock); the -m64 switch; integrating the four lanes; the docs and settings items
of the final audit (BUILD_PLAN.md, host READMEs, dw2.ini defaults, the launcher); then the final audit on five
releases, Linux and Windows (Windows under Wine on the guest, and a run on Daniel's PC from Downloads if he does it).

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

## Audit symbols (US `nm`, the final audit's patterns)

None at 620c0659 (`dw2_ps2mem_*` went with ps2mem.c).
