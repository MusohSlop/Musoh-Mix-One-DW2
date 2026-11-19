# Handoff: s2

Session s2 works in `F:\Claude Decomps\DW2\worktrees$1` on branch `matching-s2`, guest checkout
`/home/dw2/wt/s2`, guest scratch `/home/dw2/dw2-cache/s2/`. Read `docs/WORKFLOW_V2.md` and `AGENTS.md` first.

## Lane

tool, then near. First the toolchain rows: short-loop patch 06 for InitDispList, InitDispData, init_event_motion and InitSelectCharaModels (build in the guest from tools/ee-gcc-src, pin it as an opt-in profile, regression-check every exact function of TUs 009 010 011 017 024 025 041 049 055 056 before using it); the tail-call condition probe for kpmDispSetTags and kpmDispCreate (53 exact 990721 functions end in a tail call, so look for the source shape that blocks it); the InitFaceAnim loop NOP. Run gate.py with --tool-lane for toolchain commits; tools/ changes need main's full proof, so hand them to main. Then the near lane by compiler-dump tie-break analysis (status/nearmiss_analysis.md). Up to two xhigh subagents allowed for tie-break analysis.

## Start

1. `python -B docs/wf/claim.py whoami` must print `s2`.
2. `python -B docs/wf/vm.py setup` once, then `python -B docs/wf/claim.py next --lane tool --n 3`.
3. Work each claim under its cap, install MATCHes, commit, `docs/wf/gate.py`, then `gate.py --record`.

## State (update every round)

- Round: 1 (not started)
- Claims in hand: none
- Tried and parked: none
- Levers that worked: none yet
