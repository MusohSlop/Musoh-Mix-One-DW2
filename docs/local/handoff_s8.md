# s8 handoff (US lane, 11-26)

Branch matching-s8 (worktrees/s8), based on main 18397d0f. Helper trial worktrees: worktrees/s8b, worktrees/s8c
(guest sessions s8b/s8c; trial only, reset to matching-s8, nothing of their own).

All 46 s8 rows in docs/census/us_owners.tsv are US MATCH in rtry, JP unchanged (49/49 units JP+US in a branch-wide
rtry, plus main(), ItemResultSaveGame and GSPRM_InitGourTexPacket_EXT checked on their own). 059_evefunc, 051_inpyn
and 034_horse were already exact on main (us_owners rows were from an older proof).

For main's proof: include/ edits in 066_gameflow.h (US maindata.resume at 0x3e9c, gstatus2 suspend blocks) and
098_feffect.h (CEFFECT2D_DEFOCUS_ROWS 33 -> 17); bindings_us for main (.rodata jump table), AddStripSpr (.lit4),
InitAimingTarget (.lit4), each confirmed from the US instruction. ItemResultSaveGame keeps its jal with
`do { coninue_preper(); } while (0);` (cc1 refuses a sibcall inside a loop nest). GSPRM_InitGourTexPacket_EXT
writes the call argument and quad pointer as separate expressions so cse does not merge them.

Round 2 (11-26 21:40Z+): 067_stage_init and 071_gagedisp (8 rows, from s4's uncommitted draft) US MATCH in rtry,
JP 10/10. include/071_gagedisp.h has the US EnemyPacket layout and MKNJ glyph macros; its new gScreenY/gResV_div
volatile extern carries a FAKEMATCH tag (route B, as 003_system.h).

Round 3 (11-26 21:45Z-23:00Z): 016_comalgo and 046_situmes, moved from s2 (us_owners.tsv still says s2; main must
transfer the claims before gating). s2's 32243449 (046_situmes.h, for main) and 56463d4c cherry-picked.
- 046: every row US MATCH in rtry, JP 40/40. set_message needs assembler 991111-01-swap (commit fb5fd8d6, the
  common profile, but no other exact 046 unit uses it yet: main re-profiles the TU or accepts it). init_situation
  matched by a statement-order search (local-runtime/us2/s8_tools: bt.py scores DIR/*.c variants in one guest call,
  gen1.py random orders, gen2.py moves/swaps). scenario_load_stage_status matched once its callees had void
  prototypes (implicit int put the loop compare in v1).
- 016: every row US MATCH except two US-only rows: save_comalgo (0x2214c8, score 81, same size: register allocation
  and the pBobjHead list loop shape, original i=0; i++ then top-tested i<128) and load_comalgo (0x21eb68, score 78,
  1536 vs 1548: maindata.player*80 computed twice and 0xbbe00 hoisted around the dead point[] stores; Bobj restore
  loop shape). Drafts: local-runtime/us2/s8_tools/drafts (outside the repo; region-only units, copy into
  src/game_c/016_comalgo/). set_army_data re-profiled to 990721-divnop-1104 + 991111-01-swap (commit e38c1c17).
