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

## Log

- Decided (agent): "its default tests" for these four releases are the brief's list, as the US check has them
  (headless free and soak, hosted hfree and hsoak, win, w32, user; the opening is US only): `m64_check.sh <r> "free
  soak hfree hsoak win w32 user"`, passed by name. m64_check.sh's own default for them stays "free soak user"
  (native-m64-run's file; changing it is not needed for any check to pass).
- The long runs go from a frozen copy of the synced tree (~/wt/native-m64-rel-keep/tree): guest.sh empties
  ~/wt/native-m64-rel on every sync, which would pull the scripts from under a running check.
- `m64_dwarf.py cross` over jp's two links: only the two US leftovers (Entry.flags, Model.entries of slot_A96's
  draw_free_object_VU1, which nothing calls).
