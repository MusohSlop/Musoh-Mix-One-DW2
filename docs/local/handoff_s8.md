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
