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

## Log
