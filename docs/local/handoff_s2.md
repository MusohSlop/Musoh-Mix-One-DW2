# Handoff: s2 (scores 5 to 60, tool lane)

Worktree `F:\Claude Decomps\DW2\worktrees\s2`, branch `matching-s2`, guest checkout `/home/dw2/wt/s2`. Older state: `docs/local/archive/handoff_s2_1120.md` and the round reports.

Read `docs/WORKFLOW_V2.md` (section "Layout of 11-25" first) and `AGENTS.md`. Then, from this worktree:

1. `type "F:\Claude Decomps\DW2\decomp\.git\dw2-ledger\ALERT.txt"` (no file means all is well), then
   `git merge main` and `python -B docs/wf/claim.py whoami` (must print `s2`).
2. `python -B docs/wf/vm.py run true` (if it fails, start `local-runtime\Start-Dw2BuildGuest.ps1`), `vm.py setup`,
   `vm.py sync`.
3. `python -B docs/wf/claim.py next --lane any --n 40 --dry` lists your rows; take rows by name with `claim.py take`.
4. Read the row's sidecar history. Trials in guest scratch `/home/dw2/dw2-cache/s2/`; per-call temp files.
5. Install a MATCH, commit, `docs/wf/gate.py`, then `gate.py --record`. cycle.py merges it within the hour.

Helpers: two at most, one row each, fresh for each row, C only, no installs, permuters `-j1`, cap of about 25 tool calls
(coordinator 11-25: helper token self-checks run 40% low, so cap calls, not tokens). Check the weekly percent before each launch (80%: none; 90%: wrap up). At about 225k tokens (74k fixed, 150k work) of your own
context, update this file and the round report (`docs/local/round_reports/s2.md`), commit, gate, record, ask the
coordinator for a fresh thread (send_message `@parent`), and end.

## Start here

- r134 (11-27 04:20Z-05:15Z, FR/DE lane, Opus 5.5 thread): merged main-frde. FR/DE exact in rtry: all of 009/026/033/041/055/074/077/080 (bindings_fr/de = copies of bindings_eu (section offsets unchanged); sectors FR EU+0xf2c, DE EU+0xe44, explicit per file; STGTL BG tex 47/clut 1 for FR/DE; GOVER_Init functions_fr/de), and 068_stgclear FR 16/17, DE 15/17: Clear0 area CL0_GROW FR 0x120 / DE 0x900 (Clear0 mode/moji FR 1440/1008, DE 1728/1728); Clear1/2/3 STG_MODE_N DE 1728 (STG_AFTER_MODES for pre-text raw offsets); FR "REJOUER" x 485; DE g_make_moji_vifgt2(moji,1,457,48,14,20,"WIEDERHOLUNG",12,81); name glyph width FR 10 / DE 9; bu_kai FR .sdata 2824, DE body (Obergeneral/Untergeneral skip " " + suffix; .sdata 2872, .rodata 61896). OPEN: stgclear0_init DE @0xd8 (ours hoists &xy = sp+16 into a spilled pseudo; the 9th stack arg of vifgt2 moves xy to sp+16; also s1/s3 swap), StageClear FR @0x3b0 and DE (.rodata binding needed first); SMES_ActOutMess FR/DE after s8's EU fix. Tips: e854fec5, 4356e138, 824f0c36, merge 704ef2fd. Gate waits for main-frde on main (lane gate refuses its config/census files until then). Weekly usage at the 80% helper cap: no helpers. Tools: local-runtime/s2/frde.py (EU/FR/DE section+word compare).
- r133 (11-27 01:25Z-03:20Z, EU lane, Opus 5.5 thread): EU matching of s2's eu_owners set. EU exact: 021_frame/009_gsfunc 7, 026_unitalgo 9, 068_stgclear 12 (StageClear finished by Fable a7d47cf3), 041/033/055 + kiri_move 7, 074/077/078/080 15 (GOVER_Init new region-only unit). Moved away: 024/079/135/255/256/091/096 to s8; 021 rest to s7; 054 rest + SMES_ActOutMess to s8. Tip 862fe70a gate OK + recorded. EU patterns: frame counts x5/6 (DW2_FRAMES in region.h; STGTL uses rounded ((n)*5+3)/6; some limits are new literals, 352->304); per-frame float rates x1.2 (PAL_SCALE, folded in single precision), some x1.1; turn angles new literals (5->6, 10->12, 2->2.4 deg); frame equality tests became fptosi tests; disc sectors -0x797; PAL y +12/+32, bottoms 448->512; text buffer 64->256; g_make_moji_vifgt2 / g_set_font_mojiF; bindings_eu for .lit4/.sdata/.rodata (EU .lit4 0x3e3a80, gp 0x3eba70); EU-only statement reorders as an EU copy + `< EU` guard on the original. Lane headers are refused by the gate: keep macros file-local. Helper brief: local-runtime/s2/eu_helper_brief.md; US-vs-EU diff tools local-runtime/s2/ue.py SYMBOL and fc.py SYMBOL (run from that folder). One rtry per worktree at a time. Standing by for FR/DE file sets.
- r132 (11-26 22:00Z-23:00Z, US lane, Opus 5.5 thread): 044 split (s3: KPutsVifTrans/Main/Loop/R2L/KWindowCentering/tango_tani_kaigyou/KPutsDotStrLen/mojidumewx; s8: PutKanji). s2 US MATCHes: KPutsVifcodeSort (KC_ENTRIES bound, `for(i=0,count=0;...)`), KPutsLoopPlConvert (US body, LOOP_NO_STRING 0x80, per-sprite vertex edges), KPutsStandard (unsigned cell = 28 local right after kc.x = 16), KPutsPlconClear (final KPutsVifcodeSort call inside do/while(0): cc1 does not tail-call inside an open loop, giving frame + jal). Tip 2500e82c gate OK + recorded. Drafts for s3's rows on local branch s2-wip-for-s3 (43d507d8). LESSON: rtry has no lock; one rtry per worktree at a time, so helpers run serially. Standing by: coordinator 22:57Z says only owned rows remain (Write2048 s3, MKNJ_DrawName s6, PutKanji s8); parked rows come to s2.
- r131 (11-26 21:10Z-22:20Z, US lane, Opus 5.5 thread): US KMakeSp MATCH (plain C: US-only ASCII-glyph body, i = c - 32 as its
  own variable, x = cell.u; x += 1; bindings_us gAsciiCell 0x36d010); main merged it with the first header + 18 migrations (4bfad369).
  Then three helper passes over 044_kanji (brief local-runtime/us2/tu_helper_brief.md): rtry 71 of 80 US rows MATCH, JP 84/84.
  Tip 5d7d984b. The gate fails only on include/: 699be3d4 (044_kanji.h KC_SEAT_FADES 0x2cafc, sp_anim[KC_SPRITES][2], str_anim
  0x375a0) and 32243449 (046_situmes.h US buffer names). Main takes these with a full proof. 016_comalgo/046_situmes moved to s8
  (11-26 21:44Z; 56463d4c is s8's WIP to cherry-pick). Left in 044_kanji: KPutsPlconClear (score 47: original keeps a frame and
  jal KPutsVifcodeSort where ours tail-calls), KPutsStandard (24, store/constant scheduling), PutKanji (US rewrite, no knjfont),
  KPutsLoopPlConvert, KPutsVifcodeSort, the US-compile failures KPutsLoop/KPutsMain/KPutsR2L/KPutsVifTrans/KWindowCentering
  (they use JP-only kc fields), new row tango_tani_kaigyou 0x25cbf8. REGION-ABSENT: KWindowOffsetPos, KWindowPutType, KPutsTbmaxSet,
  KPutsStbSet. US kc map (base 0x42cef0): window 0x271e0-0x27226, seats 0x27228, entry 128x24 0x27268, sprite 544x32 0x27e68,
  sspf 0x2c268, kspf 0x2c278, seat count 0x2caf8, fades 0x2cafc, sp_enabled 0x2cb9c, sp_anim 0x2cba0, str_anim 0x375a0,
  mosaic 0x389a0, memset size 0x389b0, no-window 0x40080, KPutsMain(s,0,128,0|1). Diff script: local-runtime/us2/dis.py.
