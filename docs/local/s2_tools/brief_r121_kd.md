# Helper kd: KMakeSp (s2 r121), register map first

HARD STOP: stop and report after 25 tool calls. Count them. Batch trials (guest `python3 /home/dw2/dw2-cache/s2/vr.py VARFILE`,
string-replacement variants scored in parallel; strip a UTF-8 BOM from uploaded files: `sed -i '1s/^\xEF\xBB\xBF//' F`).

Read first: `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\brief_1125.md` (guest access, put.py, t.py) and
`docs/local/s2_tools/brief_r121_kc.md` (state of the 212 line, sched1/sched2 findings). Worktree is READ-ONLY for you.
Guest scratch only `/home/dw2/dw2-cache/s2/kd/`. Unit `src/game_c/044_kanji/KMakeSp`; keep the sidecar profile (patch 16
profiles were tried and do not help this line). Sidecar keys s2_r118_* to s2_r121_* list what is ruled out.
Rules: devices fine for a whole MATCH with `FAKEMATCH:`; zero-byte `__asm__("" : ...)` and dead `{ int dmy = 1 / (E); }` traps allowed.

## New angle: local-alloc, not load order

Every helper so far chased the load order after top's divu. kc found that a line which gives kx v0 and cy t7 (the original's
registers) scores 299 (guest `/home/dw2/dw2-cache/s2/kc/fr299_kxv0_cyt7.c`), and that the whole block-5 register map is
shifted from 0x164 on, BEFORE the divu: original mh/product/quotient t0 (ours a3), X a0 (a2), Y t1 (t0), mw t2 (t1),
lx t6 (t5), R2 a3 (t2), first 42 t5 (t6). These are local-alloc choices (block-local pseudos): a quantity takes the
lowest free reg in allocation order, quantities are handled in qty priority order, so a3-for-mh means v0-a2 are held by
higher-priority quantities over mh's life in ours (e.g. X, Y, gResV_div) but not in the original.

1. Dump `-dl` (`--flag=-dl`) for best_212 and fr299: list block-5 quantities with priority, birth/death, reg. Work out
   which quantity lifetimes/priorities give the original map (simulator `docs/local/s5_tools/ls2.py` may help).
2. Find C changes that produce those lifetimes (where X/Y/R are read, when mh's product dies, variable reuse merging two
   values into one allocno: the r118 lever that took _getRef0 237 -> 103), combining 2-4 changes per variant.
3. Score is secondary: progress = more of the original register map with the size at 840.

Report in at most 25 lines: best score + guest and Windows path, decisive change, what is left (offset + cause), what you
ruled out, one-line sidecar note starting with "s2 r121 (helper kd):". Save the best source in the guest dir AND in
`C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\d392e5c5-fd68-4429-b699-e7675acf67cb\scratchpad\kd\`.
STOP AT 25 TOOL CALLS.
