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

- Round: 2 done (2026-11-19). Banked so far: IMES_DrawInfo (1,816 B), ending_arg_init (584 B). Installed gains:
  scenario_sekiheki_go 72->35, set_minimap_unit_map 22->12, set_minimap_unit_unit 185->163, scenario_kanto_enemy
  94->92, GDISP_MoveEnemy 17->15.
- Claims in hand: none (all parked with r5_s5_* sidecar keys).
- Tools (guest /home/dw2/dw2-cache/s5, copies in the session scratchpad): try.py (compile+score; ASM=/CCV= env
  override for probes), blk.py (block-move statement climber: targeted "move uses next to their definition"
  pass, then random 1-3 line block and line-pair moves; `blk.py UNIT_JSON SRC "FUNC(" SECS SEED OUTDIR`),
  perm.py (all orders of N consecutive lines), sweep.sh (blk.py over a list; run with JOBS=1 per main's CPU rule).
- Levers that worked: (1) stores of a fresh value right after its definition (IMES); (2) blk.py on large
  units (sekiheki_go, set_minimap_*); (3) explicit both-arm stores in a nested if (`else flag = base;`) so reorg
  fills the delay slot from the fallthrough and the temp register is reused (ending_arg_init); (4) reading
  fields relative to an earlier constant pointer (`group = &group_info[0][7]; group[258].army`) restores
  cse related-value base folding (sekiheki_go).
- Swept with blk.py (no further gain): all 43 donor rows; near rows through revise_angle (sw_n1/sw_n2 logs).
- Next: near-lane rows that are free; regalloc residuals could use main's -dg/-dl priority dumps.
