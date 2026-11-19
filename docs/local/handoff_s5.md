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

- Round 13 (replacement session, 2026-11-19 22:40Z): banked CModelObj::AddChunk and GDISP_DrawPlayer with dead-store
  devices for loop.c movable order and the pass-1/pass-2 hoist threshold (see round report). Claims in hand:
  OptionSetAnimeCommandFade, DMES_InitFont (far, parked forms 88-168). Guest tools: dmp.sh (-da dumps), dif.sh (diffs).

- Round: 3 done (2026-11-19, no new bank). Round 2: Banked so far: IMES_DrawInfo (1,816 B), ending_arg_init (584 B). Installed gains:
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
- Round 3 (near/mid/far free rows): parked with -dl priority analyses in r5_s5_* keys: CLightModelObj::AddChunk,
  get_shortest_root, OptionMainInput (global-alloc order), CalcPolyVert (FP tie), OCommandMsgSetPos, g_SetEventName/
  Super, KPutsR2L/ClearL2L, SetDispHorse. `do { } while (0)` around statements to reweight refs did not help
  (OptionMainInput, MusouMCard). blk.py sweeps of near and free mid rows: no gains.
- Round 4: banked InitEnvelope__14CLightModelObj (648 B) under the allowed 990721/991111a profile with a
  FAKEMATCH spelled-out 16-byte new[] cookie (main approved). Main's guest climber auto3 covers C rows <= 60;
  my sweeps take rows > 60 and C++ rows only (guest sw_fd3/sw_fd4 summaries). try.py also takes PROFILE="..."
  to probe a full profile.
- Next: claim and install any sw_fd1 improvements; fresh rewrites of small far rows from the listing.
- Rounds 5-10: banked BowAiming (after the 022 re-profile) and CScene01::Init; re-profiled the 010/022/098 TUs
  to sibling profiles. Many sweep and hand gains are recorded under r5_s5_* sidecar keys. Rule from main: a FAKEMATCH
  device may be installed only when it produces a byte MATCH (the OptionOpEdKaoChg do/while was reverted).
  New levers: goto loops to stop strength reduction (InpYNPutFadeOut); a per-case duplicated literal tail so
  loop.c hoists a large constant (AddChunkShadowPacket). The scratch stm.py, kept with my guest tools in
  ~/dw2-cache/s5, climbs statement order inside one block and keeps the p-chain order (START may be "a|b" for
  the Nth block). Use SYM=<mangled> for C++ units with no symbol key.
- Guest: chain4.sh runs the dn2 donor sweep (sw_dn2/summary.txt), then fd8 at 400 s; install gains with
  claim take, copy best_*, side.py score + r5_s5 key, commit, park.
