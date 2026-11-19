# Handoff: s5

Session s5 works in `F:\Claude Decomps\DW2\worktrees$1` on branch `matching-s5`, guest checkout
`/home/dw2/wt/s5`, guest scratch `/home/dw2/dw2-cache/s5/`. Read `docs/WORKFLOW_V2.md` and `AGENTS.md` first.

## Lane

donor: rows with 3+ exact siblings of the same name family in the TU (scenario_*, GDISP_*, OptionOp*, msSe*, AddChunk* ...). Copy the closest exact sibling's source and rewrite only where the listings differ. Then near.

## Start

1. `python -B docs/wf/claim.py whoami` must print `s5`.
2. `python -B docs/wf/vm.py setup` once, then `python -B docs/wf/claim.py next --lane donor --n 3`.
3. Work each claim under its cap, install MATCHes, commit, `docs/wf/gate.py`, then `gate.py --record`.

## State (update every round)

- Round: 1 (not started)
- Claims in hand: none
- Tried and parked: none
- Levers that worked: none yet
