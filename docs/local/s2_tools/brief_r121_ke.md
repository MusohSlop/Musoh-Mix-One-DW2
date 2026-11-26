# Helper ke: KMakeSp (s2 r121), register map from 234

HARD STOP: stop and report after 25 tool calls. Count them. Batch trials in grids (guest kd's `python3
/home/dw2/dw2-cache/s2/kd/kg.py BASE VARS sort` prints score, size and the block-5 register map against the original; or
`/home/dw2/dw2-cache/s2/vr.py VARFILE`). Strip a UTF-8 BOM from uploaded files: `sed -i '1s/^\xEF\xBB\xBF//' F`.

Read first: `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\brief_1125.md` (guest access, put.py, t.py),
`docs/local/s2_tools/brief_r121_kd.md`, and the sidecar keys s2_r121_kc and s2_r121_kd in
`src/game_c/044_kanji/KMakeSp.unit.json` (what is ruled out). Worktree is READ-ONLY for you. Guest scratch only
`/home/dw2/dw2-cache/s2/ke/`. Keep the sidecar profile. Rules: devices fine for a whole MATCH with `FAKEMATCH:`;
zero-byte `__asm__("" : ...)` and dead `{ int dmy = 1 / (E); }` traps allowed.

## Base: kd's 234 line

Guest `/home/dw2/dw2-cache/s2/kd/best_234.c` (diff kd/d234.txt): `x0 = gScreenX + kc.x + kc.last_x * kc.moji_w;`, cx unpinned,
`{ int cx = kc.cursor_x; left = cx + x0; }` after `top += kc.cursor_y;`. 5 of 12 block-5 registers as in the original
(X a0, cx/left a2, lx t6, ox v0, oy v1); best_212 had 2.

Left (ours/original from 0x164): mh a1/t0, Y a3/t1, mw t0/t2, R2 t1/a3, kx t2/v0, ky a2/a1, cy t2/t7.
The original's map is plain local-alloc priority order: {gResV, kx, ox, oy} in v0/v1, then X a0, ky a1, cx a2, R2 a3,
mh t0, Y t1, mw t2, 0xffff t3, lx*mw t4, 42 t5, lx t6, cy t7. Ours allocates the mh/product/quotient chain (priority 4444,
raised by the 1/(ly*mh) trap's ref on the product), Y (2547) and mw (1944, refs from the mw traps) before X/ky/kx
(1428-1666). kx cannot share v0 because X+kx sits right before ox's load in sched1 (lifetime +-1 insn collides).

## Levers to try (combine 2-4 per variant)

1. Lower mh/mw priority: feed the traps from a COPY that is its own short pseudo (e.g. `{ int p = kc.last_y * kc.moji_h;
   ... }` vs a separate reload of the fields into the trap; the asm-copy filler `"=r"(t) : "r"(kc.moji_w)` reading a fresh
   load), so the product/mw allocnos lose the trap refs. Or raise X/ky/kx priority (more refs: variable reuse, as `left =
   cx + x0` did).
2. Make kx die 2+ insns before ox's load in sched1 (X+kx earlier: e.g. `x0 = gScreenX + kc.x;` first, then `+ prod`).
3. Same lever kd found for left (operand order ties a sum's result to a dying first operand) on top: Y chain in its own
   var, `top = cy + y0` or `top = y0 + cy` with cy's block placed late.

Report in at most 25 lines: best score + guest and Windows path, register count vs the original (n/12), decisive change,
what is left (offset + cause), ruled out, one-line sidecar note starting with "s2 r121 (helper ke):". Save the best source
in the guest dir AND in `C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\d392e5c5-fd68-4429-b699-e7675acf67cb\scratchpad\ke\`.
STOP AT 25 TOOL CALLS.
