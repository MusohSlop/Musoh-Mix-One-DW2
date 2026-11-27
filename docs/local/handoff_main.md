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
- 11-25 17:14Z Bri_init merged (cycle by hand): 3,648 exact, 1,108,880 B, 93.68%, 56 left; s2 13 rows 13,228 B, s3 31 rows 53,736 B,
  parked 12 rows 7,884 B. Rescore and queue refreshed in e4621cc2 (owner scores KCNT_DrawCount 10, CollideWithParticle 33,
  AddStripSpr 42).
- 11-25 17:20Z combined cc1 tested and not pinned (docs/census/notes_combo_cc1.md): 1,236 of 1,492 exact, no open row better.
- EE_VU0_COLLISION_PROJECT_FLAGS ruled NO by the coordinator (lead only; s2 recorded it in 12776a42). Reopen only if a second function
  or SDK source shows the block.
- 11-25 17:35Z header: CLightModelObj::InitEnvelope in 178_ModelObj.h is bool (ff85142e; void before; 177_ModelObj.h and the exact
  definition already say bool). Full proof of ff85142e: 3,652 exact (3,002 + 445 + 205 units), 0 failed claims; merged as c8dd6482;
  proof base fd14f59f. With it main's own CHumanObj ctor source (0x2ed390, owner s2) is MATCH in the guest, no FAKEMATCH, no pasted
  headers; s2 installs it after merging main. CHorseObj ctor (score 16) carries inline classes of its own: not tested.
- 11-25 17:27Z merged: SetupObjects (s3) and s2 tip e30dba2c (3 new exact). 52 rows left.
- 11-25 17:47Z coordinator asked main to give the 12 parked rows to s2 (retry with fresh helpers). The session's auto-mode
  classifier refused the edit to owners.tsv and the WORKFLOW_V2 parked-rows rule; nothing changed. Waiting for Daniel's yes
  in main's thread (card posted). Do not retry the edit in another form; if Daniel says yes, change both files and tell the
  coordinator.
- 11-25 18:19Z header: 166_CoreShader.h CVector::operator*=(const CMatrix &) returns void, 036_collisionf.h loses the unused
  camera_sample_steps. Full proof of c908fdf0: 3,663 exact (3,009 + 449 + 205), 0 failed claims, nothing lost; refresh commit 8785a51f,
  merged as f2108542, proof base 8785a51f. s3 installs RenderTriangle3 (draft docs/census/notes_s3_RenderTriangle3_match.cpp.txt)
  after merging main. SetLightWithLocal accepted (link build verified, see coordinator message 17:5xZ): it adds an unused .sdata
  word (not in the original) that the checker and link stage ignore; a future data-link stage must drop it.
- s2 recorded 3fc10d88 (set_interpolate_motion, CHumanObj ctor, CHorseObj ctor, KPutsLoopPlConvert wait for the 18:10Z merge).
- 11-25 18:25Z state: 3,663/3,704, 95.78%, 41 left; proof base 8785a51f; rescore of the 11 profile-blocked rows done, no score
  changed (559a3ee8); queue current. Nothing waits in the cycle. (Done 18:47Z, see below) the parked-rows reassignment was Daniel's decision
  (card posted in main's thread 17:4xZ); if yes: owners.tsv `parked` -> `s2` and the WORKFLOW_V2 parked-rows rule, then tell the
  coordinator. vclimb.py (s3) and the leaf-block lever were added in 8346f1ca.
- 11-25 17:38Z fresh main thread started; watcher restarted (the previous thread's watcher may also still run; `cycle.lock` keeps them apart).
  Tips waiting for the 18:10Z task: s2 74e17a39 (KPutsLoopPlConvert), s3 c13f4ddaf6f4 (init_minimap).
- 11-25 18:22Z fresh main thread; watcher restarted. Cycle by hand merged s3 ba4b01ab (RenderTriangle3, 2,120 B) and s2 03d27f97:
  3,664/3,704, 1,135,860 B, 95.96%, 40 left; proof base still 8785a51f. Guest inodes 82% after pruning (alert at 90%): s2's guest
  scratch `/home/dw2/dw2-cache/s2` holds 200k of 847k used, compiler-research 115k, s3 48k, main 33k. Main deletes nothing outside
  its own scratch; the coordinator was asked to have s2 clean finished helper directories.
- 11-25 18:47Z Daniel said yes in main's thread: the 12 parked rows belong to s2 (owners.tsv, WORKFLOW_V2 parked-rows rule, residue.md
  note). s2 retries each with a fresh helper; nothing is parked by owner any more.
- 11-25 18:43Z cycle by hand: s2 062575f3 (KCNT_DrawCount), s3 aa3e1403 (init_charsel, set_charsel, draw_farscene): 3,668/3,704,
  1,144,332 B, 96.67%, 36 left. s3's 14,904 B of seven matches: 7,064 B tier exact, 7,840 B tier exact-macro (calc_unit_matrix,
  init_charsel, set_charsel), no FAKEMATCH.
- 11-25 18:52Z header comment only: ee_macros.h drops the two PROVISIONAL notes (apply_matrix_trans by calc_unit_matrix, store_vumem_viadd
  by init_charsel). Full proof of 1d1f690c: 3,668 exact (3,012 + 451 + 205), 0 failed claims; refresh commit b00f568b, merged as
  a6788e68, proof base b00f568b. Scripts for the next one are easy to rebuild: candidate commit in plumbing, vm.sync('mainscratch', C),
  rebuild_sdk_assisted.py --jobs 8 then verify_all.py --jobs 8 in /home/dw2/wt/mainscratch, two status blobs into a commit on C.
- 11-25 19:10Z hourly cycle: s2 40b0e3d1 (move_comalgo, msSePointEnv, SetViewOneShot; three of the former parked rows) and s3 fa3326f6:
  3,672/3,704, 1,150,108 B, 97.16%, 32 left. msSePointEnv and SetViewOneShot are tier exact-macro, no FAKEMATCH.
- 11-25 19:54Z header: 125_Scene08.h Actor251::active is int. Full proof of 5355d7c1: 3,679 exact (3,018 + 456 + 205), 0 failed claims,
  SetupCut4/SetupCut6 exact; refresh commit 1abc05be, merged as 569371b7, proof base 1abc05be, prove('HEAD') PASS afterwards.
  Follow-up for s3: Init__8CScene08 can use the header instead of its local struct copy.
- 11-25 19:44Z cycle by hand: s2 326f548b (056_eventini's four exact units on 990721-shortloop/991111-01-swap; the TU is uniform now except the open
  row init_event_motion, s2 8c7b1791, FAKEMATCH, waits for its gate). 19:40Z: s2 a9959944 (draw_event_flag FAKEMATCH, ScissorTriangle,
  g_SetEventNameDynamic) and s3 b55f8acf (SetAutomaticLightInfo, Init__8CScene08, get_replaydata, MKNJ_DrawName, CollisionDetectLine):
  3,679/3,704, 1,160,512 B, 98.04%, 25 left.
- 11-25 20:03Z cycle by hand: s2 cca1ac5f (init_event_motion, InitSelectCharaModels, both FAKEMATCH): 3,681/3,704, 1,161,232 B, 98.10%,
  23 left. Proof base still 1abc05be.
