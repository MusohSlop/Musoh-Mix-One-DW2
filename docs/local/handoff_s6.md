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
Gate OK + recorded: tip 62f7a1dc (eu +53 vs main). Work runs in two worktrees: s6 (TUs 025 027 042 046 051 052 071 072)
and s6b (050 053 061 081 098 099 114 123 164 250); s6b is merged into matching-s6 before each gate.
- Branch s6-eu-headers c9524e83 (NOT gated, include/ change for main to re-prove): include/053_ending.h EU sector arm,
  cherry-pick of s8's 254_videodec.h (9299f8c9), and 12 rows (053 x7, 250 x5). rtry over all includers JP/US exact.
- 098_feffect Update__9CEffect2D migration (matching-s6b 74595585) is reverted on matching-s6 (62f7a1dc): the gate
  wants a full proof ("function ownership changed 0x2ceca0", 66-function legacy file). To bring it back after main's
  proof: `git revert <the revert>` (a plain re-merge of s6b will not re-add it).
- Patterns: frame counts x5/6 via per-file guarded `#define FR(n)` (not always: follow the diff values; killcnt 120->104);
  per-frame steps go up (alpha 4->5); 50 ticks/s clocks; PAL sizes 448->512 and x/y origins; disc sectors; float
  literals that become .lit4 loads; bindings_eu (EU .rodata ~+0x3840..0x3860 vs US, .data ~+0x3900; scratchpad
  eubind2.py, gpl.py for gp-relative .lit4). Suggest main: DW2_FRAMES(n) in region.h; MC2_WIN_Y in 050_memcard.h.
- Open: 046 scenario_chouhan_allies (@0xc0a, EU loop keeps i dead: a1 base, bne not bnel; draft scratchpad chou_fr.c);
  081 TITLE_Init (score 2 @0x2b4, two-instruction order before GSPRM_InitTilePacket); 061 ExecSplashFallsSmokeRise
  (unmatched in JP too; float K at gp-27452 US / gp-27136 EU unread); 050 control_cont_proc (EU 1380 B: 11-case
  switch + BGM fade-out), MusouMCardGameStartKakunin (.rodata shift ambiguous); 053 EnidingInit, MojiControl,
  StillControl, ending_funccall, still_anime_set; 098/099/114/123 rows (s6b round 4 was running at handoff).
- matching-s6b tip 6a0b3819 (NOT merged into matching-s6, NOT gated): 10 more EU rows (098 x8 incl. new Init__9CEffect2D,
  099 _GLOBAL_$I, 123 Update__8CScene07). They migrate from multi-function legacy files (slot_A 66 fns, slot_A299,
  slot_D273), which the gate sends to a full proof like 74595585; hand to main with 74595585. Patterns: PAL 640x512
  frame buffers 0x8c000->0xa0000, ZBUF page 0x8c->0xa0, 3 buffers 0x1a4000->0x1e0000; fixed screen sizes replaced by
  g_pDisplayInfo reads (signed /2, /4); alpha start moved to a multiple of the new step (96->95).
  Left in s6b TUs: 098 AddChunkFrameBuffSpr (needs bindings_eu .rodata), 114 Translate/RotateZ (new), 050 Kakunin.
- Note TITLE_ContManage's ISR volatile now carries a FAKEMATCH "not a device" tag (gate rule for moved lines).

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
