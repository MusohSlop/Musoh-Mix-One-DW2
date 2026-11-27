# s6 handoff: US lane (Claude, 11-26 21:10Z-), followed by the older Qwen worker sheet

s6 = US lane for TUs 050_memcard and 047_option (docs/census/us_owners.tsv, main 18397d0f). Worktree worktrees\s6
(branch matching-s6) plus worktrees\s6b (branch matching-s6b, session s6b) so two helpers can rtry at once; s6b is
folded into matching-s6 by merge, so main merges only matching-s6. No Qwen script ran here (do not delete its files).

## Done (rtry, main proves)
- 047_option: all 6 open rows US-exact (OBGMTestPlayingKPuts, ORecordKPutsEria, OptionEditInit/End,
  OptionScreenAdjustInit, ORecordKPuts guarded US body). TU JP 101/101, US 101/101. Commits 45656940, 729fdcfc.
- 050_memcard: slot_C28 migrated (3 fns) + Mc2ExtSysMakeOpen + US-only LocalMcGetInfo, continue_main (1a8f4ea8);
  8 more legacy units migrated, 15 fns (09b2ce83, TU JP 71/71, US 90/90); US-only Mc2ExtGameMakeOpen2 and
  Mc2ExtGameLoadRead2 (s6b commit, merged). No header change anywhere.

## Done 11-26 22:xxZ (fresh s6): gate OK + recorded tip 2a9adcaa (US +17 exact)
- Whole-TU rtry of 050 with the 15 migrations: 92/92 MATCH JP+US.
- Mc2ExtGameMakeOpen2048 / Open2_2048 MATCH (48ffb119). Trick: read musou_loadp as `*(void **)&musou_loadp` (strict
  aliasing: same alias set as the void* Mc2Data.work, so the load stays ahead of the store); Open2_2048 copies from
  gstatus2 (0x380270, GSTATUS2 typedef as in Mc2ExtGameMakeOpen2.c).
- control_cont_proc MATCH (deebcfa4): returns int, restart tail, cases 4-5; bindings_us with .rodata section_ranges;
  "Will you Save?" is a static const defined after the function so the jump table comes first in .rodata.
- Tool gaps fixed on main: gate migrated_from for moved legacy units (2eeb30cf), bindings_us wave owner (69f2efd2).

## Open (050_memcard US-only; drafts + note_s6b in local-runtime/us2/drafts/050_memcard), 3 helper rounds spent
- Mc2ExtGameMakeWrite2048 (score 13), Write2_2048 (15), IcoMakeWrite2048 (+ refill scheduling 0x29c-0x2f8).
  Solved: `int *cmd = &Mc2Data.command` before sceMcSync + duplicated fail block keeps cmd in s0.
  One shared diff left @0xe0: at the switch join after Mc2GetMcType the original rebuilds &Mc2Data fresh
  (lui/addiu 2784, lw 16) with a nop in the jal delay slot; ours derives card = s0-12 (s1) or reuses HIGH in s4.
  Theory: card in the original is a pseudo REG_EQUIV to the constant &Mc2Data that got no hard reg (reload
  rematerializes it); ours is cse'd as cmd-12. Untried: permuter on the score-13 draft (not set up yet).
- Older tool notes for main: verify_all merges bindings_us per key (section_ranges vs derived sections clash);
  three untagged volatiles in older 050 units (e.g. Mc2ExtGameMakeWrite.c).

## Done 11-26 23:xxZ-11-27: Bri_main (060) and MKNJ_DrawName (072) US-exact; US permuter export tool
- Bri_main: gate tip 4259fac5. s8's e45aa321 base; its header macros as local guarded #defines. voice_wait 0x3e22e0.
  Levers: read global-alloc priority with -dl -dg on the rtry .i; one function-scope p/g/i set for both sprite blocks.
