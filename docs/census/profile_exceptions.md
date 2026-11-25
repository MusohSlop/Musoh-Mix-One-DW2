# Profile exceptions for the closing audit

Re-profiles in a TU that was already mixed, accepted case by case because they unlock a proven byte MATCH
(main's recommendation under decision 9: mixed-TU re-profiles only for a proven match). Audit these when the
TU profiles are consolidated.

| Date | TU | Function re-profiled | From | To | Unlocks |
| --- | --- | --- | --- | --- | --- |
| 11-19 17:35Z | 177_ModelObj | AddChunk__9CModelObj... (CBaseModelObj::AddChunk) | 990721 / 991111a | 991111 / 991111 (-fno-exceptions) | AddChunkShadowPacket__14CLightModelObj (828 B, s5) |
| 11-19 17:40Z | 012_moji | dprint (new match) | - | 990721-olddor | gate saw no exact sidecar sibling; the TU's exact legacy units (no sidecars) use 990721/991111: check at the audit |
| 11-19 21:55Z | 042_maindata | get_rand_army | 990721 / 991111a | 990721 / 991111-01-swap | get_can_use_demo (664 B, s3) |
| 11-20 03:44Z | 166_CoreShader | AddChunkFixObj | 990721 / ? | 990721-divnop | ScissorTriangle (1,236 B, at 2; re-profiled before its match: revert at the audit if it never matches) |
| 11-20 05:39Z | 005_texture | AddAlphaBlendingOff, AddTest, init_texture_buffer, LoadClut0, load_tim_clut_to_adr | 990721 / 991111a | 990721 / 991111-01-swap | LoadClut0ToAdr (868 B, s4); load_color, load_color_to_adr (991111-01) and four -fno-gcse units left as they were |
| 11-25 16:12Z | 060_briefing | all 27 exact sidecar units | 990721 / 991111a (one 001003-1, two 991111) | 990721-divnop-olddor / 991111-01-swap | Bri_* rows (s3); g_get_heiryoku keeps -fno-gcse |
| 11-25 21:57Z | all TUs on -olddor / -divnop-olddor | 422 exact sidecar units (plus 9 open rows; 098_feffect's 26 went first) | 990721-olddor or 990721-divnop-olddor, own assembler | 990721-divnop-1104, same assembler and flags | none: patch 15 is the historical fix that replaces patches 07 to 14 |

## Single-function TUs

Rule (Daniel's yes, 11-25 20:17Z; wording in docs/WORKFLOW_V2.md): a TU with one function may use any compiler/assembler pair that is uniform in
another TU with at least two exact functions, same flags, nothing extra. Only a byte MATCH counts. Audit these with the mixed TUs.

| Date | TU | Function | Pairs allowed so far | Anchor |
| --- | --- | --- | --- | --- |
| 11-25 | 064_faceanim | InitFaceAnim (368 B, matched 11-25 20:18Z on 990721-shortloop/991111-01-swap, FAKEMATCH, s2 6121c5f2; score 2 on 990721/991111a) | 990721-shortloop/991111-01-swap; 990721-shortloop/991111a; 990721-divnop-olddor/991111-01-swap | 056_eventini, 010_motion (shortloop/swap); 055_weapon (shortloop/991111a); 060_briefing and many others (divnop-olddor/swap) |
