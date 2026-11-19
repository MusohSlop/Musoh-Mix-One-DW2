# Handoff: s4

Session s4 works in `F:\Claude Decomps\DW2\worktrees$1` on branch `matching-s4`, guest checkout
`/home/dw2/wt/s4`, guest scratch `/home/dw2/dw2-cache/s4/`. Read `docs/WORKFLOW_V2.md` and `AGENTS.md` first.

## Lane

far (score 51-200), most bytes per point first; then deep. 45-minute cap per row unless the score is still falling fast.

## Start

1. `python -B docs/wf/claim.py whoami` must print `s4`.
2. `python -B docs/wf/vm.py setup` once, then `python -B docs/wf/claim.py next --lane far --n 3`.
3. Work each claim under its cap, install MATCHes, commit, `docs/wf/gate.py`, then `gate.py --record`.

## State (update every round)

- Round: 6 next. Round 5 (10:51-11:05Z): 0 new exact; g_EventSetCinemaScope 86->83; parked with notes
  default_data_revision 64, player_isolation_check_and_mes 62, _SetDispPosAll 61, check_wall_and_breakable 77,
  set_leader_name 81, CalcMcSize 87. MATCHES: army_data_calc, calc_block_cnt.
- Earlier parks (s4_* sidecar keys): set_interpolate_motion 23 and AddStripSpr 50 (profiles no exact sibling
  uses); OCommandMsgOnOff 150; Create 22 (C++); Update__9CClothObj 199; set_motion_effect 109;
  OpenGobjectFile/CheckInvolve (disallowed -fno flags); SetULine 60; KPutsLoop 66.
- Permuter perm-cin (-j2, 20 min) may still be running; check output-* before reusing the dir.
- Effort: Daniel wants s4 at xhigh for a few rounds; the session cannot raise its own effort, so main or
  Daniel sets it.
- Before claiming: check the unit profile is used by an exact same-TU unit (queue rows are not filtered).
- Levers that worked: function-scope shared float temp reused as a call argument elsewhere gets that
  arg register's preference (f12); SDK SCE_GS_SET_PRIM macro instead of a typed helper restores OR-constant
  grouping; bitfield stores in the sibling's order (DBP, DBW, DPSM) via a field view; for loop instead of
  guarded do-while flips counter/giv registers.
- Indexing an array inside a loop (maindata.army[side^1][k]) instead of a walked pointer lets loop.c
  rematerialize a base the way the original does; ternary polarity (x==0?b:a) flips movz/movn.
- Mixed *pkt++ / pkt[k]=..;pkt+=n store groups steer packet givs (scratchpad ass_climb.py climbs them).
- Permuter: tools/permute.sh FUNC trial.i DIR flags; run /home/dw2/tooling/permuter/.venv/bin/python
  .../decomp-permuter/permuter.py DIR -j6 under timeout; never pkill with a pattern that matches the ssh line.
- fold_truthop merges `!(v&1)||!(v&2)||!(v&0x80)` into one mask test: write separate goto tests, but
  not inside an inline helper (labels keep address-taken locals in memory).
- After main moves proof_base, `git merge main` into matching-s4 before gate.py.
- Tools: scratchpad gt.py/gb.py (guest batch compile + diff, `/home/dw2/dw2-cache/s4/gb.py UNIT VARIANTS.json TAG`);
  write variant sources with newline='
' (Windows Python writes CRLF otherwise).
