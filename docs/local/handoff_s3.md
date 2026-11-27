# s3 handoff (US lane, 2026-11-26 night, updated 23:15Z)

Branch matching-s3 tip 879cbbc0 = main (50e6b81d+) merged + s3 work. Full rtry of all units in 053_ending, 060_briefing,
068_stgclear, 081_title at 879cbbc0: every JP function MATCH; US MATCH everywhere except the rows below.
Helper worktrees s3a..s3d (branches matching-s3a..d) are merged into matching-s3; helper brief docs/local/s3_helper_brief.md.

## s3-owned open rows
- 060 set_menu_VS (US 0x2a67f0): WIP 5a59469f, score 4, size equal. The /28 trap comes from the inlined g_set_font_moji US
  body (size = 16*height/28, KWindowMojiSize(size, height)). Left: inlined reserve_font in the side loop holds constant 1
  for used[i]=1 in v0 in the original, a0 in ours (+0x29c/+0x2a4, +0x458/+0x460).
- 053 EndingPreMsgMake_Soukatsu (US 0x295e68): score 9 @0x38. String order solved by a FAKEMATCH unused inline
  (soukatsu_space, KPrintf(d," ")) before the header (not committed). Left: original `bne a1,zero; daddu a2,a0,zero`
  and kills read through a2; we emit bnel. Profile does not affect it (tested 4 profiles).
- include/053_ending.h append_message_us has raw newlines inside '
' char literals (same bytes; header pass).

## Moved to s8 (11-26 22:09Z), WIP in matching-s3
Bri_init (spill-slot order only @0x74: slots follow pseudo regno; US gour[5] p+0x9d0 pseudo is born last),
Bri_main (2594a205, 7820 vs 7980 B: text_limit 8, sound block, menu_fade test, +196 B insert at JP 0xd98, 3 deletions),
g_get_heiryoku (-fno-gcse in the unit; US built with gcse), set_jr_moji (US 1,340 B rewrite), set_sh_moji (.sdata.eof binding).
set_j_bu, set_BriLoopMoji, g_kPutNum stay s3 (MATCH; main fixing us_owners).

## Patterns found
- US text window: KWindowMojiSize(size, pitch) from rect[6]/[7] of an 8-short rect; KWindowPutType -> BRI_PUT_TYPE;
  BRI_* layout macros in 060_briefing.h (BRI_SHIFT, BRI_EVENTS=3, BRI_MID, BRI_XY_W, BRI_TEXT_OFS/LEN).
- counter_345 binds to US counter.348 (0x3e2f10) by that name. US .sdata 0x3e1b80, .rodata 0x3cba00.
- g_sonken_strcpy US: scenario_data[stage][side]==1 (u8 [8][272] at 0x36eb00), "Sun Quan"/"Sun Jian" 8-byte compare.
- Migrated g_set_font_moji/2/3 moved to the common 990721-divnop-1104 + 991111-01-swap profile (JP still exact).

## 23:15Z update (tip after this commit)
All s3 rows in 053/060/068/081 US MATCH in rtry (set_menu_VS: guarded early return in army_name; Soukatsu: e=ecp in both arms
+ FAKEMATCH string-order inline). 044_kanji: KPutsVifTrans, KWindowCentering, KPutsMain (PutKanji declared void in US),
KPutsLoop, KPutsR2L (edetach-easm + FAKEMATCH input asm), US-only KPutsDotStrLen, mojidumewx (ternary), tango_tani_kaigyou
(edetach-easm + FAKEMATCH input asm; moji_w read into a local first) all MATCH.
Open: 050_memcard Write2048 trio (taken from s6). Drafts in docs/local/drafts_050_trio_s3/ (score 13 each with the
HandleCardResult(card) form; s6's are on branch s6-050-trio-drafts 36d347f2). The only diff: the original's card (&Mc2Data,
= cmd-12) gets no hard register, so its setup is deleted (nop in the jal Mc2GetMcType slot) and `la` appears at the join.
Ruled out: register pressure, setjmp, regclass NO_REGS, all 14 990721 builds (991111 much worse), reload spill (per insn in
this reload; retry_global_alloc would re-place it). Untested: local-alloc update_equiv_regs (refs==2, unsplit
`(set card (symbol_ref Mc2Data))` moved next to its use). US permuter: branch s6-tool-us-export 38943cb7.
