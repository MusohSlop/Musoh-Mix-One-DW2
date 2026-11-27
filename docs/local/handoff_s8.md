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

Round 4 (11-26 22:10Z-23:30Z): 060_briefing main units from s3 (us_owners 50e6b81d; set_j_bu, set_BriLoopMoji, g_kPutNum
back to s3, Bri_main to s6 with WIP branch s8-brimain-wip e45aa321). Base: main 2eeb30cf + s3 879cbbc0.
All five of mine US MATCH, JP MATCH; branch-wide rtry of src/game_c/060_briefing/*.c: every unit JP MATCH, US all MATCH
except Bri_main (s6) and set_menu_VS (s3).
- set_sh_moji ade339ec: bindings_us .sdata.eof 0x3e2348, .rodata 0x3d7f48 (confirmed from lui/addiu).
- g_get_heiryoku 2ab10039: sidecar drops -fno-gcse (US built with gcse on); index-form loop addresses match both regions.
- set_jr_moji c3d83e16: US rewrite; swap temp t reused so global-alloc places the loaded y (local-alloc ties it otherwise).
- Bri_init 6c9a44c3: spill order = gcse PRE reaching regs in hash-bucket order, hash (14029+P+K) mod S, S=max_cuid/2|1;
  a dead duplicated group_info store (FAKEMATCH route B) raises S 971 -> 975. Main judges the tag.
Tools (session scratch, may vanish): scratchpad bt3.py/dmp.py (S/P per variant, RTL dumps), jr2/fd.py (full diff).

EU round (11-27 01:25Z-02:15Z): 84 eu_owners rows (047_option 75 + 038/045/057/070/110/115/251). All EU MATCH in rtry, JP/US kept.
Main merged bc9ad96b + headers (613d944f); 2018f62a in eu2 proof; 109c0a96 OMakeMsgVifgt2 (first functions_eu-only unit) waits.
Causes: 047 work area grows (OC_OFS map, packets 754 -> 1150), 50 Hz counts (OC_FR, inclusive loops OC_FR(n)+1), PAL y,
254_videodec PlayMovWork sizes; killcnt timers not x5/6. Gate on 6e286d1e: SetMovingPre (main's) unsupported options;
ORecordKPuts/ORecordKPutsEria "proof says not checked" - asked main.

FR/DE round (11-27 04:25Z-06:00Z, worked directly, no helpers past 80% usage): tip 0df32f52.
DE 40/40, FR 36/40 in rtry. Open FR: draw_charsel (regs, score 7), pad_charsel (confirm block placed before the
side-select chain in FR), set_charsel (scheduling, 73), set_pc_pos (FR float multiply from .lit4 at -27792(gp)).
Causes: csel/ssel work areas (CSEL_PKT_OFS, font packet counts per region), glyph width 24/32 (OC_GW), sectors
(DW2_SECTOR), FR/DE strings (octal escapes for accented bytes; section_ranges when strings land in two places),
bgmtest_title rows 45. Tools: scratchpad/frde/rd.py (A=eu B=fr diff), nd.sh (register-masked), refmap.py (EU data
refs -> FR/DE section offsets by alignment; needs GPA/GPB: eu 3eba70, fr 3ed270, de 3ed070), octr2.py (struct map).
Note: grep -v "MATCH *$" also hides MISMATCH lines; count MATCH/MISMATCH explicitly.
