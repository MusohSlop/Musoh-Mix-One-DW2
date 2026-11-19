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

- Round: 1 done (2026-11-19). Banked: IMES_DrawInfo (1,816 B, tip 21d08919). Installed gain: GDISP_MoveEnemy 17->15.
- Claims in hand: none (all parked with r5_s5_* sidecar keys).
- Tried and parked: CheckInFobj (17, z copy f1), GDISP_MoveEnemy (15), battle_algo_unit_range1_cavarly_attack (12, andi
  re-extension of the PRE'd action copy), MusouMCardGameStartKakunin (18, s4-s7 rotation), scenario_apear_army (19,
  t4/t5 swap), scenario_sekiheki_gi (12, dead case-11 beql/nop), CollisionDetectCobjUnit (18, z reaching reg).
- Levers that worked: store order. IMES_DrawInfo matched by issuing the stores of a just-computed value (x2) right
  after its definition, ahead of unrelated row stores (the r2 climber had missed it: it only swaps within runs).
- Tools: scratch helper try.py in /home/dw2/dw2-cache/s5 (`python3 try.py [-c N] UNIT_JSON SRC...`, env ASM=/CCV=
  override the profile for probes). Write sources with LF endings; keep sidecar indent (1 or 2 spaces).
- Next: the remaining low-score donor rows were all worked hard in rounds 1-4; try statement-order moves of whole
  store groups (not single swaps) on store-order residuals, then the larger scenario_* rows (sekiheki_go 72,
  kanto_enemy 94) against their exact siblings.
