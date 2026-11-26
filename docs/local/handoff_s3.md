# s3 handoff (US lane, 2026-11-26 evening)

Branch matching-s3 = main bfef1a57 merged (64446d98) + local commits. All numbers are rtry trials; main's full JP/US proofs still needed.
Old KMakeSp tip kept as branch s3-kmakesp-backup (b9cf3268 is also in matching-s3 history).

| Commit | TU | US (trial) | JP |
|---|---|---|---|
| 0274a138 | 068_stgclear: stgclear3_init decl reorder, 5 legacy migrated | 14/16 | 16/16 |
| 84504a37 | 081_title: 4 legacy migrated, guarded US bodies; new US global TitleCont2Tex0 | 8/9 | 9/9 |
| fa76fbf3 | 053_ending: 7 legacy migrated; Soukatsu bindings_us (.rodata 0x91f0, .sdata 0x6b0, confirmed) | 15/16 | 16/16 |
| 99c0446f | 060_briefing: set_menu_VS US layout + bindings_us (still MISMATCH) | main units 22/32 | 32/32 |
| (next) | 060_briefing: 16 legacy migrated, 7 US MATCH; g_stage_name bindings_us (.rodata 0x9990, confirmed) | legacy 7/17 | all |

## Open rows and first differences
- 068 stgclear2_set_bu_kai: " " literal goes to .sdata (-G8) but the original loads it lui/addiu from a regular section. stgclear1_set: @0x148 branch 8 bytes off, -1 sentinel s4 vs s0.
- 081 TITLE_ContManage @0x74: block layout (compiler shares one `result=5; *mode=K` tail; original keeps separate blocks). Try if-chain/goto.
- 053 EndingPreMsgMake_Soukatsu @0x38: `bnez a1; move a2,a0` vs our bnel; .sdata order "\n" before " " flipped (header pad_lines emits first).
  Header append_message_us has raw newlines inside '\n' char literals; should be the escape.
- 060 main units: set_menu_VS @0x0 (frame 208 vs 176; US divides by a variable holding 28 in the name loop, +0x350..+0x4b0);
  g_kPutNum / set_sh_moji .sdata bindings (US "EOF" at 0x3e2348; sonkenJr/Pp not located); Bri_init, Bri_main (.rodata), Bri_set
  (unbound counter_345); g_get_heiryoku @0x8, set_BriLoopMoji @0x10, set_j_bu @0x8, set_jr_moji @0x0.
- 060 legacy: g_set_font_moji @0x6 (v0/v1 swap on /28), g_set_font_moji2 @0x4a (scheduling), g_sonken_strcpy (rewritten US body,
  extra call 0x260700(0x36eb00,272,1), strings US .rodata 0x3d7f48/0x3d7f58), set_etc_moji (.strings binding),
  g_set_briefing_stagename / set_j_moji / set_menu_moji / set_seigenjikan (need BRI_PUT_TYPE + US 8-short rect), set_butaijyoho @0x0.
- briefing_se lives in 059_evefunc/g_ReadEventMessageData.c (not s3's file): US reads brbuf+0x661c, i.e. 0x6618+BRI_MID.
- g_set_font_mojiF has a US 10-argument signature (size, pitch, center, fade); callers in 054_charsel set_charsel.c and 068
  set_leader_name.c / stgclear1_init.c declare it themselves: check their US prototypes in the proof.
- New rows not written: moving_cut_disposal (0x2a9b60, 208), g_set_font_moji_special (0x2aeeb0, 296).

## Tools
Helper scratch disassembler: scratchpad dis.py / elf.py (session temp, may be gone). US .sdata starts 0x3e1b80, .rodata 0x3cba00.
Only one rtry at a time per worktree (rtry resets the session's guest checkout).
