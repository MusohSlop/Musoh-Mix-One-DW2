# Lane native-m64-rel: the 64-bit programs of the other four releases, and the five under wine64

Opened 2026-12-06 by main from native-m64-run's commit 04229db12 (its third run, commit 20), so the remaining checks of
that run go side by side: native-m64-run finishes US (the full US `m64_check.sh`, its fixes, the 64-bit CPU
measurement); this lane takes the other releases. Branch `native-m64-rel`, worktree `..\worktrees\native-m64-rel`.

## Goal

1. **`m64_check.sh` for jp, eu, fr and de with its default tests, all PASS** (as native-m64-run's US check: headless
   free, soak, open where the release has it; hosted; `win`, `w32`, `user`), on the guest. Fix what fails, in the order
   the program meets it. The second run left: eu, fr, de Free Mode digest-equal headless; jp equal to its end since
   commit 15; the hosted and Windows tests of these four not yet run at commit 20.
2. **The 64-bit Windows programs under wine64 for all five releases to their ends** (or as far as the 32-bit Windows
   programs reach in the same time), equal to the 64-bit Linux programs. US's `win` test is part of native-m64-run's US
   check: take its result from that lane's output (`/tmp/native-m64-run/m64us.txt` on the guest) rather than running
   it again, unless it is missing.
3. Throughout: **the 32-bit programs stay exactly as they are** (object identity of the five releases against main's
   objects: `BASE32=/home/dw2/wt/native-m64-run-keep/base-%r`, read-only, made by native-m64-run), every edited game
   unit matching the PS2 in five releases (verify5), the SDK-assisted units only through `PC_SDK_PATCH`.

## Files

**native-m64-rel owns** the 64-bit fixes these releases need: the game units' structure views and 64-bit PC branches
of release-specific code (region-guarded units, the other releases' legacy units and data units' 64-bit sizes), and
its brief. **Shared with native-m64-run** (running at the same time on the US check): any unit both releases use,
`m64_check.sh`, `region_run.sh`, `sendhash_compare.py`, the m64 tools, the build scripts, `port/`: change them only
when a check of yours cannot pass otherwise, as a small separate commit with the reason in its message and this Log
(main merges both lanes and resolves). Must not edit the main checkout or another worktree.

## Hand-back

Commits on `native-m64-rel`, this file's State, a Progress entry in NATIVE_PLAN.md on the branch, and a final message:
each release's m64_check line (test by test), the wine64 runs' tick counts, the 32-bit proof, what is left, every
"Decided (agent)".

## State

- 2026-12-06: opened by main from native-m64-run's 04229db12 (main db4edd218 merged in).
- 2026-12-06, at 438cdf5cb (no change yet): **jp passes all nine**: `m64_check.sh jp "free soak hfree hsoak win w32
  user"` (BASE32 native-m64-run-keep/base-jp, 700 s each): build, ident 2039/2039, free 41223 ticks 0 differ, soak
  41222 0 differ, hfree 22625 0 differ (commands 22594 ticks 0 differ, frames 28/30 identical, 2 from equal
  commands), hsoak 22559 0 differ (commands 0 differ, 28/30), user 33485 ticks no crash (28/30 against 32_hfree),
  win 25149 compared 0 differ (the Windows program reached 29724 ticks, 30/30 frames), w32 22625 compared 0 differ
  (27514 ticks, 30/30). eu, fr, de running.
- 2026-12-06, at 59d7a3af5: **eu passes eight of nine**: build, ident 2084/2084, free 40937 compared 0 differ, soak
  41016 0 differ, hfree 23321 0 differ (commands 0 differ, 24/30 + 6 from equal commands), user 10133 ticks no crash
  (a loaded guest; run again alone: 33902 ticks, no crash), win 26403 compared 0 differ (30/30 frames), w32 23321
  compared 0 differ (23878 ticks, 30/30). **hsoak FAIL on its commands** (digest 23336 ticks 0 differ; commands
  3231 ticks differ in 9 stretches from 16065). Not a 64-bit fault: **both widths read past the event camera's keys**
  at the end of every event camera on a European disc at 60 ticks (Log, "the event camera"), and read different
  memory there. With the fix in both widths (a scratch tree, not committed: it changes the 32-bit program of eu, fr
  and de, which this lane must not) eu hsoak passes: 38595 ticks, commands 38548 ticks 0 differ. **For main**: the
  hunk in the Log.