- r130b (21:05Z-21:25Z, next task from the coordinator: US KMakeSp 0x25c808, 644 B, row `structural`, owner s2; then free US
  rows from docs/census/us_queue.tsv, checking with main which TUs are free; 044_kanji's other 78 US rows are s4's). Why the
  US compile fails: the US kc has no put_type/last_x/last_y, and the US function is a different one (ASCII font sprite). US
  disassembly: guest ~/dw2-cache/s2/pl/us_kmakesp.s (`tools/mips-binutils/run.py objdump -d -z -m mips:5900 -M no-aliases
  --start-address=0x25c808 --stop-address=0x25ca8c inputs/extracted/SLUS_200.79`). Reading of it: kc = 0x42cef0; third arg is
  a character c; no force/put_type test; `if (index >= 544 || !sprite[index].used) return;` with sprite stride 32 at kc+0x27e68
  (544 x 32 ends at 0x2c268 = KC_SPRITE_END US) and entry stride 24 at kc+0x27268 (end at +12; 128 handles fill 0x27268-0x27e68),
  so the US entry/sprite layout in include/044_kanji.h (512 x 16 B entries at 0x27268, sprites at 0x29268) looks wrong for
  this function: guard it (the gate catches any US-exact function it breaks). Same packet/vif/tag header; TEX0 constant differs
  (dsll chain 0x8010_0006_2944 << 16 and mask 0xfff8001fffffffff), gTex[2], clut [280 + main_color], KPutsSetRGBAll(frame_color).
  Then glyph = table at 0x36d010 (12-byte entries, index c - 32; u at +0, v at +4); x = gScreenX + kc.offset_x + kc.cursor_x;
  y = gScreenY + kc.offset_y / gResV_div + kc.cursor_y; w = kc.moji_w; h = kc.glyph_h / gResV_div; z stores 108/36/60/84;
  u = glyph.u + 1, u1 = u + 22; v = glyph.v + 1, v1 = v + 30; stores x0 80/32, x1 104/56, u0 72/24, u1 96/48, y0 58/34,
  y1 106/82, v0 50/26, v1 98/74; `if (mode) KPutsSpAnimeSet(kc.sp_enabled, 1, mode, 0...)` (re-reads sp_enabled, no id local);
  sp_enabled++; no last_x/last_y writes. Use the JP plain shape (shared x/y/w/h, short xyz) under `#if DW2_REGION >= DW2_REGION_US`,
  keep JP byte-identical, trial with `python -B docs/wf/rtry.py src/game_c/044_kanji/KMakeSp.c --diff KMakeSp`. The glyph
  table symbol needs a name/binding (rtry reports underived US bindings; add `"bindings_us"` for them).
- r130 (11-26 18:17Z to ~21:05Z): KMakeSp MATCH, plain C, no devices (Fable's s3 source 292b17cc installed under s2's claim as
  96e137cf, merged main a8589ae9, gate OK + recorded). JP has no unmatched rows left in s2. The asm-device route (best 55 on -edetach,
  52 on -edetach-easmdel; drafts in docs/local/s2_tools/r130/) is superseded. What worked: shared x/y/w/h reused for the screen and
  uv rectangles (global pseudos, so local-alloc does not tie them), mul_acc right/bottom, `y = fr*size; ... y += 1;` (s2, uv block
  exact at 31), short xyz fields, direct kc.sprite[id] reads. Lesson: when every device draft shares the same register residues, the
  plain source structure is wrong; look for variable reuse first. Guest kl/sem.py now passes -I include (044_kanji.h includes
  region.h since 11-26 18:16). The US region pass could not compile main's KMakeSp.c (note in the gate run).
- r129 (11-26 15:30Z to ~18:40Z, KMakeSp only, lead + helpers kp..lb): best 73 -> 57 at 840 B, sem.py OK (docs/local/s2_tools/r129/la_57.c.txt
  = guest s2/r129/b57.c = s2/la/h1/best_57.c; FAKEMATCH, NOT installed; plain 304 stays). Drafts kp_68, kt_67, ku_65, kw_63, kx_58..62 there too.
  Path: kp dropped 5 of bA75's 6 `right` asm refs (mw/right qty priority 2686 -> 1162: mh/product/quotient t0, gScreenY+kc.y t1, mw t2 as
  orig) + hcg = 68. kq/kr: a hard-reg ly ($17) as mult operand 1 stops local-alloc's tie loop (op2 tie with mh never tried), so ly must be
  a pseudo. kt: unpin ly in b68 (`int ly`, drop the "r"(ly) before `ly = kc.last_y` (it made ly global), keep one "r" + one "+r" ly ref,
  `ly * kc.moji_h`): ly local qty in s1, `multu t0,s1,t0`, multiply region exact (72), hcg 67. ku: z stores vertex[3] up / vertex[1] down
  (pair of neutral moves) = 65. kw: `{ register int g_ asm("$9") = v0; __asm__("" : : "r"(g_)); } /* FAKEMATCH */` right after
  `v0 = fr * size + 1;` gives v0 t1 (copy vanishes), hcg 63. kv: early `{ register int t_ asm("$2") = kc.offset_x - kc.last_x; ...; dx = t_; }`
  + `right = dx * kc.moji_w + left; __asm__("" : : "r"(dx));` gives the orig `subu v0,v0,t6` tie (no $24 pin). kx combined both
  (+ `1/(ly)` trap, `"r"(left)` before vertex[1].z) = 58; la's hcg seed 29 = 57. Annealers h61/h73/h89/h97 from b57 (timeout 3600)
  may still run: `for f in h61 h73 h89 h97; do grep best s2/r129/$f/log.txt | tail -n1; done`; under 57 = gain (check with ev.py).
  Left at 57/58: main-block schedule (ox-lx subu issues late; lw offset_y before lw cursor_x; z 36/84 stores and id load wait behind the
  top/left chain out of the ly*mh/gResV_div divide; z stores take true deps from the input asm before them). top is a GLOBAL pseudo
  (late top refs keep it to the uv block, conflicting with v0/t1) so `addu t1,t1,t7` comes out t0; cutting top's life gives t1 but 65+
  (those refs anchor the schedule). uv `addu v0,t1,v0` vs ours `v0,v0,t1`: `v1 = v0 + tv1` makes op1 the hard $9 copy (cse) and v1's
  qty takes the t1 suggestion (102). sll a0 (left<<4) in t4, stored late. Ruled out (r129): q-life cuts on 73; "r"(mw) after right; ly
  laundering via asm (lyv global, t9); plain ly copies; product before ly's load; moji_h in an int local (sem BAD; unsigned);
  `"r"(GLYPH_COLUMNS)` (844); right/bottom pin re-sweeps (225, 16x16); single device inserts/deletes on 67/68/71/72; statement moves
  +-20; 24 z orders x id; read hoists (720 orders all 117: sched1 reorders); every dependency-legal order of lines 38-46 (4,157);
  replacing late top refs with top<<4/bottom/left/q (746); other v0 $9 pin forms (150+). sem.py deletes asms, so `"=r"` asms fail it
  unless their output only feeds a dead trap. Tools: la/ls2.py + la/dp.py parse sched2 deps; kz/d2.py, kz/deps.py; generators in
  kp..lb dirs. Helper names used up to lb (next lc). Weekly 48% at 18:30Z.
