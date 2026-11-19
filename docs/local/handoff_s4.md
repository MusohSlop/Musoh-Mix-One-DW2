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

- Round: 2 (round 1 gated and recorded at d83a19ce: 0 new exact, 3 rows improved)
- Claims in hand: army_data_calc (64), Update__9CClothObj (199), AddStripSpr__9CEffect2DPUiUi (125)
- Tried and parked (round 1): set_interpolate_motion 80->23 (final 3-axis loop regs/schedule left);
  OCommandMsgOnOff 188->150 (command/cell regs, type-word load reg, case-10 order);
  Create__8CTexturePUI80b 67->22 (1840/1848: CLUT loop-top header reload vs counter regs, last-loop +80 order).
  Each sidecar has an `s4_*` key listing what was rejected.
- Levers that worked: function-scope shared float temp reused as a call argument elsewhere gets that
  arg register's preference (f12); SDK SCE_GS_SET_PRIM macro instead of a typed helper restores OR-constant
  grouping; bitfield stores in the sibling's order (DBP, DBW, DPSM) via a field view; for loop instead of
  guarded do-while flips counter/giv registers.
- Tools: scratchpad gt.py/gb.py (guest batch compile + diff, `/home/dw2/dw2-cache/s4/gb.py UNIT VARIANTS.json TAG`);
  write variant sources with newline='
' (Windows Python writes CRLF otherwise).
