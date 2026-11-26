# Helper kh: KMakeSp (s2 r121), last two registers from 227 (10/12)

HARD STOP: stop and report after 25 tool calls. Count them. Batch trials in grids (guest kd/kg.py-style grid that prints
score, size and the block-5 register map against the original: copy `/home/dw2/dw2-cache/s2/kg/`'s copy with the output dir
changed to kh/; or `/home/dw2/dw2-cache/s2/vr.py VARFILE`). Strip a UTF-8 BOM from uploaded files: `sed -i '1s/^\xEF\xBB\xBF//' F`.

Read first: `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\brief_1125.md` (guest access, put.py, t.py),
`docs/local/s2_tools/brief_r121_kg.md`, and the sidecar keys s2_r121_kc..s2_r121_kg in
`src/game_c/044_kanji/KMakeSp.unit.json` (what is ruled out). Worktree is READ-ONLY for you. Guest scratch only
`/home/dw2/dw2-cache/s2/kh/`. Keep the sidecar profile. Rules: devices fine for a whole MATCH with `FAKEMATCH:`;
zero-byte `__asm__("" : ...)` and dead `{ int dmy = 1 / (E); }` traps allowed.

## Base: kg's 227 line (10/12)

Guest `/home/dw2/dw2-cache/s2/kg/best_227_m10.c` (twin `_c04.c`; also `best_252_m10_o2.c` = no ox pin, cy t7 but lx t4).
Right: mh t0, X a0, Y t1, mw t2, lx t6, R2 a3, ky a1, cx a2, ox v0, oy v1.

Left:
1. kx at 0x1a0 is a2, original v0. In sched1 kx (pos 20-27) does not overlap ox (born 28), yet v0 is taken in that window.
   First find the holder: dump `--flag=-dl` (.lreg) and print block-5 qtys with reg, birth, death (kg used `kd/ord.py` on
   .lreg). Zero-byte trap_ifs and asm output pseudos are real local-alloc qtys (phantoms): the w trap, q's udiv/umod, the
   ox `"+r"` pin, the filler `"=r"(t)`. Then change that phantom's life (move its trap/asm, feed it differently) so v0 is free.
2. cy at 0x1b4 is t4 (original t7) because cy outranks the lx*mw product (ours t7, original t4). Dropping the ox pin fixes
   cy but moves lx to t4 (252). Lower cy's priority or raise the product's without touching lx (e.g. the product held in a
   variable used late, the kg filler trick that stretches one life: empty `__asm__("")` fillers before a late use).
Then the remaining scheduling differences at 0x1a0-0x1d4 and 0x208-0x23c should be checked against the original: with the
full map right, sched2 anti-dependences may fix them.

Report in at most 25 lines: best score + map count + guest and Windows path, decisive change, what is left (offset +
cause), ruled out, one-line sidecar note starting with "s2 r121 (helper kh):". Save the best sources in the guest dir AND in
`C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\d392e5c5-fd68-4429-b699-e7675acf67cb\scratchpad\kh\`.
STOP AT 25 TOOL CALLS.
