# Handoff: s3

Session s3 works in `F:\Claude Decomps\DW2\worktrees$1` on branch `matching-s3`, guest checkout
`/home/dw2/wt/s3`, guest scratch `/home/dw2/dw2-cache/s3/`. Read `docs/WORKFLOW_V2.md` and `AGENTS.md` first.

## Lane

mid (score 11-50), fresh rows first; then deep. Rewrite plainly from the listing when an old draft is far; 30-minute cap per row.

## Start

1. `python -B docs/wf/claim.py whoami` must print `s3`.
2. `python -B docs/wf/vm.py setup` once, then `python -B docs/wf/claim.py next --lane mid --n 3`.
3. Work each claim under its cap, install MATCHes, commit, `docs/wf/gate.py`, then `gate.py --record`.

## State (update every round)

- Round: 1 (not started)
- Claims in hand: none
- Tried and parked: none
- Levers that worked: none yet
