# Handoff: main

Root checkout `F:\Claude Decomps\DW2\decomp`, branch `main`, guest checkout `/home/dw2/wt/main`. Read
`docs/WORKFLOW_V2.md` ("Layout of 11-25" first) and `AGENTS.md`. Local commits only.

## Each start

1. Read `.git/dw2-ledger/ALERT.txt` (present only when something is wrong) and the last lines of `cycle.log`.
2. `python -B docs/wf/status.py`, then the lane reports `F:\Claude Decomps\DW2\worktrees\sN\docs\local\round_reports\sN.md`.
3. If the hourly task is not running: `python -B docs/wf/cycle.py`.
4. If a cycle line asks for a full proof: `rebuild_sdk_assisted.py`, then `verify_all.py --status DIR` in the guest; copy
   ledger and progress in, commit, `merge_all.py --set-base COMMIT`.

## Duties

- The only session that edits headers, `tools/`, `status/`, `docs/wf/`, `docs/census/`, `owners.tsv` and profiles.
- Profile blockers are done (141_ClothObj, 135_OpeningManager, 008, 072, 060, the 27 uniform TUs).
- Run `docs/wf/reprofile.py` and `docs/wf/rescore.py` (start, collect) after the lanes move several profiles, then `queue.py`.
- No matching rows and no helpers. Restart at about 225k tokens total (74k is fixed overhead); read results, not file dumps.

## Hourly task

Windows task 'DW2 merge cycle' (registered 11-25, hourly at :10, first run 16:10Z OK) runs `cycle.py`; `cycle.py --check` is
the read-only form. Keep `python -B docs/wf/cycle_loop.py` running as a background command too: it wakes main on an alert,
a rollback, a full-proof request or a new lane report (and runs a cycle only if the task missed one for 90 minutes).
Restart it after it exits. Disable the task only through Daniel.

## State (update every round)

- 11-25 reset: s2, s3, s4, s5 tips merged (3,638 exact, 90.11%). Backup branch `backup/pre-reset-1125` marks main before.
- 11-25 16:13Z full proof of 16c9e953 (27 TUs re-profiled): 3,639 exact, 0 failed claims. Proof base d0200f28 (refresh commit on
  16c9e953, merged into main as ef31465a). Build the refresh commit in git plumbing (temporary index on the proven commit,
  two status blobs from the guest status dir, commit-tree) so root's working tree never moves; then merge --no-ff and
  `merge_all.py --set-base`.
- Full proof: sync a spare guest checkout (`vm.sync('mainscratch','HEAD')`), run `rebuild_sdk_assisted.py` and
  `verify_all.py --jobs 8 --out D/build --status D/status` there (about 7 min), never in ~/wt/main, which the hourly task syncs.
- Re-profiles done 11-25: 27 TUs + 060_briefing to 990721-divnop-olddor/991111-01-swap; 010_motion stays on shortloop/swap
  (set_interpolate_motion 17 vs 31). 060's g_get_heiryoku keeps -fno-gcse. The other non-uniform TUs (004, 009, 011, 017, 024,
  036, 068, 182) stay mixed.
- 11-25 16:49Z patch 14 merged (98226667); full proof of 86b65f83 (patch 14 tip) 3,641 exact, 0 failed claims, exact set unchanged;
  proof base 1105c0d6. The shared guest runtime holds the 14 binaries, 13 is kept in guest /home/dw2/dw2-cache/main/rt13 (put it
  back by moving the two directories). Procedure for a compiler patch: extract in guest /home/dw2/dw2-cache/main/rtNN, point only
  wt/mainscratch's two symlinks at it, full-prove there, merge, move the shared directories, then tell both lanes to merge main
  (compile.py checks the cc1 hash, so a checkout on the old compile.py fails until it merges).
- 11-25 17:13Z header: ee_unit_matrix_nomem (s3, for Bri_init) merged; full proof of f318235b 3,646 exact, 0 failed claims; proof base
  ee5e8345. Header-change procedure: `git merge-tree --write-tree main BRANCH`, `git commit-tree` with both parents, full-prove that
  commit in wt/mainscratch, refresh commit on it, `git merge --no-ff` the refresh commit, `merge_all.py --set-base`, then
  `merge_all.prove('HEAD', label)` for tips merged meanwhile.
- s2 matched _SetEvScheduler, ChaseOfView, OCommandMsgOnOff (11-25); ShiftOfView is s2's (byte MATCH from the nomem-vadd
  standalone-circle finding). 3,641 exact, 91.53%.

## Next

1. Start `python -B docs/wf/cycle_loop.py` in the background (it exited 17:13Z on changed lane reports and was not restarted).
   The hourly Windows task keeps merging without it.
2. Ruling asked by s2 (round 107), not made yet: EE_VU0_COLLISION_PROJECT_FLAGS for CollideWithParticle (guest
   s2/hI/match_newmacro.cpp, copy in local-runtime/s2_collide; whole MATCH). It puts two scalar andi into the asm text and drops
   volatile and the memory clobber although the asm writes three vectors. Read it against decision 7 and AGENTS.md ("no inline
   assembly ... to claim C matches") before answering: the only evidence given is a sched2 priority argument. The _nomem
   precedents (Daniel, 11-19 16:11Z) cover dropping the clobber with unchanged instruction text, not moving scalar
   instructions into the text. If there is no clear recommendation it is Daniel's choice.
3. s3 can install Bri_init (7,480 B); its header is on main. After it merges: rescore.py, queue.py, owner scores.
4. Optional: a combined divnop + olddor + shortloop cc1 (patch 06 over the olddor tree): run matrix.py; if about 1,445 units
   stay MATCH it would replace the per-file profiles and cover the B TUs (010, 011, 024, 056, 049).
5. Check `mcp__ccd_session_mgmt__get_usage` (context, self) after every finished job: the 11-25 main ran to 324k tokens before it
   checked, against the 225k cap.
