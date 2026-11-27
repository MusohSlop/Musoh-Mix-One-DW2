# Handoff: s7 (EU lane, 11-27 01:25Z-02:40Z; US section of 11-26 below is done and merged)

## State
- Branch matching-s7 (worktree worktrees/s7), main 613d944f/924811de merged in at 84f8ccbd. Helper worktrees
  worktrees/s7a, s7b, s7c (branches matching-s7a/b/c), clean. Helpers edit uncommitted there with
  local-runtime/us2/tu_helper_brief.md + local-runtime/us2/eu_addendum_s7.md; s7 commits there, rebases onto
  matching-s7 and fast-forwards it.
- 79 of 81 s7 EU rows MATCH in rtry, JP and US unchanged. Main merged eu1 (029/034/058/060/254 headers);
  eu2 proves up to 193cfc1b. After it: c1bb90e7 (112 Update, 101 SetupObjects draft) and the moving_cut_disposal commit.
- The gate fails for every lane with FULL_VERIFICATION_REQUIRED (check_changed.py bug, fix with main's eu3):
  re-gate matching-s7 after eu3. Earlier gate: only include/ headers blocked (main proves those).

## Open (parked)
- set_motion_effect (021_frame, 2404 B, came from s2 11-27): EU same size, MISMATCH @0x168. Left: `lwc1 $f20` (cur)
  before the `lhu` (unsigned motion) at 0x168/0x170, and sound-block regs (original entry s0 / se target s1 / ch s3).
  History keys eu_s7a, eu_s7a_r2 in the sidecar; scorer scratchpad\s7atS.py (DUMP=1 + ana.py = global-alloc order).
- set_motion_effect after 17b2f215 (sound-frame target in bone): EU score 30 @0x168, JP/US MATCH. s6's diagnosis (11-27 03:44Z):
  score 30 on divnop-1104 too, 174 on plain 990721. The 0x168 swap is a sched1 tie in block 13: gcse PRE inserts the HImode
  f->motion load (uid 2313) late in the block, after the and of ride->flags; it and the cur load (uid 306) both have priority 2,
  so the smaller LUID wins. The original needs the lhu earlier in the insn chain than cur; an explicit `unsigned short motion`
  local is worse, so the form must keep PRE's HImode register. The sound-block s0/s1/s3 permutation (target s1, ch s3, entry s0)
  is still untried by s6; s7 thinks the target's priority must fall below entry's PRE pseudo (0.16). Diagnostic cc1 with
  DW2_PRE_KEEP=uid,... at guest ~/dw2-cache/f1/bd.
- __8CGrayOutii and SetupObjects__8CScene00 went to the Fable session 11-27 02:25Z (GrayOut matched at matching-f1 763d7f38).
- __8CGrayOutii (154_GrayOut, src/game_cpp/154_GrayOut/__8CGrayOutii.c): EU score 2. The EU original schedules
  `move v0,a0` before `sw 256,4(a0)`; every store order, base type, ctor form, volatile and 7 compilers tried (eu_note
  in the sidecar).
- SetupObjects__8CScene00 (101_Scene00): EU body done (no FixTexture in the last loop, Trace bindings_eu); size, opcodes
  and registers identical, only spill-slot offsets differ (EU B=292 A=296 ... X=368 Y=376; ours X=292 Y=296 B=300 ...).
  Slots follow gcse PRE hash buckets (table size from insn count): look for source shapes that shift the insn count at
  gcse time by 8+ without changing code. Ten variants tried.

## Levers found (EU)
- Read every EU constant from the EU code (most 60 Hz values x5/6, not all); PAL 512-line y/clip values; EU disc sectors
  move; literal pools move, so bindings_eu entries (confirm from gp-relative lwc1 / lui+addiu; gp = .lit4 start + 0x7ff0).
- 50 Hz first-frame test `fptosi(x / 1.2f) == 1` (needs the 1.2f .lit4 binding); `__attribute__((const))` fptosi keeps
  a value in its s-reg across the call.
- Float-first callee prototype puts the $f12 move before the int argument moves (RunFaceMotion, normal_action).
- A buffer that grows needs a separate tail-shift macro (060 BRI_TAIL).
- A loop base pointer set twice per iteration keeps a separate offset counter (moving_cut_disposal).

## France / Germany (11-27 04:24Z, not started: weekly usage at 80%, the lane cap)
- main-frde 5678b330 merged into matching-s7 at de83844a. Set: 50 FR + 50 DE rows (docs/census/fr_owners.tsv,
  de_owners.tsv, owner s7): 021_frame 8, 101_Scene00 1, 050_memcard 15, 072_mainknj 4, 071_gagedisp 4, 034_horse 3,
  029_effect 6, 008_mdlview 1, 058_mobcon 5, 022_object 1, 007_gmain 1, 010_motion 1; plus EU set_motion_effect.
- Guards: `#if DW2_REGION == DW2_REGION_FR / #elif == DW2_REGION_DE / #elif >= DW2_REGION_EU ...` (or `>= DW2_REGION_FR`
  for a change both made); a bindings_eu override needs bindings_fr / bindings_de. rtry checks all 5 regions; gate after
  eu6 or with --region-base 5678b330.
- Start: one helper per TU group in worktrees/s7a/b/c (re-create the helper worktrees from matching-s7; their guest dirs
  were pruned 11-27 04:30Z for inodes), brief tu_helper_brief.md + eu_addendum_s7.md plus the FR/DE section above.
  Biggest first: 050_memcard (15, language text likely), 021_frame (8), 029_effect (6), 058_mobcon (5).