- MKNJ_DrawName: gate tip f01e4103 (c7e379bf). Letter address (k*112+nt)+144; uv stores before rgbaq; m1 = -1 at the
  i-loop top; the JP body's FAKEMATCH index device (`never = alpha & 1; ic = &pkt->icon[(never << 1) & 1];`) in the US
  icon block gives the original's unused caller-save slot (frame 576). Save slots: reload never frees one; a
  call-crossing pseudo gets a call-clobbered reg only if 4*calls < refs.
- Tool: branch s6-tool-us-export 38943cb7 (export_target_o.py --region us, permute.sh PERMUTE_REGION=us), for main.
- Write2048 trio handed to s3 (branch s6-050-trio-drafts 36d347f2).

## EU lane (11-27 01:25Z-): 89 rows over 18 TUs (docs/census/eu_owners.tsv owner s6)
State 11-27 03:15Z: main eu3 (bd7097c7) merged all of it (tool branch and control_cont_proc included); ending_main
gated + recorded on matching-s6 7d0694ee. 88 of 89 s6 rows EU-exact; only 081 TITLE_Init open (below).
Earlier state 02:45Z (fresh s6 thread): 88 of 89 rows EU-exact in rtry on branches.
Worktrees: s6 (matching-s6) and s6b (matching-s6b); s6b is merged into matching-s6 (042722af), so matching-s6 is the
lane tip, except the tool branch below. Gate: every lane gate failed ~02:15-03:15Z with FULL_VERIFICATION_REQUIRED (a
check_changed.py bug; main's fix lands with eu3); re-gate after eu3.
- On matching-s6b (main's eu2 proves through 8a670ff0): 59a2697f 114_Camera new EU-only unit (Translate__7CMatrixRC7CVector,
  RotateZ__7CMatrixf: tail calls sceVu0TransMatrix(m, m, v) / sceVu0RotMatrixZ(m, m, a)); ecdbe69d AddChunkFrameBuffSpr
  (EU calls Init__9CEffect2D first, 0x1e0000 save buffer, bindings_eu .rodata 58128); 8a670ff0 Kakunin (EU text, window
  110/116, KWindowMojiSize(14, 22), bindings_eu .rodata 27984); then 5d9e7074 merge main 613d944f; f106fa14 + 8baa14e7
  053 StillControl, EnidingInit, MojiControl, ending_funccall, still_anime_set (PAL credits y 346/166/146, 50 Hz stills
  67/150/200, DW2_FRAMES(260/2100)); 176498d6 HEADER COMMIT include/050_memcard.h MC2_WIN_Y (EU 84, else 64) + its 4 users
  (MusouMCardGameStartInit keeps a local copy: it does not include the header); f53083c0 061 ExecSplashFallsSmokeRise as a
  src copy of SDK record slot-E/E439 (migrated_from sdk, DW2_FRAMES(60)).
- On matching-s6: 4265c8c8 046 scenario_chouhan_allies (the whole fix was DW2_FRAMES(36000) on the reinforce delay; the
  "i dead" loop shape followed by itself), 80c870b3 053 ending_main (migrated from legacy slot_E124, EU movie index +1).
  Earlier (in c7f643bc): 025 set_disp_model/init_motion_table, 042, 051 rows.
- Tool branch s6-tool-rangealign af3a6427 (off main eca6ceac, main's spec 11-27 02:22Z): section_ranges per-range alignment
  from the compiler's .align (check.py --asm; verify_all keeps --keep-asm only for section_ranges units; link_build parses
  once). tests/test_section_ranges.py part 3; status/checker_extension3.md rule (c). Branch s6-eu-ccp a6f6bf7a on top:
  050 control_cont_proc EU (case 10 BGM fade: NowBgmVolumGet -> MCARD_GameVol, Kajyuu(vol, 7 - n, 0, n) for 8 frames;
  seat y 46, win_y 54; kSndWrapBGMvolume returns int; bindings_eu .sdata 1656 + .rodata ranges 0x0+0x30 -> 0x3d6120,
  0x30+0xf -> 0x3d6108). Main proves both next batch.
- 03:45Z SOLVED by profile: branch s6-081-reprofile 05f4c6f1 (off main) moves all 9 src/game_c/081_title units from
  2.9-ee-990721 to 2.9-ee-990721-divnop-1104 (assemblers unchanged): rtry JP 9/9, US 9/9, EU 9/9 incl. TITLE_Init. For
  main (compile-line change). Found because f1's diagnostic cc1 (~/dw2-cache/f1/bd) already produced the original order.
  (I added a diagnostic DW2_PRE_KEEP=uid,... env to that tree's gcse.c pre_delete; backup gcse.c.prekeep; no effect unset.)
- Was open: 081 TITLE_Init score 2 @0x2b4 (a0 = &fade->tile scheduled after the la of TitleBgTexInfo). Cause found with
  -dL: loop.c hoists reg 230 (&TitleBgTexInfo.x, fade block, life 4) out of the title loop (165 insns, threshold left
  after 6 earlier moves * 4 >= 165); it gets no hard reg, so reload rematerializes it as one la (lui+addiu together),
  while the original kept the split high/lo_sum inside the loop (lui a1 / addiu a0,s0,16 / addiu a1). One more earlier
  movable moved (threshold -3) or a few more loop insns would stop the hoist. Tried: tile pointer local, (int *) cast,
  TitleFadePkt[i].vif, an inline corner setter (20-38); guest permuter /tmp/tiperm (EU target, 25 min) found nothing.
  03:2xZ more (after f1's FINDINGS.md, worktrees/f1 50f7b948, last section): in the original TU TitleBgTexInfo,
  TitleStartTexInfo, TitleLoadCharaData are file-scope statics ('d' in nm, 0x3ac9c0/9e0/a00); defining TitleBgTexInfo
  static here changes nothing (2). The bg block's `lui v1 ... addiu a2,v1,lo` is a reload of the PRE register for
  high(TitleBgTexInfo); the fade block must keep its own in-block HIGH (lui a1, tied to the a1 lo_sum) for the original
  order (sched2: lui a1 and a0 in one cycle, lo_sum next). Giving bg a different address expression
  ((GsprmTexInfo *)(&TitleBgTexInfo.u - k), k = 2) does NOT keep fade's high(sym) in the loop (still one la: PRE/loop
  hoist a lone invariant too; 36). Address forms that fold at tree level (&u - 2, &w - 4, casts) give 2; forms with a
  local k that leave sym+8/sym+16 expressions produce in-block lui but extra insns (23-27). Not tried: a diagnostic cc1
  that disables PRE for one expression (f1's ~/dw2-cache/f1/bd has gcse overrides) to confirm the in-block HIGH alone
  gives the original bytes, then look for the source shape that makes PRE skip it.
- Patterns: frame counts DW2_FRAMES(n) (region.h, on main since eu1); not always (StillControl's 67/150 schedule is
  start + 8 periods); PAL y origins; bindings_eu offsets from the EU objdump (.rodata start 0x3cf300, .sdata 0x3e5580,
  _gp 0x3eba70). Scratch tools: this thread's scratchpad od.sh (guest objdump of a region range), ue.sh (US vs EU
  normalized diff of one function), rd.py (bytes at an address).
- Note TITLE_ContManage's ISR volatile carries a FAKEMATCH "not a device" tag (gate rule for moved lines).

## France and Germany (11-27 04:24Z-): 37 FR / 40 DE rows (fr_owners/de_owners owner s6)
State 05:10Z: tip matching-s6 (after the Soukatsu commit) for main's eu7, not gated (include/ + compile lines).
All rows MATCH in rtry (JP/US/EU unchanged) except set_butaijyoho DE.
- 060_briefing.h BRI_BASE: the help-line ("loading") glyph packets at brbuf+0x1440 hold 19 (FR) / 17 (DE) glyphs (EU 11),
  and the German mode-name packets at brbuf+0x20 12 glyphs of 16x20 (EU 10 of 20x20), so everything from the EU 0x20a0
  sits 0x900 higher in both. Every view's first pad and every raw absolute brbuf offset carries + BRI_BASE (relative
  pads do not); BRI_MODE_SIZE/BRI_LOOP_OFS/BRI_LOOP_SIZE for the glyph areas. briefing_se's BRI_SE_MODE +0x900.
- Bri_main loading text FR "CHARGEMENT EN COURS", DE "LADEVORGANG L[UFT" ([ = A umlaut); set_etc_moji outline glyphs
  12x28 (EU 16x28), arrow width FR 91 / DE 78; set_menu_moji DE menu width 132; Soukatsu FR swaps the first two args.
- Title: loading sprites 19/17 glyphs at x 304/302 step 16/18 (TITLE_Init, TITLE_LoadDraw migrated from slot_G04);
  TU 081 on divnop-1104 (s6-081-reprofile merged). Disc sectors: region.h DW2_SECTOR (main d6bbbd53).
- bindings_fr/de: scratchpad frbind.py derives them from bindings_eu by site deltas; .sdata eof/space strings take the
  minority delta (+0x40 FR, +0x50 DE more); Bri_main symbols voice_wait/counter.351 from nm.
- Open: set_butaijyoho DE (score 65). Germany skips the space after "Obergeneral"/"Untergeneral" (strings at DE .rodata
  0x3dcbb8/0x3dcbc8, bindings_de .rodata 54968); our differ() inline is right but the original puts the two
  "return 1" stubs (b X; li v0,1) at 0x258, before the font-reserve loop, ours after each compare loop.

# s6: the local model worker (Qwen)

s6 is not a Claude session. It is a script, `F:\Claude Decomps\DW2\qwen\qwen_worker.py`, that drives the local model
Qwen 3.8 27B (Ollama, on this PC's GPU) on branch `matching-s6` in `worktrees\s6`, with the guest checkout
`/home/dw2/wt/s6` and guest scratch `/home/dw2/dw2-cache/s6`. Daniel asked for it on 2026-11-19 (about 05:45Z on
11-20) in the HW:DE project thread ("Can you set all of this up for the DW2 decomp as well?"), after the same setup
for HW:DE. That request is his decision for this worker; decision 6 (no ChatGPT/Codex slots) is otherwise unchanged.
It runs only when Daniel starts it (the `Qwen Panel` desktop shortcut or `qwen\Start-Qwen.cmd`).

What the other sessions and main need to know:

- **It does not claim rows while it works.** It works any unfinished row with no live claim, parks included, without
  writing to the ledger. Nobody loses a row to it and park notes stay as they are. It reads the unit's current
  source from main (it merges main into `matching-s6` before every row).
- **Only on a trial MATCH** does it `claim.py take` the row, install source and sidecar (key `s6_qwen`), commit
  (author "Qwen"), run `docs/wf/gate.py` and `gate.py --record`. main's `merge_all.py` then sees an s6 tip like
  any other. Its commits touch only that unit's source and sidecar.
- If the gate fails after it took the claim, it undoes its commit and **parks the row with a note that names the
  exact source file** under `F:\Claude Decomps\DW2\qwen\work\hits\`. If the take is refused because one of you
  holds the row, the file is kept in the same folder and listed in `qwen\STATUS.md`; nothing is written to the
  ledger.
- It adds no inline asm, byte emission, `#pragma`, `__attribute__`, `volatile` or `register`. It cannot judge
  FAKEMATCH devices: read an s6 match before trusting it as plain C (the sidecar key lists the changed lines).
- Guest load: one compile and compare every few minutes, plus one gate proof per match.

Expectation, stated plainly: the rows left are scheduling and allocation ties; a 27B local model is unlikely to
close one. Details and settings: `F:\Claude Decomps\DW2\qwen\README.md`.