- r128 (11-26 12:40Z to ~15:10Z, KMakeSp only, lead alone, s3 stopped so s2 owns all of KMakeSp): best 101 -> 73 at 840 B, sem.py OK
  (docs/local/s2_tools/r128/kmakesp_73.c.txt = guest s2/r128/b73.c; FAKEMATCH, NOT installed; plain 304 stays). Drafts 89/79 there too.
  Finding 1 (diagnostic cc1, guest s2/r128/bdiag/gcc/cc1, built from main/rt18/b_edetach + r128/diag.py + diag2.py, same code as
  -edetach, score identical): the uv pseudos are LOCAL-alloc qtys (s3's r55 "global" reading was the .greg sorted list, which also lists
  local ones). `t.py ... --cc1 <diag cc1> --keep D --dump g` then `r128/ra.py D/x.i.greg REGNO...` prints local/global/retry/final per
  pseudo; env DIAG_LA=/tmp/f prints every block's qty order (regs, birth, death, refs, priority, phys); r128/la.sh FILE does both.
  No reload retries in KMakeSp. Finding 2: a "+r" asm whose output is dead is deleted by flow on -edetach (no effect at all; that is why
  "+r" asms after a last use did nothing), but an INPUT-ONLY zero-byte asm `__asm__("" : : "r"(v)); /* FAKEMATCH */` stays (volatile)
  and extends v's life / adds a ref (gate allows it). `"r"(fc)` after u0 broke the fc*24 tie with fc (orig u0/fc*24 in a2).
  Path: annealer hcf.py (kl/hce.py with pin lines frozen) from kn126: 126 -> 95; hcg.py (= hcf + input-asm insert mutation) from that
  line 102 -> 89 -> 79 -> 77; hand grid on 77 (r128/s9.py): h_ pin $17 -> $5 (orig a1) plus `{ int tu = (lc - fc + 1) * size - 2;
  u1 = u0 + tu; }` (orig operand order) = 73. At 73 the uv block is right except v1's `addu v0,t1,v0` operand order (the v1 t-form
  breaks the main block: 214). hch.py (hcg + pin re-register mutation, pins kept) 4 seeds x 1,100 steps: flat 73. Left at 73 (main block,
  0x15c-0x250): mh/mw/ly*mh regs (orig mh t0, product t0, mw t2; ours mh v0, product t2, mw t0), ox-lx (orig early, `subu v0,v0,t6`
  into ox's reg; ours late into the $24 pin = t8, but dropping or moving the pin -> 160+), z-store/id order (orig 108,36,60,84 then id
  in t3), left<<4 (orig a0, stored at once). Pins on mh/mw/q at 73: all worse. Tools: r128/ev.py (parallel score + sem: `python3 ev.py
  *.c`), gen.py (host: BASE OUTDIR SPEC.py -> uploads variants), hcf/hcg/hch.py. Runs h31-h34 (hch T12, hcg T8, 4,000 steps from b73)
  may still be going at handoff: `for f in h31 h32 h33 h34; do grep best s2/r128/$f/log.txt | tail -n1; done`; a best under 73 is a gain
  (check with ev.py), else `pkill -f "[h]c[gh].py b73"`. Gate note: the h_ line (`{ register unsigned short h_ asm("$5") = ...; }` on one
  line inside braces) does not fit gate.py's REG_ASM one-line declaration rule; reformat to a declaration line before any install.
  Helper ko (24 calls, default effort): no gain, stays 73. Cause found: ly is hard $17 and is mult operand 1, so ly*mh's product cannot
  tie to mh; `kc.moji_h * ly` ties mh/product/quotient into one qty (r128/ko_bA75.c.txt, 75) but that qty gets t1 because mw (tied to
  right's product, pri 2686) takes t0 first and the quotient lives to luid 192. Right split `right = ox - lx; asm("+r"(right));
  right = right * mw + left;` with no $24 pin = 75 (r128/ko_bZR2_75.c.txt; ox-lx still late, in t6). Ruled out: lyp copy of ly, ox-lx
  pins $2/$3/$8/$10/$12/$25/none, nine right forms, `unsigned int mwv` + input asms (int mwv fails sem: q division turns signed),
  z-store/id moves (290 variants), single asm/trap inserts on bA75 (330). Annealers from both 75 drafts: flat 75 at step 540 (killed).
  Next: on bA75 break mw's tie with right's product (mw outliving that mult in sched1 order) and shorten the quotient's life so the
  mh qty is allocated before mw. Helper names used up to ko (next kp).
- r127 (11-26 08:05Z to ~09:10Z, KMakeSp only, lead + helper kn): no gain, best is still s3's 101 (guest s2/r127/b101.c = s3/kp/out/kmakesp_101.c).
  Killed r21/r22 (right split on 105, best 109); right split on 101 = 134. New lever: an INT hard-register local
  (`register int ly asm("$17");`) takes when the var has a later zero-byte `__asm__("" : "+r"(ly))` use (101 has them): ly loads
  straight into s1 like the original (136 alone, guest r127/ly17.c). Greedy single pins on 101's named locals x $2-$25 (r127/gp.py):
  none beats 101. Full pin draft of the main block (r127/fp.py -> fp1/fp2): 439/453, frame 176. Helper kn (23 calls): ly@17+cy@15+ox@24
  = 115 (docs/local/s2_tools/r127/kn115.c.txt); register-correct draft 126 (r127/kn126.c.txt: every load 0x15c-0x1b0 in its original register, the
  X chain split `xa = gScreenX + KX; asm(+r xa); left = xa + LM + CX;`), only the order is off. Pinning lx/ya/lm/mw as separate statements
  (any reg) changes the frame (832 B / 144); q 844 B; id 848/176; the ly*mh product pin fails sem. Expression pins
  `({ register int t_ asm("$N") = kc.F; __asm__("" : "+r"(t_)); t_; })` on last_x/moji_h/moji_w/cursor_y/sp_enabled in 101, ly17, kn126
  (r127/ep.py, 39 variants): best 101 (cy@15 on 101 ties). Annealer hce.py (1,500 steps, T 10) from ly17: 108/128; from kn126: 116;
  from kn115: 113. Tools and drafts: docs/local/s2_tools/r127/ (one.py = compact diff of 0x15c-0x2d0; gp.py greedy pins; put127.py upload).
  Next: anneal ORDER devices on kn126 with its pins frozen (hce.py's delete/swap moves can drop pin asms; protect lines with `asm("$`),
  or s3's line. Helper names used up to kn (next ko). Weekly 43% at 08:10Z.
- r126 (11-26 06:55Z on, KMakeSp only, new lead; helper km running at 08:00Z): plain stays 304 (installed). The r125 161 draft is
  INVALID: the annealer's `+` operand swap (mut3.py regex ignores precedence) turned `bottom = (oy - ly + 1) * q + top` into
  `* top + q`. All of h4 (161-177) and h2 failed too; valid were 192, 216, f316, h1/best_173, dev141, dev143. New semantic checker
  docs/local/s2_tools/kl/sem.py (guest s2/kl/sem.py REF.c CAND.c ...): strips the zero-byte devices, compiles the region of REF and CAND
  as x86 functions (gcc -O1, uninitialized use = error) and compares sprite bytes and id over 40,000 random kc states. Guarded
  annealer kl/hce.py (= hcd.py + sem guard) and greedy kl/greedy2.py. Decisive new change (uv fold, open since r124): write
  `u1 = (lc - fc + 1) * size - 2; u1 += u0;` and `v1 = (lr - fr + 1) * size - 2; v1 += v0;` (u1/v1 set twice, so combine no longer
  merges v0's +1 into the -2): both -2 immediates come back like the original (kl/grid2.py counts them). 173 -> 198 alone, then the
  guarded annealer 198 -> 108 -> 107 (docs/local/s2_tools/kmakesp_edetach107.c, guest s2/kl/b107.c; FAKEMATCH, NOT installed;
  same 107 on -eglue). Flat at 107: greedy2, x = A; x += B splits (gen_split.py), uv store moves (gen_mv.py), the 6 uv statement
  orders (gen_uv3.py; u0 before v0 -> 314). Left at 107: ly t6 (orig s1, ours puts lx*mw in s1), left/top chains swapped (ours left
  t1, top a2; orig left a0 -> a2, top t1), load order after R2 (orig lx, R2, kx, ky, cx, ox, oy, cy), z stores (orig 3,0,1,2 with id
  reusing t3), uv regs (orig fr*24 t1, fc*24 a2). Every new draft must pass sem.py. Guest tmp pruned (6,900 stale t_* dirs).
  Later in r126: annealer round 3 (hce.py from 107, HC_T=14 HC_TMIN=4, 3,000 steps, guest s2/kl/j11-j14) -> 105 (seed 11;
  docs/local/s2_tools/kmakesp_edetach105.c, guest s2/kl/b105.c; sem.py OK; NOT installed); other seeds flat at 107.
  Helper km (22 calls, ~1,900 trials, no gain below 107; tool guest s2/km/kg.py counts diff lines in 0x15c-0x250 "main" and
  0x274-0x2c8 "uv" and prints ly's reg; at 107 main=50/61, uv=11): in the original no result ties to its first operand (left -> cx's
  reg, right -> the (ox-lx) reg, bottom -> the (oy-ly+1) reg, v1/u1 -> the tmp). `right = ox - lx; right = right * mw + left;` gives
  the original right shape exactly (147, greedy 145). The same split for bottom lets combine turn (b+1)*q into b*q+q. For left,
  `left = cx; left = chain + left` gets swapped by expand_binop (target == op1). lx*mw is our lowest-priority qty (s1) because kx
  issues after the mult (t43 vs t39); it needs kx before the mult. s3 (07:57Z) found an unsigned short / int hard-register local
  (`register int x asm("$N")`) pins loads and shifted stores; s3 runs that as an annealer mutation from this line. Next: right split
  + a bottom form that keeps the +1, kx before lx*mw, then anneal; ls2.py on a -dl dump shows the qty priorities.
  r126 end (08:10Z, lead at context cap): s3 holds the KMakeSp best, 101 at 840 B (guest s3/kp/out/kmakesp_101.c = my b105 + a HI
  pin `{ register unsigned short h_ asm("$17") = u0 << 4; /* FAKEMATCH */ sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = h_; }`;
  s3 owns the hard-register pin mutation, guest s3/kp hcp.py + mut4.py, and anneals from 101). s2/kl/sem.py now strips `register` and
  asm("$N") (s3's two regexes) and passes 101. Still running at handoff: s2/kl/r21, r22 = hce.py from b105r.c (105 with the right
  split `right = kc.offset_x - kc.last_x; right = right * kc.moji_w + left;`, start 138; 123/116 at step 400 of 3,000). Read
  `tail -n 1 s2/kl/r2?/log.txt`; a best under 101 is a gain (check it with sem.py), else kill with `pkill -f "[h]ce.py b105r"`.
  Next: right split on s3's 101, a bottom form that keeps the +1 unfolded, kx issuing before lx*mw. Helper names used up to km; next kn.
- r125 (11-26 06:18Z on, KMakeSp only, lead alone, no helper): plain stays 304 (installed). New line on the patch-17c profile
  `2.9-ee-990721-divnop-1104-edetach` (legal: gate counts it as -divnop-1104): 192 at 840 B with the original's frame (160, s7) and
  7 glued asms (docs/local/s2_tools/kmakesp_edetach192.c, guest s2/kl/b192.c; FAKEMATCH, NOT installed). Why it works: in sched1 the
  volatile chain gScreenX -> gScreenY -> gResV_div -> gResV_div gives X p100 > ly p97, so ours loads X/Y/R1 first and the ly*mh mult
  misses the slot before the trap, which lets q's divu go first. With `ly = kc.last_y;` in a local plus `__asm__("" : "+r"(ly))` after
  the first z store (edetach: invisible to sched1, but ly lives to there), ly/mh/mult issue first and top's divu precedes q's as in
  the original (faithful body f316 832 B -> 266 at 840). A second asm on top after `id = kc.sp_enabled` -> 216; greedy search
  (docs/local/s2_tools/kl/greedy.py: insert asm per var per line, delete, swap; strict improvement) 216 -> 192, flat. Left at 192:
  Then kl/hcd.py from 192 (4 seeds x 1,500 steps, guest s2/kl/h1-h4): 173, 177, 192, 161 (seed 4). Best now 161 at 840 B with 9
  FAKEMATCH lines (docs/local/s2_tools/kmakesp_edetach161.c, guest s2/kl/b161.c; NOT installed). At handoff (06:58Z) a greedy pass from
  161 was running (guest s2/kl/g2/log.txt, `end N` when done, best_N.c there); next: anneal from its result (hcd.py, 4 seeds, more
  steps), then read the diff. At 192:
  ly is in t2 (orig s1; q no longer takes s1), oy-ly issues before ox-lx, kx/ky/cx load order, uv fold (fr*24-1). Tools: kl/grid.py
  (variants JSON, 4th arg = profile), kl/mk.py, kl/hcd.py (hcb annealer with HC_CV profile, ly/id/fr..lc vars, uv weight 0).
  Guest t.py now knows -edetach, -edetach-easm, -eglue, -eglue-easm. The r124 annealers finished: device line 143 -> 141 (default
  profile, docs/local/s2_tools/kmakesp_dev141.c; on edetach it is 529). Helper names: next helper kl is still free (kl was the
  lead's scratch name this round; next helper km).
- r124 (11-26 06:00Z to ~06:40Z, KMakeSp only, lead alone, no helper): plain stays 304 (installed), device line stays 143. Two new
  tries, no gain. (1) Faithful plain body read off the original's operand order (mult first operands and addu chains):
  `left = gScreenX + kc.x + kc.last_x * kc.moji_w + kc.cursor_x; top = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div + kc.cursor_y;
  right = (kc.offset_x - kc.last_x) * kc.moji_w + left; bottom = (kc.offset_y - kc.last_y + 1) * (kc.moji_w / gResV_div) + top;`
  and `v1 = v0 + ((lr - fr + 1) * size - 2); u1 = u0 + (...)` (orig `addu v0,t1,v0`: v0 first). It scores 316 to 346 but is ALWAYS
  832 B or less (1,500 plain variants: grids v1 to v5, statement orders, z-store position, w/q/ly temps, 630 uv statement/store
  orders): the frame saves one s-reg fewer. In the original kc.last_y sits in s1 (long life: its `oy - ly` subu issues late at
  0x1c8, after the trap-gated oy load), so 840 B needs ly's sched1 life long enough to lose local-alloc. Ours keeps the fold
  `fr*24 - 1` (combine merges v0's +1 into v1's -2); the original keeps `+24 (s6), -2, + v0` unfolded, still unexplained.
  gResV_div is volatile (include/044_kanji.h), so its two loads are expected. (2) Annealer from 143 with uv-block weight
  (docs/local/s2_tools/hcb.py = hc4.py + 5 x mismatched lines in orig 0x23c-0x2d8; keeps g_<global>_uv<n>.c on any global
  gain): 143 has 39 uv lines; 500 steps x 4 seeds, combined 338 -> 335 (seed 4), no global gain. Runs u1-u4 (1,500 steps)
  were left going in guest s2/kk; read `ls s2/kk/u*/g_*` (a g_ file under 143 is a gain) and kill with `pkill -f hcb.py`.
  Fast plain grid: docs/local/s2_tools/kk/grid.py (guest s2/kk; 12 workers, ~100 variants in 7 s when idle), gen1-5.py write the
  variant JSON, one.py prints one listing, put.py uploads with scp. Next: make ly long-lived in plain C (a late use of
  kc.last_y, e.g. bottom computed after the z stores or after id) and check that 840 B comes back; then climb the faithful
  form. Done in part (grids v6/v7, gen6/gen7.py): bottom after the z stores brings 836 B (339); q = mw/gResV_div after the z
  stores too brings 840 B but 429 to 597; 48 L/T/R/q orders with bottom after Z: best 326 at 836. So late ly/q lives are the
  size lever; next climb from late0_q1 (840 B, 429) with the faithful forms. Helper names used up to kh (kk was the lead's
  scratch name; next helper kl).
- r123 (11-26 04:20Z to 06:05Z, KMakeSp only, lead alone, no helper): plain stays 304 (installed). Device line 227 -> 143 at 840 B
  (FAKEMATCH, NOT installed; local copy docs/local/s2_tools/kmakesp_dev143.c, guest s2/kj/s143.c). How: an annealed random device
  search (docs/local/s2_tools/hc.py + mut2.py + mut3.py, run as hc4.py; guest s2/kj): mutations insert `"+r"` pins on function-scope
  vars, dead `1/(E)` traps, asm-fed filler traps, `({ int t_ = kc.F; __asm__("" : "+r"(t_)); t_; })` load pins, delete devices,
  move or swap lines, swap `+` operands; a size other than 840 B costs +1000 (the first run drifted to 856 B: some dead traps DO emit
  a beql/break when nothing earlier gates them in sched2). 3 evaluations per step, about 4 steps/s. Three seeds from 227 all settle at
  143 (flat for 2,000+ steps with restarts); two seeds from plain 304 settle at 259/276. The 143 draft's register map is worse (8/13),
  so score and map disagree; what is left at 143: regs from X (t2 vs a0) on, kx X+kx ahead of ky/cx, the uv block at 0x24c
  (ours loads last before first). Hand tries (kj grids v1-v7, ~600 variants): a chain of 4 xa pins with kc.x read after the w trap
  (p6n4) gives kx v0 but moves ky/lx/ox (262); gating cx/cy behind the filler, filler fed by ky/lx/R/kx/q, xa traps: no gain; trap
  rule seen in the dumps: the div_trap template prints nothing when it has an anti dependence on an earlier trap_if (sched2 LOG_LINKS).
  Sibling-style rewrite (coordinator tip from s3's Ls5Make): no close exact sibling with this math in 044_kanji (KPutsSPControl* only
  share the `(expr) << 4` stores); 30 plain store/temp orders: none below 304. Map reader that parses both columns correctly:
  docs/local/s2_tools/kj_map.py (the old ki.py/kg.py reader skipped right-column lines with a marker). Next: start the search from
  143 with block-local scoring (uv block alone), or a fresh plain body; stop it when flat. Helper names used up to kh (kj was the
  lead's scratch name; next helper kk). Guest scratch pruned (kj/g, d1, d2, c_* removed).
- r122 (11-26 04:00Z to 04:20Z, KMakeSp only, lead alone, no helper): stays 227 m10 (guest s2/kg/best_227_m10.c, = s2/ki/base.c); plain 304 installed.
  Cause of kx a2 FOUND: local-alloc's INSN_SCHEDULING fake lifetime. block_alloc first tries each qty over [birth-1 insn, death+1 insn]
  and marks that widened window. ox (allocation order 8) is loaded in sched1 the insn right after kx's last use (X+kx plus at t44 slot 2,
  ox load t45 slot 1), so ox's widened window covers kx's death; kx (order 33) falls to a2 although v0 is free in its real window. The same
  rule explains ky a1 in the original. Fix needed: X+kx issued at t43 (kx life 10 < ky 12, so kx outranks ky, and a gap before ox); at t43
  the filler trap (p72) and cx/cy loads (p69) beat the plus (p66). cy t4: filler asm output r283 holds t4 over 114-136, and cy (pri 588)
  is allocated before lx*mw (555). Tools: instrumented cc1 guest s2/bld/la/gcc/cc1 (DW2_LA=1 prints each block-local qty in allocation
  order: birth/death in half-insns, priority, regs blocked over fake and real windows, result; source patch docs/local/s2_tools/la_patch.py,
  built from a copy of od5d, so local-alloc input equals -divnop-1104's; same 227 output). Table: docs/local/s2_tools/la_ki.py (guest
  s2/ki/la.py SRC TAG). Grid: s2/ki/ki.py BASE VARS (kh.py writing to ki/g). Sched1 printer: s2/L120/so.py on a --dump S
  --flag=-fsched-verbose-5 dump. Ruled out (sidecar s2_r122_ki): ox pin forms, filler inputs xa/x0/left/kx, oy trap before ox, xa traps
  and asm-fed xa traps at 8 places (a4 before q: 840 B, kx v0, but kx loads at 108 and cy goes to s1, 414). Next: raise the X+kx plus
  above 69 or hold cx/cy and the filler trap off t43 without moving kx's load; check every try with la.py, not only the score.
  Guest scratch pruned 11-26 04:15Z (coordinator ask): old bld build trees, tmp, and every helper's grid subdirectories are gone; top-level
  drafts and scripts kept. Helper names used up to kh (ki was the lead's scratch name; next helper kj).
- r121 (11-26 02:42Z on, KMakeSp only): plain stays 304 (installed). Patch 16 does not help this line: best_212 is 216 on
  -easm and 235 on -easmdel, and a 300-variant device search on -easmdel got 231 (sidecar s2_r121_p16; guest t.py now knows
  both profiles). New angle that works: match block 5's local-alloc register map first (the original's map is plain priority
  order: {gResV, kx, ox, oy} v0/v1, X a0, ky a1, cx a2, R2 a3, mh t0, Y t1, mw t2, 0xffff t3, lx*mw t4, 42 t5, lx t6, cy t7).
  Map climb kd 5/12 (234) -> ke 6/12 (236) -> kf 8/12 (228) -> kg 10/12 at 227 (guest s2/kg/best_227_m10.c). Levers:
  `left = cx + x0` with the X chain in its own var ties left to cx (a plus's result ties to a dying first operand); a value
  held in a variable with a late zero-byte asm use gets a longer life and so a LOWER priority (unsigned w for moji_w; the top
  quotient held in p with a late `"r"(p)` x3 use; a late `"r"(top)`); empty `__asm__("")` fillers before those late uses
  stretch only those lives; trap_ifs and asm outputs are real local-alloc qtys. Left at kg: kx a2/v0 (some phantom holds
  v0 in sched1 pos 20-27), cy t4/t7 vs lx*mw t7/t4. Grid script with the map printout: guest s2/kd/kg.py (copies in kf/, kg/).
  kh (no gain, sidecar s2_r121_kh): .lreg dispositions are final; kx r204 (sched1 20-27) skips a v0 that no local qty holds,
  and the filler r283 skips a free v1, so find what blocks v0/v1 there FIRST (read local-alloc.c find_free_reg/block_alloc
  for this case: hard regs live into the block, the R2+q LO-class tie, qty_phys_sugg), e.g. with the instrumented cc1 in
  guest s2/bld; parser kh/lq.py. cy t4 is the filler phantom in t4. Briefs docs/local/s2_tools/brief_r121_k*.md. Helper
  names used up to kh (next ki). Calls: kc 19, kd 21, ke 18, kf 26, kg 23, kh 21.
- r120 (11-26 01:57Z to ~03:05Z, KMakeSp only; claim renewed 00:39Z, still s2's): plain stays 304 (installed). Device line
  221 -> 212 at 840 B (guest s2/kb/best_212.c, FAKEMATCH, 6 devices; NOT installed, devices only for a whole MATCH). Lead answer to
  r119's open question: the r5900 model has one memory unit and two alu units, so the 42 li's only fill alu slots; the load order
  after top's divu is priority + readiness among loads (printer docs/local/s2_tools/so.py, guest s2/L120/so.py: issue index, clock,
  prio, unit, ready list). sched2 inherits trap gating from sched1's issue order (jz). ka: the k trap replaced by an mw-fed asm
  filler trap `{ int t, dmy; __asm__("" : "=r"(t) : "r"(kc.moji_w)); dmy = 1 / t; }` + split `left += kc.cursor_x` = 227 with the
  original's lx, R2, kx order after the divu. kb on 227: ox asm pin in right + dead 1/(kc.offset_y) after bottom + cx pin in place
  of the cy pin = 212 (registers only). Left: oy loads before ky/cx at 0x1a0 (ours lx R kx oy ky ox cx cy, orig lx R kx ky cx ox oy
  cy; on 227 q's R2 trap 393 issued ahead of ky in sched1, so sched2 gated ky/cx/ox/cy and oy 106 led), t-reg drift from 0x164 (mh a1
  vs t0), uv block 0x24c+. Next: dump sched1/sched2 of best_212 (kb did not) and see what makes oy lead; brief pattern
  docs/local/s2_tools/brief_r120_kb.md (fix its scratchpad path). Helper names used up to kb (next kc). Calls: jz 21, ka 22, kb 22.
  Weekly 31% -> about 35%.
- r119 (11-26 00:39Z to ~02:30Z): _getRef0 MATCH, plain C, 1072 B (gated and recorded 3982b3d3, merged by main 01:10Z): jq 103 -> 15
  (ref0 store as `*(u_char **)((u_char *)&_mbcont.e[0].ref0[n] + _mbcont.cur * 320)` gives the original's (n*4)+(cur*320) sum order,
  which fixes the last block; `ac->stride` after `ac->src1`), js 15 -> 0 (chroma head order fy, flags, cmy, cmx, ac->shift, off: a
  global-alloc near tie, 625 vs 652, flips when cmx's sra wins the sched1 luid tie). Only s2 row left: KMakeSp. `claim.py next` is empty.
  KMakeSp: plain stays 304 (installed). ju proved the plain priorities are structural (top's trap is a load barrier; X = R1+2 = trap+4 =
  R2+5 = bottom_udiv+7, ly = top_udiv+6), jx found no real-shape structure (inline helpers, SEAT_RECT stores, preexpand_calls: 353-447) and
  that the original's bottom stores DO feed first/last, so the missing piece is a hidden zero-byte trap ready at product time between
  trap1 and R2. Device line (dead `{ int dmy = 1 / (E); }` traps, emit nothing; plus zero-byte `__asm__("" : "+r"(v))` pins, now allowed
  by main's gate c45777ef, FAKEMATCH): jp 242, jr 224, jv 221 (guest s2/jv/best_221.c: traps P=last_y*moji_h, w=moji_w,
  `q = kc.moji_w / gResV_div;`, k=kc.x after top + a cy asm pin in top). jw: the k trap lifts kx before top's udiv (orig loads kx after R
  dies, v0-a3 all busy so mh/product/quotient get t0); its replacement must gate ox/oy without lifting kx; jw/split_cx_231.c has better
  lx/ox regs. jy (last helper of r119) tried post-udiv gates and, on the lead's hint, a REPEATED (cse-folded) division as the natural
  hidden trap: no gain (sidecar s2_r119_jy; repeats do not fold, a kc.y trap in place of k 228). Open lead: why sched1 runs the 42
  constants (prio <= 47) ahead of the ready lx/kx at slots 46-54 (haifa ready-list ranking); start the next KMakeSp helper there.
  Helper names used up to jy (next jz). Brief rules: docs/local/s2_tools/common_r119.md (copy to your scratchpad, fix its paths). Calls 12-26 per helper. Weekly 31% at 01:55Z.
- Decision 10 (Daniel 11-26 00:17Z, WORKFLOW_V2 e01bc26f): rules are guidelines where they block a byte match; change them when that
  gets one (main still proves every existing match). Auto mode may still refuse rule-loosening edits until Daniel says yes in the thread.
  CollideWithParticle: main added EE_VU0_COLLISION_PROJECT_FLAGS to include/ee_macros.h (main-collide ac8d1436); after it merges, merge main,
  install from that macro (tier exact-macro, FAKEMATCH note naming the two devices: no volatile/clobber, andi masks in the asm text), gate.
  DONE r118: MATCH, gated and recorded at 40e1e787 (moved to the TU profile divnop-1104 + 991111-01-swap; the old divnop/991111a had no sibling left).
- r118 (11-25 23:41Z to 11-26 ~01:00Z): CollideWithParticle MATCH (above). _getRef0 295 -> 103 (plain, 1072 B, prologue exact; installed
  ad861c21): jc 254 (flagsc local removed, size fixed), jg 246 (mc1 `sel*4|fy*2|flags` + fy/flags defs moved: cy/cx global tie), ji 237,
  jl 103 (on jj's o2 = stride after `cy = mvx / 2`: reuse tx for ctx and off for offc, tail buf/src0/src1/mcidx). Left: tx/off a3 vs a2 with
  s = by>>1 a2 vs a3; 16/sllv/320 loads at 0x1a0; chroma head 0x260; last block. jn (no gain) traced it all to the last block's local-alloc:
  fix the nmc-address sum order there first (sidecar s2_r118_jn, jd); tx/off/s then follow by preferences.
  KMakeSp 308 -> 304 (installed e412b4fc): a fresh 840 B plain body with a bitfield xyz view (`unsigned int x:16,y:16; z:32`, alias set 0,
  gives the original's store/load dependences without a pun; je) + cursor terms first (jh). Listing read (s2_r118_jk and the jm brief): the
  original IS left = X + kc.x + lx*mw + cx; top = Y + kc.y + ly*mh/R + cy; right = (ox-lx)*mw + left; bottom = (oy-ly+1)*(mw/R) + top, with
  last_y in s1 and the 42s in t5,s4,s2,s3; that form costs 8 B in ours (one s-reg fewer). jm (no gain): the original's oy-ly subu must
  depend on something after top's mflo (a dependence, not a tie); no C form found yet (sidecar s2_r118_jm).
  Lever of r118: variable reuse (one local for two values) merges allocnos and changes conflicts/preferences (jl, _getRef0 237 -> 103).
  Helper names used up to jn (next jo). Calls: all helpers 19-26. Weekly 27% at 01:00Z.

- r117 (11-25, 22:42Z on): InitGraphics MATCH (iS: `int t=58; if(!depth32)zformat=t; else zformat=48;` so jump1's cmove makes no 58 copy
  and the LUID tie goes to li 58). _getRef0 611 -> 295 installed as nonmatching over iT/iV/iW/iY/ja (ja: `cnt = 16 << fld; ay->stride = cnt;` gives fy s4 and
  n spilled; left: last-block (plus n*4 cur*320) operand order, tx/off t0 vs a2 at 0xc8, luma-tail order, +4 B; sidecar s2_r117_ja).
  KMakeSp stays 308; fresh 840 B line 407 -> 361 (iZ: top's y stores right after top; s2/iZ/best_361.c); exact sched1 cause in sidecar
  s2_r117_iX/iZ. Next: KMakeSp from 361 (kc.y issues at 0x184 where the original has moji_w; z stores must not hang on trap2);
  _getRef0 from 295 (ja's 'Next'). Tools: `--flag=-fsched-verbose-5 --flag=-dS --flag=-dR` works (hyphen spelling; s3 tip), s2/iX/deps2.py,
  s2/iZ/chk.sh, s2/iY/gr2.py + lb.py, s2/iW/pri.py, s2/iV/cmp.py. Union reads get alias set 0 (s3 lever; failed on KMakeSp).
  Helper names used up to ja (next jb). Calls: iS 11, iT 23, iU 19, iV 23, iW 23, iX 19, iY 21, iZ 20, ja 21 (all under the cap). Weekly 23% at the end of r117.
- r116 (11-25, 22:21Z on): only four s2 rows are open (all others in owners.tsv are exact; CollideWithParticle is closed at 33 by ruling).
  InitGraphics 6 -> 2 (lead, committed as nonmatching): `mode` set after the height ternary fixes the xori/224 local-alloc swap; only the
  li 58/48 order at 0x6c is left (sched1 tie, LUID: jump1's zformat default 969 precedes the 58 temp 1003; equal priority, weight, dep count).
  KMakeSp: iO no gain (sidecar s2_r116_iO; 4 textual /,% by 42 gives 840 B, best_size840.c 431); iQ on the xy load order.
  _getRef0: iP got the frame-176 form (646), iR read the global-alloc priorities (sidecar s2_r116_iR: needs ref > n plus t-reg pressure).
  KMakeSp after iQ: 407 fresh body, trap-group tie (s2_r116_iQ); moved on at the cap. All three rows have a recorded next lead. Guest t.py now knows 2.9-ee-990721-divnop-1104 (the repo variant, not tcid/b_r00A, whose cc1plus differs).
  Helper names used up to iR (next iS). Calls: iO 23, iP 20, iQ 24, iR 24 (all under the 25 cap). Scratchpad brief pattern: common.md with "STOP after 25 tool calls" (iO kept to 23).

- r115 (11-25, 21:45Z on): matched PadFlush (500, plain C, iK) and KCNT_DrawCombo (1,428, plain C, iL). PadFlush is still on
  990721-divnop-olddor (its siblings are on 1104, where it also matches); main re-profiles it (sessions do not edit an exact unit's compile line).
  Rows now (from main 21:58Z; all olddor units moved to 1104, so a new match in a moved TU uses 1104 = t.py --cc1 /home/dw2/dw2-cache/tcid/b_r00A/cc1):
  KMakeSp (308, iM: no gain, see sidecar s2_r115_iM, fresh body s2/iM/best.c has 0x0-0x158 exact), InitGraphics (6 after iN, installed as nonmatching on 1104: left are the xori/224 local-alloc swap and one li order, see sidecar s2_r115_iN; next try a form that changes r92/r375 live length),
  _getRef0 (611, not started: s3-style plain rewrite from the listing, the seven-spill frame 176 is the target). All three claimed.
- Levers of r115 (tell s3):
  1. An inlined function of the TU called with its own globals' current values (`SetPadRepeatVCount(g_ui32Repeat1st, g_ui32Repeat2nd)`)
     leaves zero bytes (reload_cse drops the no-op stores, flow2 the loads) but its pseudos hold v0/v1 in local-alloc.
  2. An array-element address passed straight as an inline parameter (`InitWork(&g_aPadWorkData[port])`) has no alias base in gcse,
     so PRE does not hoist loads over its stores; a local `p = &g[i]` keeps the base.
  3. `t = &Global;` set where the exact sibling sets it (inside the outer loop, before the inner loop) and `t->field` reads change the
     inner preheader's local-alloc (KCNT_DrawCombo 208 -> 0). An odd preheader order may be sched2 following register chains.
  4. Sched1 issues the store that carries REG_DEAD of a shared constant first, the rest in LUID order: a reversed pair of stores is
     natural source order. madd is refused when the addend is set in the same block (mips.c r5900_madd_profitable_p).
- Per-row briefs: scratchpad common.md pattern (rules + t.py line with --cc1 b_r00A); fresh guest listing s2/lst/<UNIT>.txt (lst_r115.sh).

## Earlier (r114)

- Main is moving the 444 olddor units to 2.9-ee-990721-divnop-1104 (coordinator, 21:42Z): do not edit the compile line of any exact unit meanwhile.
- r114 (11-25, 21:10Z on): matched battle_algo (800, FAKEMATCH unused array, iJ), SearchLine (1,304, plain C, iI) and AddStripSpr (1,996, plain C, lead;
  on main's new 990721-divnop-1104, patch 15 = Sony's 4 Nov 1999 reload fix). Rows left here: PadFlush (500, 2) and KCNT_DrawCombo (1,428, 208); both
  sidecars have an s2_r114_lead entry with what is ruled out. CollideWithParticle is closed.
- Levers of r114 (tell s3):
  1. Plain source first: AddStripSpr's draft carried locals that compensated for the wrong reload code. Re-try open drafts on 1104 with their
     compensating locals removed; a rescore of the draft as it is shows nothing. t.py has no name for 1104 yet: pass --cc1 tcid/b_r00A/cc1 (cc1plus).
  2. A do { } while (0) macro inside a loop adds 1 to the weight of every ref in it (flow's loop depth, so allocation priority). When a spilled or
     callee-saved choice is wrong, use a plain { } block macro (SearchLine: 297 -> 59 from this alone).
  3. Replace an index local with `first + i` at each use: the giv's init comes after the hoisted invariants.
  4. `if (Calc()) return 1; return 1;` tails survive when the second return's label has another entry: nested ifs that end in their own return 1.
  5. Assign an array element's address to a pointer variable (`mine = &army[a][b]`) to get side*K + (army*k + base); a direct member read adds
     (side + army) + base. Order of two div statements sets div_trap order, and traps hold back later loads (battle_algo).
- Parallel runner: docs/census/notes_s2_run.py (guest `s2/r114/run2.py v.json UNIT PATTERN [t.py args]`, v.json = {name: whole source}).
- Levers of r113 (try them on every row and tell s3):
  1. Wrong field type (init_stage_fog): after reload an argument register holding a pointer has no alias base, so in sched2 stores through it
     conflict with other stores by ALIAS SET only. One retyped field (int to float, or a union member) gives all other stores one more dependent
     and beats the tied insn. Check other units' view of the same struct first (CheckDispUnit had Fog_inf as six floats).
  2. Repeated division (g_EventSetCinemaScope): write the `/` or `%` expression again at each use, no local. cse folds the divide, but the
     duplicate's div_trap stays as a zero-byte insn that orders stores in sched1/sched2 and lengthens the divisor's life. One `break 7` in the
     listing with oddly ordered stores around it, or a divisor in a high register, is the sign.
  3. Dead backward goto (InitFaceAnim; also init_event_motion, InitSelectCharaModels): 4-insn arm = one NOP; the arm's last two statements must not
     be counter then cursor zeroing; explicit -1 local for the set-up order; empty do{}while(0) before `offset +=` evens sched2 dependents.
- PadFlush ideas (lead, untested): the high part of g_aPadWorkData must not get v0 in the last preheader. Draft's `stride`/`rows` locals are
  compensation: the original looks like three inlined static clears with 432 hoisted; repeat a division-like zero-byte insn, or make the last loop's
  counter share with loop 2 (`(int)port < 2`), so that PRE hoists next = port + 1 there as in the first two loops.
- The gate may hang in a guest ssh call (r112, 10 minutes with no guest process): stop it, merge main, rerun.
- What worked in all three: the helper starts from the listing (guest `s2/lst/<UNIT>.txt`), drops the draft's compensating locals and
  devices, uses the exact siblings' form (helpers, macros, profile), and combines 2 to 3 changes that each score worse alone.
  Launch text pattern: the hX brief (name the row, guest dirs, lst file, the solved examples below, hard stop); `brief_1125.md` carries the rest.
  1. msSePointEnv: a reload of a counter stands at the HEAD of the join block in sched2; reorg finds it redundant on the branch path and
     retargets the branch past it, so it looks as if it belonged to the other arm. Plain helper calls, `operation << 28` inside the helper.
  2. move_comalgo: the right shared counter (j) alone scored 54; giving another loop's counter its own variable fixed the order.
  3. SetViewOneShot: profile of an exact sibling (divnop + swap) + ordinary ee_copy16 (swap fills the b slot) + native `/`.
  4. draw_event_flag (hW, device): a term combine proves zero but cse and flow do not, `((x << 1) & 1)`, `((x & 1) >> 1)` or `((x * 16) & 0xf)`
     on an X live into the block (unset local or a variable set in an earlier block), leaves `(use (reg X))` at the block head: a zero-byte
     sched2 issue slot. X's hard register must not be set early in the block. FAKEMATCH, only for a whole MATCH; try plain forms first.
     Try it next on g_SetEventNameDynamic, g_EventSetCinemaScope and any other "one slot late" row, with each candidate X.
  5. ScissorTriangle (hX, plain C++): all stores of a tag pair through one union; output loop as a guarded `while (1)` with the test as a
     bottom break (no LOOP_CONT dominator, so loop.c keeps a giv's init at the loop end); cross-jumped copies of a push in both arms.
- Guest `s2/hU/lib.py`, `tpl.py`: shape and register differences scored separately (0.35 s per variant); copy and set ADDR, SZ, dirs.
- Profiles: 7 compilers x 5 assemblers on the remaining nine rows (r111/prof.py): no profile changes any score below the recorded one.
- Lever of r110 (KCNT_DrawCount): an insn in a branch delay slot may come from the block BEFORE the branch, not from the target:
  `cond1 || (t = G, !x && ..)` loads t between the two tests, so it is global, not moved by loop.c, and leaves the arm's head.
- From s3: signed `size/16` where a draft has `size>>4`; a statement-expression macro with a local array frees its slot for later inlines;
  `-fno-sched-interblock` shows leaf-block region drops (trial only).
- Guest inodes: pack finished helper dirs with `s2/pack.sh` (verified archives in `s2/arch/`).
- `install.py` reads and checks the source before writing and refuses an empty or body-less file.
- r109 levers to try first on the parked rows:
  1. Guarded inline: a static inline setter whose parameter has an exact sibling's default/clamp guard (`if (!size) size = 24;`), called with
     constants. The guard folds to nothing; the parameter is a pseudo set on two paths, which changes sched1 and allocation. Both parts needed.
  2. Forced label (FAKEMATCH, last resort): `static void *keep = &&l; do { l: ; } while (0);` puts a live label behind a LOOP_BEG note:
     p2align 3 pad (a lone nop before a block) and no jump-over-jump inversion. It disables loop.c for the loops around it, so use cursors.
  3. `col = row[i]` after a counted loop: the exit index is known only after loop.c, so cse2 folds it and gcse cannot make a register copy.
     Copy i to another local before resetting it so that the order of the resets stays free.
  4. Cursor first in the for-increment list (`col += 4, src += 32, i++`) gives the original's addiu order in copy loops.
  5. Array brace initialisers, `int v[2][2] = { {..}, {..} }` from non-constant pointer reads: store_constructor emits one (clobber (mem:BLK)) per
     brace level (3 here): zero-byte refs in sched1's 32-entry pending list; also gives the 16-byte temp copy. C++ structs use memset instead.
  6. A value stored through another alias set (`*(void **)p = 0` among u32 stores) loses its output dependences and frees a sched1 slot.
  7. A constant local set twice, not consecutively (`dc = 0; .. dc = K;`), is not hoisted by loop.c; a single set is.
- `docs/local/s2_tools/slw.py` is the SetLightWithLocal grid (pattern for a many-variants grid over whole bodies); `prof.py TU` prints the
  profiles of a TU's exact units; put.py needs an absolute Windows path.

## Levers of r108

- Block macro with plain `{ }` expanded in every switch arm (not do/while(0): loop-depth ref weights; not an inline function: LUID order).
- A .sdata int read by lui/addiu + lwc1 0(reg) + cvt.s.w is a spilled constant-equivalent pseudo reloaded through the constant pool
  (`int intervals = 7` early, used late): drop the invented extern and bind the .sdata section.
- `a = b = K` for store pair order; `offset = x*32 + z*512; p = (T *)((char *)base + offset)` for the address add order.
- Index loop with `p = &a->v[j]` and the full result computed in each arm (inline helper with several returns), stored once after the join.
- A wrong prototype return type (void/int/bool) changes registers after the call: check it before register hunting; permute ctor statement order.
- One function-scope pointer shared across arms and loops; `l = x; r = l + w; x = r + 1;`.

## Helpers

Wait for the helper's real hand-back message before writing anything about its result (on 11-25 this lead invented an hG report
and recorded a false complaint about it; corrected the same day).

Brief: `docs/local/s2_tools/brief_1125.md` (one row, one name, guest scratch `/home/dw2/dw2-cache/s2/<NAME>/`; names hA to hG used).
`docs/local/s2_tools/setev/` keeps the 11-20 SetEv sources. `s2/hC/cc1_arr` (DW2_P07OFF=1 DW2_ARR=1) prints allocate_reload_reg
choices. A helper costs about 160k to 265k of its own tokens for one row; helper reports here cost 1k to 2k.

## Tool lane notes

Ranking-rule half done 11-25: no rule (`docs/census/notes_s2_sched2_rules.md`, copied to residue.md by main). Not done: zero-byte-insn
sources (small-struct initialisers in registers, function-value CLOBBER) for the four sched2 rows.

## Levers new today

Dead u8 arm (`u8val & 0x100`) raises flow's set/ref counts (birthing boost, priorities); standalone body plus the no-clobber vadd
helper; a fully duplicated arm advances last_spill_reg before jump2 cross-jumps it; `id*K+(base+off)` through a helper gives the daddu
copy; pointers assigned at the top in struct order; declare a pointer per arm; drop zero-byte parameter copies.

## State (update every round)

- 11-25 r115: no helper in flight. Claims: KMakeSp, InitGraphics, _getRef0. Weekly 20%. Helper names used up to iN (next iO). Calls: iK 20 / 164k
  (MATCH), iL 24 / 178k (MATCH), iM 33 / 245k (no gain), iN 35 / 243k (69 -> 6). Helpers ran past the 25-call cap: say 'stop at 25' twice in the brief.
- Last match tip recorded: 01b97805 (proof base 280e9d34); later commits hold the KMakeSp note, InitGraphics at 6, this handoff and the round report.
- 056_eventini is uniform on 990721-shortloop + 991111-01-swap since r112 (a new match can only be gated after main has merged its sibling's profile).
- `docs/local/s2_tools/install.py UNIT SRC KEY NOTE [cv av]` writes a MATCH source and sidecar; then commit, gate, record.
- A helper's reported tokens include the fixed prompt (hI: 196k for 28 tool calls, hH: 285k for 52); ask for fewer, larger batches.
- `docs/local/s2_tools/vr.py VARFILE` (guest `s2/vr.py`): scores a dict of string-replacement variants of one unit in parallel.
- Keep startup output small: do not run `git branch -a`, `ls` of guest s2/, or whole sidecars (about 60k tokens were lost to that).
- Context rule (coordinator, 11-25): restart at about 150k message tokens (about 225k total).
