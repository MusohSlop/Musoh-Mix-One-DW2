# Helper kg: KMakeSp (s2 r121), register map from 228 (8/12)

HARD STOP: stop and report after 25 tool calls. Count them. Batch trials in grids (guest `python3
/home/dw2/dw2-cache/s2/kd/kg.py BASE VARS sort` prints score, size and the block-5 register map against the original; kf
copied it with its output dir changed, do the same for kg/; or `/home/dw2/dw2-cache/s2/vr.py VARFILE`). Strip a UTF-8 BOM
from uploaded files: `sed -i '1s/^\xEF\xBB\xBF//' F`.

Read first: `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\brief_1125.md` (guest access, put.py, t.py),
`docs/local/s2_tools/brief_r121_kf.md`, and the sidecar keys s2_r121_kc..s2_r121_kf in
`src/game_c/044_kanji/KMakeSp.unit.json` (what is ruled out). Worktree is READ-ONLY for you. Guest scratch only
`/home/dw2/dw2-cache/s2/kg/`. Keep the sidecar profile. Rules: devices fine for a whole MATCH with `FAKEMATCH:`;
zero-byte `__asm__("" : ...)` and dead `{ int dmy = 1 / (E); }` traps allowed.

## Base: kf's 228 line (8/12)

Guest `/home/dw2/dw2-cache/s2/kf/best_228_m8.c`: ke's 236 line with `unsigned int w`, the top quotient held in p
(`top = gScreenY + kc.y + (p = kc.last_y * kc.moji_h / gResV_div);`) and a late `__asm__("" : : "r"(p), "r"(p), "r"(p));`
after the late 1/w trap. Right: mh t0, X a0, mw t2, lx t6, ky a1, cx a2, ox v0, oy v1.
Also kf/best_240_m8.c (R2 a3 right, mh and Y wrong).

Left (ours/original): Y a3/t1, R2 t1/a3, kx a2/v0, cy t4/t7.
- R2 (q's second gResV_div load at 0x19c) ranks below mh and Y. Pins on R2 or between the product and its divu drop the
  size to 824. Untried: hold R2 through a variable used ONLY by q and a late zero-byte asm use (kf's p lever), or q itself
  held and used late; lower Y instead (Y = gScreenY held, so its life lengthens).
- kx: still overlaps ox in sched1 (kx must die before ox is born, +-1 insn). 
- cy: lx*mw product ranks below cy (ours mult t7, original t4): raise the lx*mw product's priority (refs) or lower cy's
  (cy held with a late use did nothing on 8/12; try combined with the R2/Y fixes).
kf's lessons: statement position of non-volatile code changes nothing; volatile asm is only safe after the late trap;
unsigned w is required.

Report in at most 25 lines: best score + map count + guest and Windows path, decisive change, what is left (offset +
cause), ruled out, one-line sidecar note starting with "s2 r121 (helper kg):". Save the best sources in the guest dir AND in
`C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\d392e5c5-fd68-4429-b699-e7675acf67cb\scratchpad\kg\`.
STOP AT 25 TOOL CALLS.