- 11-25 20:18Z Daniel said yes (20:17Z, main's thread): single-function TU profile rule written to WORKFLOW_V2 and profile_exceptions.md
  (8a9392d2). s2 will bring InitFaceAnim (s2-pending-initfaceanim e1e1b471, 990721-shortloop/991111-01-swap, FAKEMATCH) and gate it.
- s2 reported one gate run that hung about 10 minutes with no guest process visible; the rerun passed. Watch for a repeat.
- 11-25 20:10Z hourly cycle: s2 92d54950 (init_stage_fog, 140 B): 3,682/3,704, 1,161,372 B, 98.11%, 22 left. s3 round 35: WriteFrameBuffer 86 -> 13,
  AddTextureFromDIB 225 -> 129, KCNT_DrawCombo 350 -> 208 (its helpers used 170k and 176k tokens, over the 150k budget).
- 11-25 20:18Z cycle by hand: s2 6121c5f2 (InitFaceAnim, 368 B, FAKEMATCH; row marked matched in profile_exceptions.md) and s3 a6e5bf05 (no new
  exact): 3,683/3,704, 1,161,740 B, 98.14%, 21 left. Proof base still 1abc05be. Nothing open with Daniel.
- 11-25 21:10Z hourly cycle: s2 293151fc and s3 69d136db: 3,685/3,704, 1,163,668 B, 98.31%, 19 left. Owner change (coordinator, standing
  approval): KCNT_DrawCombo s3 -> s2. battle_algo and SearchLine followed after s3
  released them at 21:10:41Z.
- 11-25 21:12Z fresh main thread; watcher restarted (one cycle_loop process). Helper cap is now about 25 tool calls (WORKFLOW_V2,
  Context cap bullet). Owners: s2 PadFlush, AddStripSpr, KCNT_DrawCombo, battle_algo, SearchLine; s3 set_menu_VS, CreateFlagData,
  draw_model_vu1, WriteFrameBuffer. Weekly 16%.
- 11-25 21:15Z tool attempt (coordinator): the thread 'Find DW2's exact compiler build' tests the ~20 fixes of the 991111-01 ChangeLog after
  990721 one at a time on our cc1 (best leads: loop.c 06-16 and 08-31, register-save 09-16, reload 11-04). Scratch only, after Daniel's yes to
  fetching the public 991111-01 source (asked in that thread 21:13Z; main does not download it). Main pins a patch only if every exact unit stays
  exact (matrix.py, then a full proof) and an open row improves; procedure as for patch 14. Baseline to beat: 990721-divnop-olddor/991111-01-swap.
- 11-25 21:41Z PATCH 15 PINNED (Sony's 4 Nov 1999 reload fix, verbatim from src-2.9-ee-991111-01, profile 2.9-ee-990721-divnop-1104, cc1 a83855ee,
  cc1plus d7db602a): full proof of 856eb19c 3,685 exact, 0 failed claims, merge 87fbecc3. The variant is in the shared runtime and linked in every
  guest checkout (ln -sfn in each /home/dw2/wt/*/tools/ee-gcc-variants). Archive handoff-147/downloads/dw2-rebuilt-toolchain-divnop-1104.tar.gz (aae5e6a6).
  444 of 444 exact olddor-family units MATCH on it with their own assembler and flags (local-runtime/pin15/own15.tsv).
- 11-25 21:57Z BULK MOVE: all 431 -olddor/-divnop-olddor sidecars are on -divnop-1104 (b0b9f8fc, full proof 3,691 exact, 0 failed claims), merge
  ac4a92d9, proof base 280e9d34. Patches 07 to 14 are in no sidecar now. Open rows score the same on both profiles (open15.tsv).
  Scripts: local-runtime/pin15 proof.py COMMIT (sync + sdk + verify in mainscratch), refresh.py COMMIT (refresh commit, refuses lost functions),
  move15.py, own15.py, open15.py. `\` in a Bash heredoc reaches Python as one backslash here: use as_posix().
- 11-25 cycles by hand: 21:42Z s2 4f5575cc (battle_algo), s3 59670f9e (CreateFlagData, set_menu_VS, draw_model_vu1) 3,689; 21:48Z s2 db8cbbc3
  (AddStripSpr, SearchLine), s3 3a1631d3: 3,691/3,704, 1,172,184 B, 99.02%, 13 left. 21:57Z s2 1e3bc68c (PadFlush, 990721/991111a like its
  013_padfunc siblings, none of which were on olddor, so nothing to move) and s3 4dfdb6de: 3,692/3,704, 1,172,684 B, 99.07%, 12 left.
- 11-25 21:57Z owners (coordinator, standing approval): InitGraphics, KMakeSp, _getRef0 s3 -> s2. s3 keeps SetGraphicMode, InitEnvelope,
  WriteFrameBuffer. Branches main-pin15 and main-move15 are merged (kept as markers). This thread stopped at about 225k; next main: start
  cycle_loop.py. Still to come: the toolchain thread's per-fix results (other 991111-01 fixes; pin procedure as for patch 15).
- 11-25 22:00Z fresh main thread; watcher restarted. Cycle by hand: s2 01b97805 (KCNT_DrawCombo): 3,693/3,704, 1,174,112 B, 99.19%, 11 left.
- 11-25 22:01Z correction to the 21:57Z line: PadFlush's sidecar was on 990721-divnop-olddor (the last one); its four siblings are on 1104.
  Moved to 1104 (f2ffabca, MATCH on 1104, incremental proof PASS); 013_padfunc is uniform and no sidecar is on olddor.
- 11-25 22:05Z per-fix results recorded in docs/census/notes_graft_991111.md: nothing pinned; Lb/Lc/Ld/Xb/T break exact units, La/Xa/J/E/M/O change no
  `.s`; no open row helped. The mips.md sweep is the toolchain thread's (22:20Z slot): main only records it. Checker for such grafts:
  local-runtime/graft15/run.py (registers scratch cc1 binaries in a copy of compile.py's table, checks exact units and scores open rows).
- 11-25 22:35Z fresh main thread; watcher restarted. Guest inodes 81% (s2 122k, compiler-research 115k, s3 95k, main 62k); ~/dw2-cache/tcid is gone.
  Nothing waits in the cycle (22:10Z no new tips). s2 r115's PadFlush re-profile request is already done (f2ffabca).
- 11-25 23:10Z hourly cycle: s2 6490230d and s3 93943741 (InitEnvelope__10CModelData, 960 B, FAKEMATCH): 3,695/3,704, 1,175,948 B, 99.34%, 9 left.
  Open: s2 InitGraphics 2, KMakeSp 308, _getRef0 611; s3 SetGraphicMode 65, WriteFrameBuffer 8. Inodes 82%. Watcher restarted.
- 11-25 23:45Z ruling (standing approval): no header change for _getRef0's ref0/ref1 (include/288_mpeg.h:177 `u_int ref0[4]`). The exact sibling
  _motionComp0 reads them as integers (`& 0x0fffffff`), so u_char * would mean editing an exact unit for no byte gain; _getRef0 (295,
  nonmatching) keeps its local cast. Revisit only if _getRef0 reaches MATCH and the cast is its last device.
- 11-26 00:18Z Daniel's ruling (00:17Z, project chat, relayed by the coordinator): rules are guidelines; change any of them when a byte MATCH
  needs it (WORKFLOW_V2 decision 10). Proofs still keep every match exact. Reopen: EE_VU0_COLLISION_PROJECT_FLAGS for CollideWithParticle,
  profile limits, shared headers (the _getRef0 ruling above stands: it gains no bytes).
- 11-26 00:45Z header: EE_VU0_COLLISION_PROJECT_FLAGS in ee_macros.h (collision-object section; reopened under decision 10). Full proof of ac8d1436:
  3,695 exact (3,032 + 458 + 205), 0 failed claims; refresh commit 6627e4b5 merged as 9cdfeed7, proof base 6627e4b5. s2 installs
  CollideWithParticle (0x2e8628) with it after merging main (tier exact-macro, FAKEMATCH note). Branch main-collide kept as a marker.
- 11-26 01:15Z gate.py accepts a FAKEMATCH-tagged zero-byte `__asm__("" : ...)` (s3 request, decision 10; c45777ef). Lanes must merge main to use it.
  01:10Z hourly cycle: s2 3982b3d3 (_getRef0 MATCH) and s3 d88352cc: 3,699/3,704, 1,180,520 B, 99.73%, 5 left. Inodes were 86%;
  main removed its own fp_*/build dirs in guest dw2-cache/main (now 81%).
- 11-26 02:10Z hourly cycle: s3 9bd9b972: 3,700/3,704, 1,180,932 B, 99.76%, 4 left. This thread stopped at about 175k before patch 16 (Next -1).
- 11-26 02:48Z PATCH 16 PINNED (two opt-in profiles, decision 10): -divnop-1104-easm (16: empty-template asm takes no sched2 issue
  slot) and -divnop-1104-easmdel (16 + 16b: such asms deleted at the start of sched2). Built in guest dw2-cache/main/rt16 (b_easm,
  b_easmdel; the recipe builds in about 20 s with make -j6), installed in the shared runtime and linked in every /home/dw2/wt/*/tools/
  ee-gcc-variants. Full proof of 9d51bab6: 3,700 exact, 0 failed claims; refresh a157e475, merge ec30fb30, proof base a157e475. s3 drafts:
  SetGraphicMode asm52 52 -> 46 on -easmdel (76 on -easm), OMakeMsgVifgt asm12 12 on all. Archives in handoff-147/downloads, restore_runtime.sh
  extracts them. Lanes must merge main (compile.py) to use them.
- 11-26 03:10Z hourly cycle: s2 2d9f8132 (KMakeSp device line 212 in guest s2/kb, not installed) and s3 5dd65d8b (round 46: SetGraphicMode
  asm52 46 on -easmdel with every register right, sched2 order of block 4 only): no new exact, 3,700/3,704. Guest inodes 83% after main removed
  its rt16 build trees and old fp_* dirs. Watcher restarted.
- 11-26 04:10Z hourly cycle: s2 7229bb2a, no new exact. Inodes 86% (s2 159k, s3 144k, compiler-research 115k, main 26k); coordinator asked
  s2/s3 to prune. compiler-research: four old build trees (shortloop-soft-padding 38k, call-recount 19k, recount-reproduction 19k, stock 19k)
  could go, but only with Daniel's yes (decision 10 keeps deletions with him); source/ must stay (patches 15-17 build from it).
- 11-26 04:20Z-05:00Z PATCH 17 IN PROGRESS, NOT MERGED (s3 r48 request, approved under decision 10): a non-volatile empty-template asm takes
  no part in sched1 (stays right after the insn before it) and keeps its dependences in sched2. Branch main-pin17 d7dfb0be (patch file,
  build_variant.sh divs-1104-eglue / divs-1104-eglue-easm, compile.py registration, gate.py base mapping, provenance, restore_runtime.sh);
  copy of the patch in local-runtime/pin16/17-sched1-glue-empty-asm.patch. Binaries built (guest dw2-cache/main/rt16, unstripped trees
  b_eglue and b_eglue-easm kept for debugging), installed in the shared runtime and linked in every guest checkout (harmless: main's
  compile.py does not register them). Mechanism: schedule_region moves the asm X in front of its insn P and sets SCHED_GROUP_P (P), so P
  alone carries hazards, cost and priority; sched_analyze skips X; after the region X goes back after P (next_nonnote_insn) before
  find_post_sched_live. RESULT: broken. On s3's bf42 draft with `__asm__("" : "+r"(frame));` after some of lines 47-51 (guest rt16/bf,
  drafts bf_<lines>.c): placements 47_50, 48_50, 49_50, 50, 50_51 abort at haifa-sched.c "dead_notes != 0" (schedule_region sanity check:
  with X ignored, other frame users move across X and the REG_DEAD bookkeeping no longer balances); the others SIGSEGV under compile.py
  (qemu path?) though `b_eglue/gcc/cc1 -quiet -O2 -G 8 bf_bf_47.i` runs natively without error; bf_51 and bf_none score 42 (an asm after the
  last frame use is dead code and deleted, since it is non-volatile). easmdel scores of the same drafts 108-176 (no help). Next main: find the
  SIGSEGV (run the stripped cc1 the way compile.py does), then fix life info, e.g. give X anti/true deps only to the frame users whose order
  would change a REG_DEAD note, or let the post-pass rebuild X's REG_DEAD/REG_UNUSED notes and drop the leftover-note abort only when a glued
  asm exists. Then regression (proftest --only-exact on the 461 exact 1104 sidecars, as for 16), full proof (pin15/proof.py main-pin17),
  refresh.py, merge, set-base, records (toolchain_b section 17, decision 10 line), tell the coordinator.
- This main thread stopped at about 310k total (over the 225k cap) during patch 17.
- 11-26 04:35Z-04:58Z PATCH 17 v2 PINNED (fresh main thread). Full proof of be0b659f (main + main-pin17): 3,700 exact (3,036 + 459 + 205),
  0 failed claims, none lost; refresh 64176bee, merge c96c4891, proof base 64176bee. Lanes must merge main (compile.py) to use it. Causes of the v1 failures: (1) SIGSEGV = stack overflow in sched2's priority():
  flow's LOG_LINKS from frame readers to the asm survive sched1 and become forward links once readers cross it, so sched2 (which keeps
  sched1's LOG_LINKS) has a dependence cycle; (2) the dead_notes abort = the death count changes when readers cross the asm (it reads
  and sets frame, so it never takes a REG_DEAD). v2 (main-pin17 21b642cb + records 5f5c7843): only asms on pseudo operands whose
  outputs are also inputs glue; the glued insn P depends on the setters of the asm's operands and the asm counts as a use (later
  setters follow P); the asm's links and links to it are dropped; dead_notes checks skipped in such a region, REG_N_DEATHS kept
  exact, REG_UNUSED rebuilt for the asm's outputs. Binaries eglue cc1 392f22c3 / cc1plus 56e46967, eglue-easm cc1 4c668b8c /
  cc1plus 2194809d (built by build_variant.sh in guest rt16/b_eglue*, installed in the shared runtime; archives in
  handoff-147/downloads dd628ba9 / 9606159f). Regression 457/457 exact 1104 units score 0 on both. s3's 16 bf placements all
  compile; best 36 (asm after line 47) against 42 without. Debug helper: local-runtime/pin16/corebt.py (EIP + stack-scan backtrace from an
  i386 core; the guest has no gdb, `ulimit -c unlimited` writes ./core.PID).
- This main thread stopped at about 290k total after pinning patch 17 (fresh thread next; start cycle_loop.py).
- 11-26 05:00Z fresh main thread; watcher restarted (previous main's watcher PID 47728 still alive, cycle.lock keeps them apart). cycle.py --check:
  nothing waiting, 3,700/3,704. s3 tip 2cfbb4fe has merged main with patch 17. Weekly 39%.
- 11-26 05:10Z hourly cycle: s2 200be78d, s3 a7ee8bc5, no new exact.
- 11-26 05:40Z PATCH 17b PINNED in place (s3 r50 request, decision 10): both eglue profiles keep a glued asm whose outputs are dead
  (flow.c record_volatile_insns; tools/ee-gcc-src/patches/17b-flow-keep-glued-asm.patch). Candidate main-pin17b 5188fe9d built in plumbing
  (scratch cand.py), full proof 3,700 exact, 0 failed claims; refresh 40d7e84d, merge ce1f3ad3, proof base 40d7e84d. New binaries in the
  shared runtime (v2 kept in guest dw2-cache/main/rt17v2-old); archives handoff-147/downloads/*-17b.tar.gz. Regression 457/457 on both.
  s3's eg36 + asm after the disp[1] DH store: asm kept, 133 (frame v0, hs v1). Lanes must merge main (compile.py hashes).
- This main thread stopped at about 210k after patch 17b (fresh thread next; start cycle_loop.py; this thread's watcher and
  PID 47728 may still run, cycle.lock keeps them apart). Python on Windows: Path.write_text writes CRLF; WORKFLOW_V2.md and
  status/toolchain_b.md are LF (write bytes or newline='
'), this handoff is CRLF.
- 11-26 05:31Z fresh main thread; watcher restarted. Stop-Process on the leftover watcher PID 47728 (04:32Z, a stopped thread's) was refused by
  auto mode: leave it, cycle.lock keeps them apart. s3 asked (r51, handoff) for a local-alloc qty-order diagnostic cc1 only as an idea; s2's
  tracer cc1 (guest s2/bld/la, docs/local/s2_tools/la_patch.py) already does that.
- 11-26 06:07Z PATCH 17c PINNED (s3 r52 request, decision 10): profiles 2.9-ee-990721-divnop-1104-edetach and -edetach-easm (02, 15, [16], 17,
  17b, 17c). Before reload an asm of 17's kind is unlinked from the insn chain for sched1 (its REG_DEAD/REG_UNUSED notes go, as REG_DEAD, to the
  latest earlier reader of the register in the block; the insn before it, P, gets true deps on the asm operands' setters) and relinked right after
  P after the region (latest first), then rebuilt notes as for 17 (dw2_note_unused counts REG_N_DEATHS for such asms). Falls back to 17's glue
  when a death cannot move or P is not an INSN/CALL. Why: on -eglue the glued insn loses the asm operand's REG_DEAD, so its INSN_REG_WEIGHT in
  rank_for_schedule changes (that pinned sd64 to the end of sched1 in s3's eg34 + second frame asm: 76; 11 on -edetach). Full proof of 5999e66e
  3,700 exact, 0 failed claims; refresh 16930c69, merge 6dd69a0f. Scripts: local-runtime/pin18 (mk17c.py, mk17d.py, cand18.py, cand18d.py,
  t/try.sh, t/try2.sh); guest dw2-cache/main/rt18 (build trees b_edetach*, binaries, 17c binaries kept in rt18/old17c_*).
- 11-26 06:35Z PATCH 17d (s3 r53 request, OMakeMsgVifgt), folded into both -edetach profiles: an output-less empty asm with register inputs,
  `__asm__("" :: "r"(v))` (volatile by definition, stmt.c), is no sched barrier in either pass (dw2_bare_asm_p in sched_analyze_2) and is
  taken out of sched1 like the others: one more ref per input, every other ref/set unchanged (-dl checked on zz12 + step asm). Regression
  457/457 on both. Full proof of 46a21429 (main-pin18d-cand): 3,701 exact (3,037 + 459 + 205), 0 failed claims; refresh 3189e618, merge
  7047d1f7, PROOF BASE 3189e618. During the proof only wt/mainscratch's two edetach links pointed at rt18; afterwards the 17d binaries went
  into the shared runtime (full158/checkout/tools/ee-gcc-variants) and all 11 guest checkouts link there again. Records: toolchain_b 17c/17d,
  WORKFLOW_V2 decision 10 lines. Lanes must merge main (compile.py hashes changed twice: 17c at 06:07Z, 17d at 06:4xZ). On -edetach a bare
  `asm("" :: "r"(x))` is no barrier any more (s3's zz12 relied on one: 57 there, 12 on -easmdel).
- 11-26 06:13Z hourly cycle: s3 6c976a20 (Ls5Make exact, 728 B) and s2 a8319797: 3,701/3,704, 99.83%, 3 left (KMakeSp s2; SetGraphicMode,
  OMakeMsgVifgt s3).
- This main thread stopped at about 400k total after patches 17c/17d (over the cap; fresh thread next, start cycle_loop.py; PID 47728 may still run).
- 11-26 06:26Z fresh main thread; watcher restarted. s3's SetGraphicMode (tip ecf2494e, merged main 7047d1f7, gated against proof base
  3189e618, i.e. with 17d) uses only "+r" asms, so 17d does not touch it and no profile split was needed. Cycle by hand 06:27Z merged it
  (c49ee3f7): 3,702/3,704, 1,182,312 B, 99.88%, 2 left (KMakeSp s2, OMakeMsgVifgt s3). Proof base still 3189e618.
- 11-26 07:44Z PROFILE -edetach-easmdel PINNED (s3 r55, OMakeMsgVifgt, decision 10): 02, 15, 16, 16b, 17, 17b, 17c, 17d; before reload
  -edetach, all empty asms deleted at sched2 start (16b). Candidate d72e28c6 built in plumbing by local-runtime/pin19/cand19.py; binaries
  in guest dw2-cache/main/rt19 (b_edetach-easmdel, archive 283a64af, also handoff-147/downloads), installed in the shared runtime and
  linked in all 11 guest checkouts. Regression 458/458 (rt19/reg.sh); ed6 4, bh137 130. Full proof 3,702 exact, 0 failed claims;
  refresh ac88a17a, merge 264db028, PROOF BASE ac88a17a. Lanes must merge main (compile.py) to use it.
- This main thread stopped at about 216k after pinning -edetach-easmdel (fresh thread next; start cycle_loop.py; this thread's watcher
  may still run, cycle.lock keeps them apart). Never `cd` into ../local-runtime or a lane worktree: use absolute paths.
- 11-26 07:46Z fresh main thread; watcher restarted (the 07:12Z watcher may still run). 07:50Z gate.py accepts a FAKEMATCH-tagged
  one-line local `register T v asm("$N")` (N 0-31, function body only; s3 r55, decision 10; d54d487d, WORKFLOW_V2 decisions 7
  and 10). Incremental proof PASS (docs/wf is no build input). s3 merges main, gates and records OMakeMsgVifgt (1228a9f5).
- 11-26 08:10Z hourly cycle merged s3 2ffa178c (OMakeMsgVifgt): 3,703/3,704, 1 left (KMakeSp, s2). Ledger not refreshed (proof base ac88a17a).
- 11-26 08:01Z DANIEL (project chat, relayed): at 100% link the code, then start the US version. Link rehearsals 08:05Z-08:35Z:
  plain link_build on main (3,702 from the ledger) verified, rebuilt SHA-256 = original; official wrapper run archived on the PC
  (artifacts/link-runs/link-20261126-081423-af5d3505, 75 MB). FINDING: .text has 332 more functions (26,760 B) than the inventory,
  GCC's per-unit static copies of inline header functions (in .mdebug only). Branch main-link-copies 46a8b20e (NOT merged;
  tools/ change = full proof): tools/inline_copies.py + config/inline_copies.json + link_build inline-copy stage + 2 tests +
  LINKING.md. Trial with it: 3,702 + 332 copies linked from source, image exact. Copies are not inventory rows (3,704 unchanged).
- /dev/shm in the guest is wiped when the last SSH session closes: long-lived work goes to /home/dw2/dw2-cache.
- 11-26 08:38Z fresh main thread; watcher restarted. main-link-copies merged early (no need to wait for 100%): candidate aacb4bc3
  (plumbing merge of main 8319f1c8 + 46a8b20e), full proof 3,703 exact (3,039 + 459 + 205), 1 nonmatching (KMakeSp), 0 failed claims;
  refresh 71bbc28e, merge 909d55a8, PROOF BASE 71bbc28e. The ledger now lists 3,703.
- 11-26 08:50Z US setup proposed to the coordinator (region.py, --region, sanity gate, region.h guards, queue from the diff, s2/s3
  move to US after the gate). US tooling started on branch main-us1 (NOT merged; built in plumbing by local-runtime/us1/cand.py
  BASE BRANCH MSG, overlay files in local-runtime/us1: tools/region.py, tools/verify_all.py (generated by us1/mkverify.py from
  main's copy), config/regions/us/{region.json,functions.csv}). US ELF SLUS_200.79 (sha bf00877b...) copied to decomp/inputs/extracted
  (ignored) and guest full158/checkout/inputs/extracted (shared through the inputs link). Guest checkout /home/dw2/wt/mainus.
  `region.py map --region us`: 3,737 US functions, 3,693 mapped (mdebug fdr index + name + occurrence; 17 by symtab), 44 US-only
  (20,672 B), 11 JP-only: same as the 11-19 analysis. verify_all --region us keeps results keyed by JP address, checks at the US
  address against the US ELF, derives each unit's explicit bindings (solve the base delta from the US words at the unit's
  relocation sites, only sites that reproduce the JP word; fallback: name, then masked byte search), sidecar override
  `bindings_us`; writes status/us/ by default and build/region_notes.json. First sanity run: guest /home/dw2/dw2-cache/main/us1
  (verify.log, status/, build/region_notes.json), started 08:58Z with mainscratch's sdk results.
- 11-26 09:05Z FIRST US SANITY RUN (main-us1 9b706dee, no source edits): 3,310 of 3,737 US functions exact (2,673 + 432 + 205),
  1 nonmatching (KMakeSp), 391 failed claims (expected: the JP claims whose US code changed). Per 11-19 diff class: identical
  755/755, reloc_only 2,228/2,232, reloc_anon 323/357, operand 4/152 already exact. So 38 address-only rows fail: copies in
  local-runtime/us1/run1_{ledger,progress,region_notes,bad}.json (bad = those 38 with reasons: 31 MISMATCH, mostly at small
  offsets; 2 .gcc_except_table local section; 1 numbered static abcd.444). A MISMATCH with no offset is owned data (localized
  literals?), which is real source/data work, not tooling. 141 units have binding problems in progress.json region.binding_problems.
  Main thread stopped here at about 240k (over the cap).
- 11-26 14:05Z fresh main thread; watcher restarted (no watcher was running). KMakeSp still open (s2 r128 device draft 73, not installed).
- 11-26 14:50Z US TOOLING PROVEN, branch main-us1 82350b25 (NOT merged: Daniel's order is JP link first). The 38 address-only rows were 3
  tooling bugs, now fixed in tools/region.py (a {symbol} binding the US lacks, e.g. numbered static abcd.444 = abcd.426, is derived by
  name; a section of the same name and size keeps its offsets, .gcc_except_table) and 35 real US changes the 11-19 classifier called
  reloc_anon: kc struct offsets (044_kanji KWindow*/KPuts*), the option work struct +0x78 (047_option), a memcard struct +8 (050_memcard),
  float/int constants (MoveOfView, pause_camera_cont, InitAimingTarget, BobjCont), localized strings and file-index tables
  (NowLoadingStart, InpYNPutFadeIn, g_stage_name, load_stage_*/load_farscene/load_briefing_stage). Also on the branch: include/region.h
  (DW2_REGION, JP 0 default, US 1; chain guards `#if DW2_REGION >= DW2_REGION_US`), verify_all --region passes region.json's define
  (DW2_REGION=1) to cc.py and sdk units (checked: a guarded test source compiles each side), tests/test_region.py (8 pass; the 4 suite
  errors are environment ones that main has too). Proofs of aafe2b96: JP full 3,703/3,704, 0 failed claims (guest fp_aafe2b96); US 3,313
  of 3,737 exact (2,676 + 432 + 205), 918,220 of 1,201,788 B, nothing lost vs run 1 (guest dw2-cache/main/us3). Commit 82350b25 adds
  status/us/{ledger,progress}.json and docs/census/us_queue.tsv (424 open US rows, 283,568 B: 148 operand, 46 small, 89 moderate,
  61 structural, 35 reloc-class, 44 new, KMakeSp). Overlay + scripts: local-runtime/us1 (cand.py, mkverify.py, mkqueue.py, run2/).
  US run recipe: copy mainscratch build/sdk_rebuild/results.json to D, then in wt/mainus `verify_all.py --region us --jobs 6
  --sdk-results D/sdk_results.json --out D/build --status D/status` (~7 min). Git Bash mangles /home/... scp args: MSYS_NO_PATHCONV=1.
- This main thread stopped at about 270k total after the US tooling (fresh thread next; start cycle_loop.py; this thread's watcher
  may still run, cycle.lock keeps them apart). Next job is unchanged: Next -3 when KMakeSp merges, else Next -4 (b).

- 11-26 15:31Z fresh main thread; watcher restarted. 15:33Z DANIEL (project chat, relayed): US matching runs NOW, beside the last JP row
  (no waiting for the JP link). Done: region gate built on main-us2 (overlay + scripts local-runtime/us2: mkva.py, mkgate.py, mkcycle.py,
  mkowners.py, cand.py, gtest.py), JP full proof of 34718767 3,703 exact (3,039 + 459 + 205), 0 failed claims; refresh be3fd0e2, merge
  8085e427, PROOF BASE be3fd0e2. 8c2f3ec8: docs/wf/rtry.py (JP + US trial of edited units, no commit), migrate.py (legacy unit -> src/),
  WORKFLOW_V2 'Region work' section. gate.py step 8 (US check of changed src units, owners docs/census/us_owners.tsv, region migrations);
  verify_all --only-source; region_proof.py (full US proof in wt/mainus, status/us refresh commit, <ledger>/region_us.json) run by cycle.py
  after merges that touch src/include/tools/config. Tested: pass, US regression blocked, new US exact credited, wrong owner blocked.
  US owners: whole TUs s4 214 rows / s5 209 rows (by bytes), KMakeSp s2. s4/s5 worktrees fast-forwarded to main.
- US root causes are per TU, mostly in include/ headers (main's): 047_option work struct (OptionOcInit: alloc 0x3af80 -> 0x3aff0, a loop
  bound 11 -> 41, offsets +0x78 after an array, a constant 256 -> 128). So main runs TU helpers (header analysis in worktrees s4/s5,
  uncommitted), then commits the header, full JP proof + US proof, merges. Lanes/helpers then take per-function leftovers.
- 11-26 16:2xZ-17:55Z US TU WORK (main + helpers, decision: headers are main's, so TU helpers edit header + TU sources UNCOMMITTED in
  worktree s4 or s5, main commits on that lane branch, then local-runtime/us2/candm.py BRANCH TIP... (plumbing merges onto main),
  pin15 proof.py + refresh.py, `docs/wf/region_proof.py --commit --rev REFRESH` (US proof, status/us commit on it), merge --no-ff that
  status commit, merge_all.py --set-base it). Merged: 047_option + 050_memcard (f7f56aa9, US 3,383), 044_kanji + 060_briefing (358dc753,
  US 3,398 / 81.13%, PROOF BASE 44ef4644). JP 3,703 exact, 0 failed claims in every proof. Guest inodes were 91% at 16:10Z: main removed its
  own rt16/rt18/rt19 build trees, old fp_* and us1-3 runs (70%).
- PENDING at 17:55Z: candidate main-us5 = s4 888a312e (046_situmes 27->35, 053_ending 2->8, 016_comalgo 29->32 in rtry) + s5 d61c6932
  (tools/region.py binding fallback from US instruction words, tests; 050_memcard legacy migration of 5 units / 16 functions). Its proof
  chain runs in the background (logs local-runtime/us2/proof_us5.log, refresh_us5.log); if this thread is gone: check the logs, then
  merge the status commit as above.
- Helper results to reuse: per TU the US differences are a few header macros (JP/US pairs) plus guarded US bodies; legacy rows go
  through docs/wf/migrate.py (one legacy unit may hold many rows: migrate once, delete duplicate copies); copied legacy `volatile` needs a
  FAKEMATCH tag. bindings_us works only when the unit also has a JP "bindings" key (workaround: empty {"sections": {}} JP file in 4
  memcard units) -> TOOL TODO: apply bindings_us without a JP key. 044_kanji: KPutsMain, KWindowCentering, KPutsLoop, KPutsR2L,
  KPutsVifTrans and KMakeSp no longer compile for the US (they need US bodies; gate step 8 only notes build errors of units with no
  US-exact function). US-only functions (`new` rows, 44+, e.g. Mc2Ext*2048, MMcLoad2Game*, load_comalgo) need a sidecar list of US
  addresses: TOOL TODO. Helper scripts in the thread scratchpad (omap.py JP->US offset map, kcmap3.py) are not durable.
- NEXT TUs (no helper yet): 054_charsel 10, 068_stgclear 10 (stgclear0_init uses 060_briefing.h), 081_title 8, 059_evefunc 7, 072_mainknj 6,
  026_unitalgo/034_horse/051_inpyn 5, then the rest; legacy migrations: 044 ~50, 047 25, 060 17, 050 14 left, 053 7, 016 5, 046 3.
- 11-26 17:00Z-17:50Z more US merges (procedure as above, all JP 3,703 exact, 0 failed claims): 2c978d65 (046_situmes, 053_ending,
  016_comalgo, region.py binding fallback, 16 migrated memcard functions; US 3,432) and e2508237 (054_charsel, 059_evefunc, 068_stgclear,
  081_title, tools/verify_all.py: bindings_us applies without a JP bindings key; US 3,454 / 85.20%, PROOF BASE 06adad63). 474533e7:
  migrate.py refuses a legacy unit already migrated (e.g. 051's InpYNKPutsEria copy holds 047's OptionEditMessagePutSub).
- PENDING at 17:50Z: candidate main-us7 611ac913 = s4 1c67434e (072_mainknj US 1 -> 4 of 7 units; MKNJ_SetCharaName/ChgCharaName have
  US bodies that do not match yet) + s5 ede2b08d (051_inpyn 3 -> 8, 2 legacy units migrated). Proof chain in the background (logs
  local-runtime/us2/proof_us7.log, refresh_us7.log; the US line is the last line of the thread's task output). If this thread is gone:
  read refresh_us7.log (last line = refresh commit R), run `python -B docs/wf/region_proof.py --region us --commit --rev R` if no status
  commit exists, merge --no-ff the status commit, merge_all.py --set-base it.
- TU helper brief for the next helpers: local-runtime/us2/tu_helper_brief.md (launch prompt: "Read <brief> and follow it. Your TU: X
  (sources under src/game_c/X/, N open US rows). Your worktree: ...sN (session sN)."). One helper per worktree at a time (rtry restores
  the guest checkout). s4 and s5 are merged with main and clean (17:50Z). us_owners.tsv owners are only a by-bytes split; main-committed
  TU work ignores them (helpers noted 059/068/051/072 rows listed under the other lane); fix the file before lanes gate rows themselves.
- TUs done (header + main units): 016, 044, 046, 047, 050, 051, 053, 054, 059, 060, 068, 072, 081. Next: 026_unitalgo, 034_horse 5, 049_item 4,
  067_stage_init 4, 071_gagedisp 4, 004_view/007_gmain/042_maindata/045_msnd/058_mobcon/065_loading 3, 017_minimap 2, then legacy
  migrations by TU (044 ~50, 047 25, 060 17, 050 14, 053 7, 016 5, 068 5, 081 4, 054 3, 046 3), then US-only functions (tooling first).
- 11-26 17:44Z merged 9d027051 (072_mainknj, 051_inpyn; US 3,463). 18:10Z merged main-us8 = s4 88423472 (034_horse 2 -> 7, 049_item 4 -> 8:
  SetItem is now also a src unit from its SDK-assisted source, tier exact-macro): JP 3,703, 0 failed claims, US 3,471 / 85.57%
  (status commit 4819f005 = PROOF BASE; see the merge line in git log).
- NOT MERGED YET: s5 cf8e1cf1 (026_unitalgo: no check_jump_attack in the US, US 22 -> 25 of 26 in rtry; 2 legacy units migrated,
  battle_algo_unit_range1_attack still MISMATCH @0xa2). Next main: candm.py main-us9 cf8e1cf1 (plus any new helper commits), pin15
  proof.py, refresh.py, region_proof.py --commit --rev R, merge, set-base.
- rtry hangs: two helpers saw an rtry run hang 20-30 min with nothing running in the guest (one on a migrated unit trying the TU's
  common 1104 profile instead of its legacy 991111 profile). Like s2's earlier gate hang. Not diagnosed: next main could add a
  timeout per guest command in rtry.py (vm.run timeout is 1800 s now) and look at what the ssh session waits on.
- This main thread stopped at about 400k total after 6 US batches (fresh thread next; start cycle_loop.py).
- 11-26 18:54Z fresh main thread (cap 225k). 19:20Z merged 5abdce24 (026_unitalgo, s5 cf8e1cf1): JP 3,703, 0 failed claims, US 3,474 /
  85.90%, PROOF BASE 96e7dfdd. The first US proof collided with the 19:10Z cycle's region proof (same wt/mainus + rp_us: cycle ALERT
  'wrote no status/ledger.json', manual run LOST _initSeq): 43cf2d8a adds docs/wf/withlock.py (run under cycle.lock) and standalone
  region_proof.py now holds cycle.lock. Proof chain in one command: `bash local-runtime/us2/chain.sh LABEL TIP...` (candm, pin15
  proof.py, refresh.py, region_proof --commit; holds the lock; logs us2/proof_LABEL.log, refresh_LABEL.log); then merge --no-ff the
  status commit (region_us.json status_commit_unmerged) and merge_all.py --set-base it.
- US-only functions: DONE as tooling on branch main-usnew dea0e7dd (worktree worktrees/t1, guest session t1; NOT MERGED YET, tools/
  change -> full JP proof): region-only units (sidecar functions [] + functions_us [US addrs], file under #if DW2_REGION >= US;
  JP load_wave skips them), check_changed/gate step 8/rtry (+ --timeout 900 s, 120 s per other guest command), region.py `only`
  listing, tests/test_region_only.py; GetEventTable/SetEventTable (058) US-exact in rtry, JP 14/14.
- Helpers running at 19:25Z (uncommitted in their worktrees): s4 067_stage_init + 071_gagedisp, s5 047_option legacy migrations,
  t1 050_memcard US-only rows (27). Next batch: chain.sh us10 dea0e7dd + main-committed s4/s5 helper commits.
- 11-26 19:55Z merged 6ced3bf4 (US-only tooling dea0e7dd + GetEventTable/SetEventTable, 047_option 23 legacy units migrated,
  s5 31858f5e: US 3,498) and 20:20Z 35b2b5cf (050_memcard 13 region-only units, 17 US-only rows, t1 e0ecd5bf): JP 3,703, 0 failed
  claims in both, US 3,515 / 87.10%, PROOF BASE 65f3179c. s5 and t1 fast-forwarded to main.
- Open after this round: 047: OBGMTestPlayingKPuts (two US .rodata strings 0x10858 apart: one .rodata binding cannot place both),
  ORecordKPutsEria MISMATCH @0x9e, OptionEditInit/End (.lit4 bindings_us), OptionScreenAdjustInit (.rodata), ORecordKPuts (name172).
  050 US-only: Mc2ExtGameMakeOpen2/LoadRead2/IcoMakeWrite2048 (heavy rewrites), Mc2ExtGameMakeOpen2048/Write2048 (then the
  *2_2048 pair), LocalMcGetInfo, continue_main, control_cont_proc; legacy Mc2ExtGameMakeWrite writes 8192 in the US (0x6800 JP).
  Suggested header tidy (main): a US block in 050_memcard.h (file2name, gstatus2, continue_process, *2/*2048 prototypes) and an
  include switch like 047's OC_REGION_ONLY (047 copies repeat MC2_* values as OC_MC_*). TOOL TODO: a unit needing two .rodata
  bindings. Other US-only rows: 016 (4), 044 (3), 046 (2), 060 (2), 007, 042, 049, 058 (2 left), 069: `tools/region.py only --tu X`.
- Weekly 50% at 19:25Z. VM load was ~22 (s2 KMakeSp runs) and an rtry hung 30 min once; rtry now has --timeout (900 s per verify).
- 11-26 21:08Z KMakeSp merged by the cycle (s2 a8589ae9, plain C, sidecar 990721-divnop-1104 + as 991111-01-swap). 21:25Z JP FULL
  PROOF of f751caa7: 3,704/3,704 exact, 0 nonmatching, 0 failed claims; refresh 7f7f7397 merged (5b57d34e) = PROOF BASE. Official
  link (Next -3) handed to a helper at 21:27Z under withlock.py (it updates reports/linking-latest.json + LINKING.md and commits
  them on main); if this thread is gone, check git log for that commit, else run Next -3 yourself.
- US lanes (Daniel 21:09Z via coordinator: five Opus US sessions): us_owners.tsv by TU (18397d0f): s2 044_kanji/016/046, s3
  060/053/068/081, s6 050/047, s7 072/054/065/004/007/042/045/058/017/026, s8 the 23 small TUs, main 067/071. s2 asks main to
  full-prove matching-s2 30116289 (044_kanji.h US layout: entry[128] x 24 B at 0x27268, sprite[544] x 32 B at 0x27e68, JP
  identical) + fe66e615 (US KMakeSp body): `bash /f/.../local-runtime/us2/chain.sh us13 <s2 tip>` (absolute path), then merge
  the status commit + set-base. Lanes gate their own rows; main proves header commits. worktrees/s6 was the Qwen worker's.
- 11-26 21:23Z OFFICIAL JP LINK DONE (helper): run link-20261126-212327-14877cb3 on 2d870256, rebuilt SLPM_620.05 SHA-256 identical
  to the original, 3,704 functions + 332 copies from source, rest of .text zero padding; data/VU/debug still copied. LINKING.md
  270e2388; reports/ is gitignored (linking-latest.json on disk only). Verifier local-runtime/link/verify_link.py. Next -3 DONE.
- DONE 21:55Z (merged, US 3,570 / 88.68%, PROOF BASE 6cbf9d7e, JP 3,704, 0 failed claims): chain us13 (s2 6e443bad = 044 header 30116289 + KMakeSp US fe66e615 + 18 migrations, s7 8daea403, s6 6f9ac835)
  running (logs local-runtime/us2/proof_us13.log, refresh_us13.log; region_us.json status_commit_unmerged when done): merge --no-ff
  the status commit, merge_all.py --set-base it. If it LOST anything, check for an overlap first (withlock should prevent it).
- RUNNING since 21:57Z (started by the old main; read local-runtime/us2/proof_us14.log, refresh_us14.log, region_us.json, then
  merge the status commit + set-base; rerun the command below if it died): chain us14: s2 19e289e8 (adds 044_kanji.h header 699be3d4; 047 includes it, so prove with
  s6's 047 work, already in us13), s7 d99e5070 (replaces 8daea403; +045_msnd, 017_minimap), s8 ae3a95a1 (replaces 760eceb0; +US-only GSPRM_InitGourTexPacket_EXT; include/066_gameflow.h,
  098_feffect.h edits; bindings_us for main/AddStripSpr/InitAimingTarget; ItemResultSaveGame `do { coninue_preper(); } while (0);`
  plain C, accepted), s3 fa76fbf3 (068, 081 + new US global TitleCont2Tex0, 053). Plus s6's further 050 tip if reported.
  `bash "/f/Claude Decomps/DW2/local-runtime/us2/chain.sh" us14 19e289e8 d99e5070 ae3a95a1 fa76fbf3` (absolute path; candm
  merges in that order: a conflict stops it, then merge pairwise to find it).
- 11-26 21:55Z fresh main thread (watcher already running, one cycle_loop). us_owners c58e5951: 016_comalgo + 046_situmes s2 -> s8.
  NEXT after us14 merges: `bash "/f/Claude Decomps/DW2/local-runtime/us2/chain.sh" us15 7691b6d1 7c3faf5b ff301535 2e800da8 339aea66 c848d011`
  (main-bindfix 7691b6d1 = verify_all override fix for the s6 TOOL TODO below + 059 briefing_se US 0x661c; s2 7c3faf5b with headers
  699be3d4 044_kanji.h and 32243449 046_situmes.h; s3 060; s6 047/050; s7 23 rows (sdk-origin src copies are fine: gate step 8 keys on
  main's JP state, not migrated_from); s8 067/071). Trial merge-tree of us14+us15 tips: no conflicts.
- 11-26 22:01Z us14 MERGED (db59c248): JP 3,704, 0 failed claims, US 3,621 / 91.50%, PROOF BASE 66e82f11. us15 chain RUNNING (started ~22:00Z,
  list above). us16 next: s3 25fd954c (+14 US: 068 stgclear2_set_bu_kai/stgclear1_set, 060 Bri_set etc.; g_set_font_moji/2/3 re-profiled
  991111 -> common 990721-divnop-1104 + 991111-01-swap: the JP proof must keep them MATCH) plus any newer lane tips.
- 11-26 22:12Z us16 list: s3 25fd954c + main-s8res 42f248fe (= s8 986919b6 merged with s2 7c3faf5b; init_situation.c conflicted, took s8's
  US MATCH version; 046/016 = s8's tree, 044 = s2's). s8 re-profiles accepted (standing approval, JP proof must keep them MATCH):
  set_message assembler -> 991111-01-swap (fb5fd8d6), set_army_data -> 990721-divnop-1104 + 991111-01-swap (e38c1c17). s8 stopped;
  US-only save_comalgo (81) / load_comalgo (78) -> s7 in us_owners (a6e74d3e), drafts local-runtime/us2/s8_tools/drafts.
  Command after us15 merges: `bash "/f/Claude Decomps/DW2/local-runtime/us2/chain.sh" us16 25fd954c 42f248fe` (+ newer tips).
- 11-26 22:20Z gate 2eeb30cf (moved-with-unit migrations, s6). us_owners 50e6b81d: 8 060 main units s3 -> s8 (s8 restarted fresh).
  us16 list now: 25fd954c 42f248fe deebcfa4 (s6: Open2048, Open2_2048, control_cont_proc; 050 92/92).
- 11-26 22:25Z check_changed: bindings_<region> files map to their unit (s6 gap; selection only, prove in us16). set_j_bu, set_BriLoopMoji,
  g_kPutNum back to s3. us16 list: 879cbbc0 (s3, replaces 25fd954c; +set_butaijyoho, set_etc_moji, TITLE_ContManage, moving_cut_disposal)
  42f248fe 2a9adcaa (s6, replaces deebcfa4; gated + recorded)...
- 11-26 22:30Z us15 MERGED (08a5734a): JP 3,704, 0 failed claims, US 3,674 / 93.47% (+53, briefing_se exact), PROOF BASE cc21bfed.
  us16 chain RUNNING (879cbbc0 42f248fe 2a9adcaa): merge its status commit + set-base when region_us.json shows it.
  The TOOL TODO below is DONE (main-bindfix 6473413, in us15).
- 11-26 22:35Z us_owners 4d9f4084: s2's 13 open 044 rows (7,128 B) -> s3. us17 list: s3 677fc6c0 (053 EndingPreMsgMake_Soukatsu, FAKEMATCH
  unused static inline orders .sdata strings), s8 2ab10039 (set_sh_moji; g_get_heiryoku drops -fno-gcse, profile change accepted if JP MATCH), s7 48ff13ef (26 rows: MKNJ_SetCharaName, US-only save_comalgo, MKNJ_ChgCharaName FAKEMATCH loop bound) + newer tips. rtry lock 22:40Z.
- 11-26 22:47Z us16 MERGED: JP 3,704, 0 failed claims (check_changed fix proven), US 3,709 / 96.85% (+35), PROOF BASE d5b13905.
  us17 chain RUNNING: 677fc6c0 2ab10039 233481a7 (s7, replaces 48ff13ef; +load_comalgo). Bri_main -> s6 (bb7ad059).
- 11-26 22:52Z us18 list: s3 e17a1c6e (KPutsVifTrans, KWindowCentering, KPutsLoop, set_menu_VS, KPutsMain, KPutsDotStrLen, KPutsR2L on -edetach-easm FAKEMATCH asm barrier: accepted if JP MATCH), s8 6c9a44c3 (Bri_init, FAKEMATCH dead duplicate statement for gcse PRE reg order: accepted) + newer tips. 044 US-only trio stays s3.
- 11-26 23:05Z us17 MERGED: JP 3,704, 0 failed claims, US 3,716 / 97.47% (+7), PROOF BASE f8890d4a. us18 RUNNING: e17a1c6e 6c9a44c3.
  Write2048 trio s6 -> s3 (e678c674).
- 11-26 23:08Z us19 list: s2 f658a232 (KPutsVifcodeSort, KPutsLoopPlConvert, KPutsStandard; gated + recorded; KPutsPlconClear back to s2), s8 41487776 (set_jr_moji; all 5 s8 060 rows), s6 4259fac5 (Bri_main, plain C) + newer tips. PutKanji, KPutsPlconClear s2 -> s8. s3 9729b508 (tango_tani_kaigyou on -edetach-easm FAKEMATCH asm, mojidumewx) also for us19. s7 81d5c4f8 also for us19 (27/28; MKNJ_DrawName -> s6). s6 38943cb7 (branch s6-tool-us-export: export_target_o --region, PERMUTE_REGION=us) also for us19. s6 writes a US tools/export_target_o.py
  (permuter on US targets): a tools/ change, so prove it in a batch.
- 11-26 23:20Z us18 MERGED: JP 3,704, 0 failed claims, US 3,724 / 98.58% (+8), PROOF BASE 67e695be. us19 RUNNING:
  2500e82c (s2, replaces f658a232; +KPutsPlconClear, KPutsClear) 41487776 4259fac5 9729b508 81d5c4f8 38943cb7 (trial merge clean).
- 11-26 23:28Z us19 MERGED: JP 3,704, 0 failed claims, US 3,732/3,737 / 99.55% (+8), PROOF BASE 5bd2b7bc. Nothing in flight.
  The 23:23Z line's "us19 RUNNING" part is done; the open rows it lists stand (5 US functions left).
- 11-26 23:23Z THIS MAIN THREAD STOPS (234k total, weekly 64%). us19 RUNNING (bash chain, started 23:21Z, ~15 min): when
  .git/dw2-ledger/region_us.json shows commit = us19 refresh and status_commit_unmerged, check lost == [] and JP 0 failed claims in
  local-runtime/us2/proof_us19.log, then `git merge --no-ff` that status commit + `python -B docs/wf/merge_all.py --set-base` it.
  If the chain died, rerun the us19 command (list above). Open US rows after us19 (lane trials): s8 PutKanji, s6 MKNJ_DrawName,
  s3 Write2048 trio (permuter on US targets once 38943cb7 is merged); s7 and s2 have no rows. One cycle_loop watcher runs (pid 28948
  since 19:14Z); main commits on main are docs/us_owners/docs/wf only, tools/ changes go through chain batches.
- TOOL TODO from s6: verify_all merges bindings_us per key; a bindings_us with section_ranges for a section already derived under
  `sections` makes mips_reloc raise "also bound by sections": drop that section from the derived `sections` when the override names it.
- 067_stage_init + 071_gagedisp went to s8 at 21:40Z (us_owners). main's s4 helper never reported; its uncommitted draft in
  worktrees/s4 is only a reference for s8 (do not prove it separately).
- Daniel 21:36Z: the future PC port renderer will be Vulkan (memory dw2-pc-port).
- This main thread stopped at about 220k total (fresh main next; restart cycle_loop.py).
- 11-26 23:40Z fresh main thread. No cycle_loop was running (pid 28948 gone): watcher restarted. Guest inodes were 98% (ALERT 23:14Z):
  main removed 17 of its own merged fp_* proof dirs in dw2-cache/main (kept fp_fc9789f4 = us19 proof), now 86%. Helper 'uslink' (worktree s5,
  branch main-uslink from 3bb67fd9, guest wt/s5 + dw2-cache/main/uslink): link_build --region us + US inline copies + rehearsal at 3,732
  with --allow-partial. Open US rows: s8 PutKanji (f265ad1a, migrated, US rewrite next), s6 MKNJ_DrawName (e7d584e7 WIP), s3 Write2048 trio.
- 11-26 23:5xZ uslink DONE: branch main-uslink a0fef8ec (worktree s5; tools/link_build.py --region, verify_all region_unit_bindings(),
  inline_copies.py --region, config/regions/us/inline_copies.json 332 copies, run_link_build.ps1 shares SLUS_200.79, 2 tests, LINKING.md).
  JP --plan identical. US rehearsal at 3,732 (--allow-partial): SLUS_200.79 SHA-identical, retained .text = 7,244 B zero padding + the 5
  open rows. Prove it in the next chain batch (tools/ change). Official US link at 3,737: run_link_build.ps1 ... -BuildArguments
  @('--region','us','--out','build/link','--jobs','6') (no --allow-partial); verify_link.py hardcodes SLPM_620.05 (use SLUS_200.79).
  us20 RUNNING (23:41Z): s8 d6636379 (PutKanji).
- 11-26 23:57Z us20 MERGED (d58371ac): JP 3,704, 0 failed claims, US 3,733/3,737 / 99.58% (+1 PutKanji), PROOF BASE ae103497.
  us21 RUNNING: main-uslink a0fef8ec (US link mode). verify_link.py takes an optional 3rd arg (ELF name, e.g. SLUS_200.79).
- 11-27 00:12Z us21 MERGED (1daa0e60): US link mode on main (JP 3,704, 0 failed claims; US 3,733 unchanged), PROOF BASE 05fec9ed.
  Nothing in flight. Waiting on s6 MKNJ_DrawName and s3 Write2048 trio; at 3,737 run the official US link (line 23:5xZ).
- 11-27 00:52Z us22 MERGED (fad64415, MKNJ_DrawName s6 f01e4103): US 3,734. 01:03Z us23 MERGED (59353c5a, Write2048 trio s3 530a52af,
  matched by Fable f1 08cb1f6a): JP 3,704, 0 failed claims, US 3,737/3,737 (100%), PROOF BASE a3a070b7. Official US link RUNNING
  (01:05Z, mainscratch synced to 59353c5a; logs local-runtime/link/uslink_official.log/.err). Then verify_link.py SLUS_200.79 ORIG OUTDIR SLUS_200.79.
  Daniel 00:48Z: after the US link, Opus sessions match all of EU (SLES_500.57). Helper 'euprep' (worktree s5, branch main-eu1) builds
  config/regions/eu, region.h guard plan, EU baseline, eu_queue/eu_owners for s2 s3 s6 s7 s8; main then proves (JP + US exact) and hands
  the TU sets to the coordinator.
- 11-27 01:15Z OFFICIAL US LINK DONE (link-20261127-010306-8675076c, main 59353c5a): SLUS_200.79 SHA-identical (bf00877b), 3,737 + 332
  copies, verify_link 0 differing bytes, retained .text zero padding only; LINKING.md updated. Guest copy deleted (archived on PC).
  euprep part 1 DONE: main-eu1 94049363 (on fad64415): region.h DW2_REGION_EU 2, config/regions/eu, region.py name matching, 36 US-only
  sidecars functions_eu, status/eu baseline 3,268/3,737 (69.69% B), eu_queue/eu_owners (469 rows; s2 78, s3 134, s6 92, s7 81, s8 84).
  euprep part 2 RUNNING (same branch): gate step 8 / rtry / cycle EU, wt/maineu, bindings_eu for 8 US-only units. When it reports:
  chain.sh us24 <tip> (JP full + US proof), merge, set-base, then region_proof.py --region eu --commit, merge status/eu, then give the
  coordinator each lane's TU set (from eu_owners.tsv) for briefing. Guest inodes 88% after main's pruning (s2 156k, compiler-research 115k).
- 11-27 01:4xZ euprep part 2 DONE: main-eu1 a848f166 (merged main 476af5bc). rtry --region repeatable (default: every region with a
  status ledger), gate --region-base REV; gate step 8 / check_changed / cycle / region_proof already loop over config/regions/<r> with a
  ledger, so EU joins on merge (guest wt/maineu set up). bindings_eu: save_comalgo, scenario_load_stage_status, MMcSave2Game0/2 now EU
  MATCH (465 EU rows left); functions_eu removed from 9 US-only units that differ in EU (still eu_queue us-only rows). Stray FAIL row
  in gates.jsonl (session s5, head 6c064f24, throwaway). us24 RUNNING: chain.sh us24 a848f166. After it: merge status commit (or the
  refresh commit if US unchanged), set-base, then `python -B docs/wf/region_proof.py --region eu --commit --rev HEAD-ish` (status/eu is
  stale, from d1534070), merge it, then send the coordinator the lane TU sets from docs/census/eu_owners.tsv.
- 11-27 01:30Z us24 MERGED (bc7a701b): EU setup on main (JP 3,704, 0 failed claims; US 3,737 unchanged). First EU proof merged:
  EU 3,272/3,737 (69.88% B), PROOF BASE 8e6e676a. Lane TU sets posted in main's thread 01:2xZ (eu_owners.tsv, 465 rows; s2 78,
  s3 133, s6 89, s7 81, s8 84). Daniel 01:23Z: five lanes on EU; coordinator briefs them. Main: prove EU lane tips in batches with
  chain.sh (it runs the US proof only; then run region_proof.py --region eu --commit --rev <refresh> under withlock and merge both
  status commits), or extend chain.sh with the EU step. Weekly 67%.
- This main thread stops at about 215k (cap 225k). Fresh main next: nothing in flight; check for cycle_loop.py (Get-CimInstance Win32_Process, it was this thread's background task since 23:40Z) and start one only if none runs.
- 11-27 01:45Z fresh main thread (EU). cycle_loop watcher already runs (pid 31092 since 23:37Z): not restarted. EU batch tool:
  `bash "/f/Claude Decomps/DW2/local-runtime/eu/chain.sh" LABEL TIPS` = candm, JP full proof, refresh, US proof, EU proof on the US
  status commit; its last line "merge: C" is the one commit to `git merge --no-ff` + `merge_all.py --set-base`. Logs local-runtime/eu/.
  region.h DW2_FRAMES(n)/PAL_SCALE(x) on branch main-eumacros, region-conditional (n*5/6, x*1.2f in EU; n, x in JP/US), same as s2's
  #ifndef PAL_SCALE copy. eu1 RUNNING (01:58Z): main-eumacros 10f78f4f (s3 044_kanji.h) bc9ad96b (s8, incl 673fd140/9299f8c9 and
  047_option.h) c9524e83 (s6-eu-headers, 053_ending.h) 02d68a26 (s7, 029/034/058/060 headers) a9deece4 (s2) 1b9f27a1 (s3); trial merge clean.
- 11-27 02:12Z eu1 MERGED (613d944f): JP 3,704, 0 failed claims; US 3,737; EU 3,463/3,737 (84.85% B, +191). PROOF BASE 2e9121f5.
  local-runtime/eu/candm.py adds `ours:REV` (merge with -X ours) and `keep:PATH` (PATH back to main's blob in one more commit).
  eu2 RUNNING (02:20Z): 2ff6c5b9 (s2) 33c77ad7 (s3) 39adf4e3 (s3a kanji, ungated) ours:main-s6reapply (matching-s6 c7f643bc + reapply of
  its revert 62f7a1dc, Update__9CEffect2D migration 0x2ceca0) 8a670ff0 (s6b) 193cfc1b (s7, 010_motion.h 066_gameflow.h) 2018f62a (s8)
  keep:src/game_c/053_ending/still_gtmake.c (s6 had the same guard twice: 2936294b on main, 912fa62f on s6b).
- 11-27 02:36Z eu2 MERGED (2807c4a9): JP 3,704, 0 failed claims; US 3,737; EU 3,677/3,737 (95.43% B, +214). PROOF BASE 38e56e0d.
  Gate bug found: check_changed refused every gate once one src/ sidecar had "check": [] (058 SetMovingPre, migrated legacy slot unit);
  fix main-ccfix (refuse only a selected unit). s6-tool-rangealign af3a6427 reviewed: section_ranges per-range alignment from the
  compiler's .align (named symbols only; --keep-asm only for units whose region bindings use section_ranges). eu_owners: s2 -> s8
  024/079/135/255/256/091/096 (eca6ceac), 021 -> s7 and 054 -> s8 (af1e8db6). eu3 RUNNING (02:37Z): main-ccfix a6f6bf7a (rangealign +
  control_cont_proc) 4265c8c8 f53083c0 (s6b, 050_memcard.h) 51d5e9a6 (s8, 024_ddinit.h 255_vobuf.h) 87d9540f (s3) 9985f22b (s7).
  eu4 next: matching-f1 070eb580 (Fable: KPutsStandard a9aa3811 for s3, __8CGrayOutii 763d7f38 for s7) + newer tips.
- 11-27 03:10Z eu3 MERGED: JP 3,704, 0 failed claims (JP proof 651 s); US 3,737; EU 3,708/3,737 (96.94% B, +31). PROOF BASE 1307c8f3.
  Gate fix + section_ranges --asm checker on main: lanes re-gate. eu4 RUNNING (03:12Z): 9d930761 (s2) theirs:af8091f7 (f1: GrayOut ctor,
  KPutsStandard, SetupObjects, StageClear; theirs: = f1's note wins the KPutsStandard.unit.json note conflict) a0386e11 (s6) 6773b94e (s7)
  89762ab8 (s8). When local-runtime/eu/chain_eu4.out shows "merge: C" + exit 0: `git merge --no-ff C`, `merge_all.py --set-base C`.
  Open after eu4 (lane reports): s6 TITLE_Init (Fable), s7 set_motion_effect, s2 SMES_StartMess / STGTL_MoveDraw (maybe done in 9d930761).
  Then: EU link (run_link_build.ps1 -BuildArguments @('--region','eu','--out','build/link','--jobs','6'); needs config/regions/eu
  inline_copies.json like the US one, and verify_link.py ... SLES_500.57). FR/DE prep is Daniel's call (coordinator asked 03:12Z).
- THIS MAIN THREAD STOPS after merging eu4 (about 260k total, weekly 75%). cycle_loop watcher pid 31092 still runs (not this thread's).
- 11-27 03:38Z eu4 MERGED: JP 3,704, 0 failed claims; US 3,737; EU 3,732/3,737 (99.48% B, +24). PROOF BASE 7dc5f542.
  Open EU rows: s7 set_motion_effect (WIP on matching-s7), s8 SMES_ActOutMess (922b4ea0), s2 SMES_StartMess + STGTL_MoveDraw (862fe70a,
  gated), s6 TITLE_Init (f1 parked at 2, notes on matching-f1 50f7b948). eu5 RUNNING (03:39Z, started by the stopping thread):
  862fe70a 922b4ea0. FRESH MAIN: when local-runtime/eu/chain_eu5.out ends "merge: C" + "exit 0", `git merge --no-ff C` and
  `merge_all.py --set-base C` (expect EU 3,735). If it died, rerun: bash local-runtime/eu/chain.sh eu5 862fe70a 922b4ea0. Then Next -6
  (EU link, then FR/DE prep). cycle_loop watcher pid 31092 runs (check it with Get-CimInstance Win32_Process).
- 11-27 03:31Z fresh main thread (watcher pid 31092 kept). eu5 proof passed (JP 3,704, 0 failed claims; US 3,737; EU 3,735, status
  961bb2dd) but NOT merged: the 03:5xZ cycle merged s2 862fe70a, s6 4d2aa789, s7 68a5d4af, s8 0a69c5f9 itself (main 18dd7942, EU 3,734).
  FR/DE PREP DONE on branch main-frde 5678b330 (worktree s5): region.h FR 3 / DE 4 (== rule), config/regions/fr|de, 33 region-only
  sidecars with functions_fr/de, inline_copies.json for eu/fr/de (tools/inline_copies.py REGION_OVERRIDES), baselines status/fr
  3,548/3,737 (84.66% B) and status/de 3,534/3,737 (83.94% B), fr/de_queue + owners (local-runtime/frde/mkqueue.py, baseline.py).
  ELFs in decomp/inputs/extracted, worktrees/s5 and guest full158/checkout/inputs/extracted. Lane file sets sent to the coordinator 04:3xZ.
  eu6 RUNNING (04:25Z): `bash local-runtime/eu/chainx.sh eu6 922b4ea0 main-frde 05f4c6f1` (chainx = chain.sh + FR and DE proofs;
  out local-runtime/eu/chain_eu6.out). When it ends "merge: C" + "exit 0": `git merge --no-ff C`, `merge_all.py --set-base C`.
  set_motion_effect: divnop-1104 trial still EU MISMATCH @0x168 (s7 keeps it). Next: EU link at 3,737 (inline copies now on main-frde).
- 11-27 05:00Z eu6 MERGED (967f5c94): JP 3,704, 0 failed claims; US 3,737; EU 3,736/3,737 (99.80% B); first FR 3,551/3,737 (84.88% B)
  and DE 3,537/3,737 (84.17% B) proofs. PROOF BASE 0b56dd87. status/fr|de are on main now, so lane gates and the cycle cover FR/DE.
  eu7 RUNNING (05:00Z): `bash local-runtime/eu/chainx.sh eu7 main-sector 620d7af9 6d018c86 bf3a960a` (out local-runtime/eu/chain_eu7.out;
  about 45 min). main-sector b9b7210e = region.h DW2_SECTOR(n) (FR +0xf2c, DE +0xe44; s6's DW2_FRDE_SECTOR dropped, coordinator's call)
  + fr/de_owners moves (s2 -> s3 stgclear0_init DE, StageClear FR/DE; s2 -> s8 SMES_ActOutMess FR/DE). s2 620d7af9 (068/074/... FR/DE),
  s6 6d018c86 (060_briefing.h BRI_BASE +0x900 FR/DE, 053_ending.h, contains s3 fb379552 and the 081 re-profile), s7 bf3a960a (050_memcard.h,
  072_mainknj.h, 071_gagedisp.h; 48/50 FR and DE). s7's newer eb2597b4 only merges main on top of bf3a960a: nothing to add.
  When it ends "merge: C" + "exit 0": `git merge --no-ff C`, `merge_all.py --set-base C`. Open after eu7 (lane reports): EU set_motion_effect
  (s7, last EU row), DE set_butaijyoho (s6, parked at 65), s3's two s2 rows, s8's SMES_ActOutMess FR/DE, s8's own FR/DE tip. Then the EU
  link (Next -6 a; inline_copies.json for eu/fr/de is on main now). This thread stopped at about 265k total, weekly 82%.
- 11-27 05:35Z eu7 MERGED (main 0009146f, status 4ed2b541): JP 3,704, 0 failed claims; US 3,737; EU 3,736/3,737 (99.80% B);
  FR 3,686/3,737 (96.23% B, +135), DE 3,679/3,737 (95.89% B, +142). PROOF BASE 4ed2b541. Watcher pid 31092 had exited (04:10Z ALERT
  line, guest inodes 94%); cycle_loop restarted by this thread at 05:08Z. s3 9833c906 was already in eu7 (via s6 6d018c86), s7 eb2597b4
  adds nothing. eu8 RUNNING (05:36Z): `chainx.sh eu8 da1510a0 d0550637` (s3a StageClear FR/DE 410607d8; s8 FR/DE tip d0550637 incl
  054_charsel.h and 047_option.h header commits; candidate 287bfd28 merged clean). Out local-runtime/eu/chain_eu8.out.
- 11-27 06:10Z eu8 MERGED (67273612, status ebf0e4ca): s3a 410607d8 + s8 d0550637; FR 3,720 (98.74% B), DE 3,717 (98.82% B).
- 11-27 06:45Z eu9 MERGED (96f53323, status 90801de7): matching-f2 f4fb5d24 (Fable: set_motion_effect EU/FR/DE, DE stgclear0_init,
  DE set_butaijyoho, source-only, owners' claims): EU 3,737/3,737 (100.00% B), FR 3,721 (98.94%), DE 3,720 (99.31%).
- 11-27 06:52Z OFFICIAL EU LINK DONE (run link-20261127-065211-542ea17d): SLES_500.57 SHA-256 identical (189d8b47...), 3,737 functions
  + 336 inline copies, retained .text zero only (verify_link.py inputs/extracted/SLES_500.57 OUTDIR SLES_500.57; verify_link_eu.json in
  the run dir). Fixes on main: run_link_build.ps1 shares SLES_500.57/58/59 (092d5e91); link_build set_region sets verify_all.REGION
  (c8e40b51; without it build() kept no .s for units whose only section_ranges are in a region sidecar, so EU control_cont_proc failed
  the .rodata range alignment check). LINKING.md 815d7107. reports/linking-latest.json NOT updated (gitignored, by hand).
- 11-27 07:24Z eu10 MERGED (90683532, status 4cf1d4bd): matching-f2 1b5071ca (FR set_pc_pos, pad_charsel, set_charsel, draw_charsel
  France-only FAKEMATCH, no asm). JP 3,704, 0 failed claims; US 3,737; EU 3,737; FR 3,725/3,737 (99.41% B); DE 3,720/3,737 (99.31% B).
  PROOF BASE 4cf1d4bd. No unmerged lane commits at 07:25Z (s2 s3 s3a s6 s7 s8 f2 all 0). Open rows (status/<r>/ledger.json state todo):
  FR 12 = scenario_load_stage_status, OptionEditMessagePutSub, InpYNPutFadeIn, cs_set_rgb0, stagesel_main_loop, set_menu_VS, set_j_gun,
  moving_cut_disposal, set_BriLoopMoji, g_stage_name, stgclear0_set, stgclear0_draw; DE 17 = the same 11 non-068 names + g_draw_mode_moji_vifgt
  + stgclear0_set/0_draw/1_draw/2_draw/3_set/3_draw. Next: batch the lane tips with chainx.sh (eu11...), then FR and DE links at 3,737:
  run_link_build.ps1 -GuestSource 'wt/mainscratch' -GuestCache 'dw2-cache/main' -BuildArguments @('--region','fr','--out','build/link','--jobs','6')
  (then 'de'), verify_link.py inputs/extracted/SLES_500.58|59 OUTDIR SLES_500.58|59, LINKING.md. Pipe the wrapper to Out-File, never 2>&1.
  cycle_loop restarted 05:08Z by this thread (background task of this session; check with Get-CimInstance for cycle_loop.py).
  Weekly 85% at 07:25Z; this thread stops at about 225k.
- 11-27 07:55Z eu11 MERGED (af4ef64f, status 4f88c425): s8 1b9bc804; FR 3,728, DE 3,723.
- 11-27 08:30Z eu12 MERGED (07e9195f, status cd983691): s3 dbdfa4f2 (068) + f2 34ce188d (046/051/060). JP 3,704 (0 failed claims),
  US 3,737, EU 3,737, FR 3,737/3,737 (1,204,136 B, 100%), DE 3,737/3,737 (1,203,904 B, 100%). PROOF BASE cd983691.
- 11-27 08:31-08:43Z OFFICIAL FR AND DE LINKS DONE: SLES_500.58 (run link-20261127-083110-50ebf051) and SLES_500.59 (run
  link-20261127-083706-087cd7f5) SHA-256 identical, 3,737 + 336 inline copies each, retained .text zero only (LINKING.md).
  ALL FIVE REGIONS MATCHED AND LINKED. Open for a fresh main: reports/linking-latest.json (gitignored, by hand) if wanted; the
  closing audit items in Next 4; whatever Daniel picks next (PC port memory dw2-pc-port, DW3). This thread stopped here (~210k, weekly ~87%).
## Next

-6. OPEN JOB (Daniel, via the coordinator 11-27 03:15Z: "yes to France and Germany after Europe"). FR (SLES_500.58) and DE
   (SLES_500.59) were both built from the EU build as siblings (memory dw2-regions: EU->FR 91.4%, EU->DE 90.8% of bytes unchanged or
   address-only). Start it once EU is at 3,737; FR/DE prep can run next to the EU link. The EU recipe to copy is main-eu1 (part 1 94049363,
   part 2 a848f166, merged in us24 bc7a701b): `git show --stat` both before starting.
   a. EU close-out first: the last EU rows (lane reports), then the EU link. config/regions/eu has no inline_copies.json yet (the US one
      came from tools/inline_copies.py --region us). Run run_link_build.ps1 -BuildArguments @('--region','eu','--out','build/link','--jobs','6')
      and then verify_link.py ... SLES_500.57.
   b. include/region.h: DW2_REGION_FR 3 and DW2_REGION_DE 4, and widen the #error check. Every existing guard is `>= DW2_REGION_US/EU` or
      `< DW2_REGION_EU` (checked 03:15Z: no == or != guards), so FR and DE take the EU side with no source edits. A French- or German-only
      change nests like this: `#if DW2_REGION == DW2_REGION_FR ... #elif DW2_REGION == DW2_REGION_DE ... #elif DW2_REGION >= DW2_REGION_EU`
      (EU code) `... #elif >= US ...`. Write that rule into region.h's comment and into WORKFLOW_V2 "Region work". DW2_FRAMES/PAL_SCALE
      use `>= EU`, which is right for both (PAL).
   c. config/regions/fr and de: region.json (region, title "Dynasty Warriors 2 (France)"/"(Germany)", elf inputs/extracted/SLES_500.58/.59,
      sha256 of each, define DW2_REGION=3/4, parent "eu"), and functions.csv from each symtab (the same region.py step euprep used for eu).
      Copy the ELFs from F:\Claude Decomps\DW2-regions\France and \Germany into inputs/extracted/ (gitignored) in root, in every
      worktree that runs rtry, and in the guest checkouts (wt/main*, wt/<lane>). Set up guest wt/mainfr and wt/mainde the way wt/maineu was.
   d. Baselines: region_proof.py --region fr --commit, then --region de (each about 7 min), merge the status commits. Expect about 90%
      exact each, since most EU guards carry over. Units whose bindings cannot be derived (progress.json region.binding_problems) get
      sidecar bindings_fr/bindings_de. Text data moves between the languages, so expect many .rodata/.data overrides in 044_kanji,
      047_option, 060_briefing, 046_situmes and 053_ending.
   e. Queue and owners: fr_queue/fr_owners and de_queue/de_owners the way eu_queue/eu_owners were made. Give each TU's FR and DE rows to
      the SAME lane (one guarded edit serves both), split by bytes over s2 s3 s6 s7 s8. Post the TU sets to the coordinator.
   f. chain.sh: add fr and de proofs after eu (local-runtime/eu/chain.sh, same chaining: each status commit on the previous one). gate
      step 8, rtry, cycle and region_proof already loop over every config/regions/<r> that has a status ledger, so check that after b-d.
   g. Proof cost per batch grows by about 15 min (two more region proofs). Keep batches large.

-5. OPEN JOB (Daniel 11-26 15:33Z): US matching now (state: see the 17:44Z-18:10Z State lines). TU helpers (brief
   local-runtime/us2/tu_helper_brief.md, one per worktree s4/s5) find the US struct/constant differences; main commits the guarded header, full JP proof (pin15 proof.py), refresh,
   merge, set-base; the cycle then runs the US proof. Then per-row helpers in s4/s5 (rtry.py, gate, record).
-3. OPEN JOB (Daniel 11-26 08:01Z): when KMakeSp merges (3,704/3,704): main-link-copies is already on main (08:38Z), so: full proof
   of main (local-runtime/pin15 proof.py main), refresh.py, merge --no-ff, merge_all.py --set-base. Then the official
   link: `docs\local\run_link_build.ps1 -GuestSource 'wt/mainscratch' -GuestCache 'dw2-cache/main' -BuildArguments
   @('--out','build/link','--jobs','6')` after vm.sync('mainscratch','main') (no `*>&1` in PS 5.1). Expect 3,704 + 332 copies,
   retained .text = zero padding only. Update reports/linking-latest.json and LINKING.md's Outputs section; tell the coordinator.
   Then US: Daniel's go-ahead is given; plan in F:\Claude Decomps\DW2-regions\DW2_region_port_estimate.md (one tree, region
   guards, per-region ledgers from SLUS_200.79's symtab, --region in check/verify/link). Proposed to the coordinator 08:50Z.
-4. US tooling (branch main-us1 82350b25, see State 14:50Z): DONE up to the queue (region.py fixes, region.h, define plumbing,
   tests, JP + US proofs, status/us, us_queue.tsv). Left, in order: (a) after the JP link, merge main-us1 (git merge --no-ff; it
   touches tools/ and include/, so full-prove the merge commit as usual unless main is unchanged in tools/include since f5e5dda3);
   (b) a region step for lanes: gate.py --region us (US check of the changed units: verify_all needs a unit filter, e.g.
   --only-source PATH) and cycle.py running the US proof after merges, a US proof base; (c) owners for US rows (by TU: 044_kanji,
   047_option, 050_memcard, 060_briefing, 046_situmes hold most bytes); (d) link_build --region us. Units whose US bindings cannot be
   derived (progress.json region.binding_problems) take a sidecar `bindings_us` file.

-2. DONE 04:58Z (see State): patch 17 v2 pinned; s3 told through the coordinator. Branches main-pin17 and main-pin17-cand kept as markers.
-1. DONE 02:48Z (see State). Was: OPEN JOB (coordinator 11-26 02:31Z, s3 r45, approved under decision 10 and the standing approval): patch 16, opt-in cc1 where an
   empty-template asm (`__asm__("" : ...)`, zero bytes) takes no issue slot in sched2. s3's rows OMakeMsgVifgt 12, Ls5Make 17,
   SetGraphicMode 52 have the right sched1 order pinned; the empty asm steals a sched2 slot. s3 tip 1a0848d9 (fresh s3 thread).
   Plan: in the 990721 tree's haifa-sched.c, where schedule_block decrements can_issue_more for a scheduled insn, skip the decrement
   (and give it no function-unit blockage/latency if that is where the slot goes) when the insn is an asm whose template is "" (ASM_INPUT
   "" or ASM_OPERANDS with an empty template, inside a SET or PARALLEL). Write it as
   local-runtime/pin15/ee-gcc-src/patches/16-sched-empty-asm.patch, add a build_variant.sh variant (divs-1104 + 16, profile name e.g.
   2.9-ee-990721-divnop-1104-easm; cc1 and cc1plus), build in guest scratch /home/dw2/dw2-cache/main/rt16, register it in tools/compile.py's
   variant table (hash), link it in every /home/dw2/wt/*/tools/ee-gcc-variants (as for patch 15). Checks: s3's three drafts in s3's guest
   scratch improve; every exact unit that contains an empty asm compiles the same `.s` on it (none should be on it; grep src for `asm("" `);
   full proof (local-runtime/pin15 proof.py / refresh.py), merge, set-base, tell s3 via the coordinator. Record a section in
   status/toolchain_b.md (patch 16, reconstruction under decision 10, not historical) and a line in WORKFLOW_V2 decision 10.

0. Done 22:40Z: the mips.md sweep is recorded (notes_graft_991111.md). Nothing pinned; no more 991111-01 grafts to try. Mslt is byte-neutral
   (the toolchain thread's "177 exact units change" was `.s` text only). guest ~/dw2-cache/tcid is the toolchain thread's scratch: main deletes nothing there.
1. Keep `cycle_loop.py` running in the background (start it again after every exit; it also exits after a cycle that main ran by hand
   when a lane report changed in between).
2. On a full-proof request or a header/tool merge: the procedure in State (local-runtime/pin15 proof.py, refresh.py). Proof base: see State (17d line).
3. After the lanes move rows: rescore.py start/collect, queue.py, owner scores.
4. Closing audit only: the mixed TUs (docs/census/uniform_1125.tsv), `docs/census/notes_combo_cc1.md`.
5. Check `mcp__ccd_session_mgmt__get_usage` (context, self) after every finished job: cap 225k total.
6. Do not `cd` into a lane worktree (it moves the session's working directory there); use absolute paths and `git -C`.