- 2026-12-06, at c0106caf6 (no program change): **fr and de pass eight of nine each, hsoak failing as eu's.** fr:
  build, ident 2084/2084, free 41153 0 differ, soak 41254 0 differ, hfree 35021 0 differ (commands 34982 ticks 0
  differ, 24/30 + 6), user 40557 ticks no crash, win 31322 compared 0 differ (30/30), w32 27505 compared 0 differ
  (30/30); hsoak digest 36884 0 differ, commands 4338 ticks differ in 13 stretches from 16065. de: build, ident
  2084/2084, free 41151 0 differ, soak 41254 0 differ, hfree 31942 0 differ (commands 31903 ticks 0 differ, 24/30 +
  6), user 39684 ticks no crash, win 35708 compared 0 differ (the Windows program reached 37591 ticks, 30/30), w32
  31942 compared 0 differ (34262 ticks, 30/30); hsoak digest 33684 0 differ, commands 13827 ticks differ in 13
  stretches from 16065.
- 2026-12-06, hand-back, **final run at 1f05d57b4** (main 0c80898c0's camera clamp merged; `m64_check.sh <r> "free
  soak hfree hsoak win w32 user"`, BASE32 native-m64-run-keep/base-<r>, 700 s each): **eu, fr and de pass every
  test**; ident 2083/2084 in each, the one object `_SetEvScheduler` (main's change, the same one object main's own
  compare lists):
  - eu: free 41156 0 differ, soak 41257 0 differ, hfree 32478 0 differ (commands 32439 ticks 0 differ, 24/30 + 6
    from equal commands), hsoak 34447 0 differ (commands 34400 ticks 0 differ, 20/30 + 10), user 40675 ticks no
    crash, win 37554 compared 0 differ (30/30), w32 32478 compared 0 differ (34562 ticks, 30/30).
  - fr: free 41152 0 differ, soak 41251 0 differ, hfree 35305 0 differ (commands 35266 0 differ, 24/30 + 6), hsoak
    37252 0 differ (commands 37205 0 differ, 21/30 + 9), user 40605 no crash, win 37670 compared 0 differ (30/30),
    w32 34418 compared 0 differ (30/30).
  - de: free 41154 0 differ, soak 41255 0 differ, hfree 35405 0 differ (commands 35366 0 differ, 24/30 + 6), hsoak
    37314 0 differ (commands 37267 0 differ, 21/30 + 9), user 40635 no crash, win 37818 compared 0 differ (30/30),
    w32 34541 compared 0 differ (30/30).
  - jp: its nine at 438cdf5cb stand (no source jp builds changed since; State above).
  - The 64-bit Windows programs under wine64, hosted Free Mode, 700 s, against the 64-bit Linux hosted run: us 27241
    ticks (native-m64-run's check; its 32-bit Windows program 24505), jp 29724 (27514), eu 37554 (34562), fr 37670
    (34418), de 37818 (34541); every common tick equal, 30 of 30 frames identical in each.
  Left: nothing of this lane's goal. This lane made no program change (main made the one fix it found).

## Log

- Decided (agent): "its default tests" for these four releases are the brief's list, as the US check has them
  (headless free and soak, hosted hfree and hsoak, win, w32, user; the opening is US only): `m64_check.sh <r> "free
  soak hfree hsoak win w32 user"`, passed by name. m64_check.sh's own default for them stays "free soak user"
  (native-m64-run's file; changing it is not needed for any check to pass).
- The long runs go from a frozen copy of the synced tree (~/wt/native-m64-rel-keep/tree): guest.sh empties
  ~/wt/native-m64-rel on every sync, which would pull the scripts from under a running check.
- `m64_dwarf.py cross` over jp's two links: only the two US leftovers (Entry.flags, Model.entries of slot_A96's
  draw_free_object_VU1, which nothing calls).
- eu's user run reached only 10133 ticks in its 700 s (PASS by 133 ticks) while the guest's load average was about 15
  on 14 cores (main's audit, native-m64-run's US check and this lane's runs together); the same run alone the next
  hour: 33902 ticks, no crash (the 64-bit hosted runs make about 45 ticks a second). The user test's tick floor
  (USER_TICKS 10000) is near what a run makes on a loaded guest; not changed (native-m64-run's file).
- **The event camera (eu hsoak).** Found by the commands: at 16065 the 64-bit run had 72 commands fewer (stage
  blocks drawn through draw_stage_by_link_base_main with other screen positions, other general objects in the link
  lists). Temporary builds of the eu programs (port objects compiled by hand into a copy of the link, not
  committed): a DW2_SENDHASH dump of every word of the tick's commands, then backtraces of r_draw (the render
  thread: brief_mark/runs_draw), of dw2_native_ref (draw_stage_by_link_base_main, draw_general_object_one), the view
  and clip matrices per tick (only tick 16064 differs: the 32-bit view looks straight down, the 64-bit one
  straight ahead), an mprotect watchpoint on GameView.rot (written by SetCameraPos/SetCameraInt from
  _SetEvScheduler), and a logging copy of playback_camera. At 16064 an event camera with two keys (times 1.0 and
  2.0, length 2) is played at frame 2.0: _SetEvScheduler's European branch lets the frame run to keys x 60 / 50
  (2.4), the PC steps it by 1 a tick (the PS2 by 1.2 at 50 Hz), so it meets the length exactly; playback_camera
  clamps only frame > length, and its key search `for(index=0; values[index] <= frame; index += stride);` runs past
  the last key (index 1010 to 4260 floats on) into whatever follows the camera in the heap: the interest's height
  1.3e24 and a fov of 1e26 in the 32-bit run, other values in the 64-bit run. Every event camera's end does it on
  eu, fr and de (US and JP clamp to length - 1; the PS2's 1.2 steps pass the length but for a float coincidence).
  The later stretches (same command counts, other contents) are the same: with the clamp below in both widths, eu
  hsoak's commands are equal on all 38548 ticks.
- Decided (agent): the fix is main's, not this lane's: it changes the 32-bit program of eu, fr and de
  (_SetEvScheduler's object), which this lane keeps identical to main's (and main's final audit of db4edd218 runs on
  those programs now), and it is a fault of the PC's 60-tick European timing in both widths, not a 64-bit one. The
  tested hunk, after `if (var_f2_2 <= var_f12) { var_f12 = var_f2_2 - 1.0f; }` near the end of
  src/game_c/048_event/_SetEvScheduler.c (verify5 not run on it: it changes no PS2 text; the guard is false for every
  PS2 build):

      #if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && DW2_REGION >= DW2_REGION_EU && !DW2_PAL
                  /* PC (a European disc at 60 ticks): the frame steps by 1 and so meets the camera's length (its
                     keys are in 50ths; the PS2's 1.2 steps pass over it). playback_camera then looks for a key past
                     the last and reads what lies after the camera (a garbage view for that tick). The frame before
                     it, as playback_camera does past the length. */
                  if (var_f12 >= (float)FIELD(temp_a0_7, u32 *, 8))
                      var_f12 = (float)FIELD(temp_a0_7, u32 *, 8) - 1.0f;
      #endif
- The same clamp in a scratch tree for fr and de (m64_check.sh <r> hsoak): fr 36277 ticks, commands 36230 ticks 0
  differ; de 36399 ticks, commands 36352 ticks 0 differ (PASS both; before it 4338 and 13827 ticks differed, from
  16065 as in eu). Main took the hunk unchanged (0c80898c0, with verify5 of the unit and the eu/fr/de 32-bit
  objects 2083/2084 against the audit's, only _SetEvScheduler's); merged here at 1f05d57b4.
- Decided (agent): after the merge the final run is eu, fr and de again with all their tests (the camera's code
  changed for them); jp keeps its run at 438cdf5cb: between that commit and the merge the only change to src,
  include, port, tools or config is the hunk under `DW2_REGION >= DW2_REGION_EU`, so jp's program is the same.
- Decided (agent): the Windows programs' runs stay 700 s, as m64_check.sh runs them, and "to their ends" is read as
  the brief allows: each 64-bit Windows program reached further than its 32-bit Windows program in the same time
  (us 27241 against 24505, native-m64-run's check; jp 29724 / 27514; eu 26403 / 23878; fr 31322 / 27505; de 37591 /
  34262), equal to the 64-bit Linux hosted run on every common tick with 30 of 30 frames identical. Free Mode's pad
  ends near tick 41150; a run to it under Wine takes about 1000 s, and with the hosted Linux runs it is compared
  with, about an hour a release; not done.
