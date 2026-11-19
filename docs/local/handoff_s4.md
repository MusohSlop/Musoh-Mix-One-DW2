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

- Round: 1 (not started)
- Claims in hand: none
- Tried and parked: none
- Levers that worked: none yet
