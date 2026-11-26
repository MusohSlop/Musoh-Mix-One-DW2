# Helper kf: KMakeSp (s2 r121), register map from 236 (6/12)

HARD STOP: stop and report after 25 tool calls. Count them. Batch trials in grids (guest `python3
/home/dw2/dw2-cache/s2/kd/kg.py BASE VARS sort` prints score, size and the block-5 register map against the original; or
`/home/dw2/dw2-cache/s2/vr.py VARFILE`). Strip a UTF-8 BOM from uploaded files: `sed -i '1s/^\xEF\xBB\xBF//' F`.

Read first: `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\brief_1125.md` (guest access, put.py, t.py),
`docs/local/s2_tools/brief_r121_ke.md`, and the sidecar keys s2_r121_kc, s2_r121_kd, s2_r121_ke in
`src/game_c/044_kanji/KMakeSp.unit.json` (what is ruled out). Worktree is READ-ONLY for you. Guest scratch only
`/home/dw2/dw2-cache/s2/kf/`. Keep the sidecar profile. Rules: devices fine for a whole MATCH with `FAKEMATCH:`;
zero-byte `__asm__("" : ...)` and dead `{ int dmy = 1 / (E); }` traps allowed.

## Base: ke's map line 236 (6/12)

Guest `/home/dw2/dw2-cache/s2/ke/best_236_m6.c`: kd's 234 line (`x0` chain, `{ int cx = kc.cursor_x; left = cx + x0; }` after
`top += kc.cursor_y;`) plus moji_w held in `w` assigned at its first read (`kc.last_x * (w = kc.moji_w)`), every mw use
reads w, and a late `{ int dmy = 1 / w; }` before `if (mode)`. Matching: X a0, lx t6, cx a2, ox v0, oy v1, mw t2.
(Score-only best 223, ke/best_223.c, is a byte coincidence with a worse map; do not build on it.)

Left (ours/original): mh a1/t0, Y a3/t1, R2 t0/a3, kx t1/v0, ky a2/a1, cy t1/t7. The original's order is plain local-alloc
priority: {gResV, kx, ox, oy} v0/v1, X a0, ky a1, cx a2, R2 a3, mh t0, Y t1, mw t2, 0xffff t3, lx*mw t4, 42 t5, lx t6, cy t7.
So the mh/product/quotient chain must rank BELOW ky and R2, and kx must share v0 (kx must die before ox is born, with
the +-1 insn margin, in sched1).

## Levers

1. ke's lever (a value held in a variable with a late extra use gets a longer life, so lower priority) on the mh chain
   without breaking the map: hold moji_h or last_y (not the product: product-as-variable with a late trap went too far,
   mh t6) or hold the quotient; try different late positions (before the z stores, after bottom, before if(mode)).
2. Raise ky and R2 priority instead: more refs in a short life (ky read into a local used twice; R2 = gResV_div held in a
   local used by q and its trap).
3. For kx v0: X+kx earlier in sched1 (x0 split into `x0 = gScreenX + kc.x; ... x0 += prod;`) combined with 1-2.
Combine 2-4 changes per variant; progress = more of the map at 840 B, then score.

Report in at most 25 lines: best score + map count + guest and Windows path, decisive change, what is left (offset +
cause), ruled out, one-line sidecar note starting with "s2 r121 (helper kf):". Save the best sources in the guest dir AND in
`C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\d392e5c5-fd68-4429-b699-e7675acf67cb\scratchpad\kf\`.
STOP AT 25 TOOL CALLS.
