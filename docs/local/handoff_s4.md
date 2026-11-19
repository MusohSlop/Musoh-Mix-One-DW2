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

- Round: 3 (round 2 gated and recorded at efaf71cd: 0 new exact; round 1 at d83a19ce)
- Claims in hand: see `claim.py who`; round 3 claims taken after this note
- Tried and parked: set_interpolate_motion 80->23; OCommandMsgOnOff 188->150; Create__8CTexturePUI80b 67->22;
  army_data_calc 64->1 (ONE commuted addu at 0xa0, snapshot army ptr init; 8-min permuter no gain);
  AddStripSpr__9CEffect2DPUiUi 125->50 (store-form climber plateau); Update__9CClothObj 199 unchanged
  (loop shapes, shared temps all worse; goto loops lose loop notes, 1900+).
  Each sidecar has an `s4_*` key listing what was rejected.
- Levers that worked: function-scope shared float temp reused as a call argument elsewhere gets that
  arg register's preference (f12); SDK SCE_GS_SET_PRIM macro instead of a typed helper restores OR-constant
  grouping; bitfield stores in the sibling's order (DBP, DBW, DPSM) via a field view; for loop instead of
  guarded do-while flips counter/giv registers.
- Indexing an array inside a loop (maindata.army[side^1][k]) instead of a walked pointer lets loop.c
  rematerialize a base the way the original does; ternary polarity (x==0?b:a) flips movz/movn.
- Mixed *pkt++ / pkt[k]=..;pkt+=n store groups steer packet givs (scratchpad ass_climb.py climbs them).
- Permuter: tools/permute.sh FUNC trial.i DIR flags; run /home/dw2/tooling/permuter/.venv/bin/python
  .../decomp-permuter/permuter.py DIR -j6 under timeout; never pkill with a pattern that matches the ssh line.
- Tools: scratchpad gt.py/gb.py (guest batch compile + diff, `/home/dw2/dw2-cache/s4/gb.py UNIT VARIANTS.json TAG`);
  write variant sources with newline='
' (Windows Python writes CRLF otherwise).
