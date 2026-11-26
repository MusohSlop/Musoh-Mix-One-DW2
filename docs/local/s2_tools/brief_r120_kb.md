# Helper kb: KMakeSp (s2 r120)

HARD STOP: stop and report after 25 tool calls. Count them. Batch many trials into one guest command (a grid with
`python3 /home/dw2/dw2-cache/s2/vr.py VARFILE`, a dict of whole-source or string-replacement variants, parallel).

Read first: `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\brief_1125.md` (guest access, put.py, t.py, report
format). Worktree `F:\Claude Decomps\DW2\worktrees\s2` is READ-ONLY for you: no edits, commits, sidecar or claim changes,
no installs. Guest scratch only `/home/dw2/dw2-cache/s2/kb/`. Unit `src/game_c/044_kanji/KMakeSp` (t.py run from
`/home/dw2/wt/s2`). Profile comes from the sidecar; keep it. Sidecar keys s2_r118_j*, s2_r119_j* s2_r120_jz and s2_r120_ka (the
.unit.json) list what is ruled out; do not repeat those.

Rules (decision 10, Daniel 11-26): devices are fine for a whole MATCH with a `FAKEMATCH:` comment; no byte emission, no new
-fno flags. Zero-byte inline asm IS allowed: `__asm__("" : ...)` with the empty template on the keyword's line, any
operands, FAKEMATCH-tagged. Dead `{ int dmy = 1 / (E); }` divisions are allowed (their trap prints no break).

## Where things stand

Plain C 304 (installed). Device line 221: guest `/home/dw2/dw2-cache/s2/jv/best_221.c` (traps P = ly*mh, w = moji_w,
`q = kc.moji_w / gResV_div;`, k = kc.x, plus a cy asm pin in top). Sched1 dump: `/home/dw2/dw2-cache/s2/L120/k/x.i.sched`;
printer `python3 /home/dw2/dw2-cache/s2/L120/so.py DUMP 5 FROM TO` (issue index, clock, uid, priority, dep count, unit,
rtl, then the ready list with priorities). Diff: `/home/dw2/dw2-cache/s2/L120/d221.txt`.

The r5900 model has ONE memory unit and two alu units: each clock the best ready load takes the memory unit and a ready
alu insn (often a li 42) fills. Load order = priority + readiness among loads.

Load order to reach after top's divu (original 0x194-0x1c8), one load per clock:
`divu; lx(0x2e20); R2(gResV_div); kx(0x2e2c); ky(0x2e30); cx(0x2dec); ox(0x2e04); oy(0x2e08); cy(0x2df0)` with the alu
ops `X+kx` after cx, `Y+ky` after ox, `ox-lx` after oy, `oy-ly` after cy. Registers of the original: lx t6, R2 a3,
kx v0, ky a1, cx a2, ox v0, oy v1, cy t7; mh/product/quotient t0.

## Your base: ka's 227 line (start from it, not from 221)

Guest `/home/dw2/dw2-cache/s2/ka/best_227.c` (dumps ka/k2/x.i.sched, x.i.sched2): jv's 221 with the k trap replaced by an
mw-fed asm filler trap `{ int t, dmy; __asm__("" : "=r"(t) : "r"(kc.moji_w)); dmy = 1 / t; }` and `left` split
(`left += kc.cursor_x;` on its own line). It gets lx, R2, kx loading in the original order after the divu (sched1:
mw t36, filler + P trap t37, udiv t38, lx t39, R2 t40, kx t41).

Left (0x1a0-0x1c4): ours after kx `addu X+kx; oy; ky; ox; subu; cx; cy`, original `ky; cx; addu; ox; addu; oy; subu; cy`.
Cause (ka): in sched1, q's R2 division trap (uid 393, prio 62, ready t42) issues in the same clock as ky and ahead of
it, then the filler trap 411 at t43; ky, oy, ox, cx, cy all come after these traps in sched1's output, so sched2 gates
all five behind the traps and orders them by priority (oy 106 first, then ky/ox/cx/cy 105).
Needed: ky and cx issued in sched1 BEFORE trap 393 (lx and R2 still first, kx still below lx), and in sched2 oy after ox.

Ideas (combine; grids of many variants per call):
1. A trap gates only memory refs AFTER it in RTL order: read kc.y and kc.cursor_x (and maybe kc.offset_x) into locals
   in source BEFORE the q statement and the filler block, use them later; also try one of them only.
2. Lower trap 393's priority: its priority comes from the loads/stores it gates; fewer gated refs after it lowers it.
   Try moving q's statement to just before bottom but keeping its trap's divisor load order (ka ruled out plain moves
   of q 335+, so pair a move with idea 1).
3. If ky/cx get out but oy still leads ox in sched2: an empty `__asm__("" : "+r"(ox))` style pin on ox (+1 prio) or
   on the ox-lx difference.
Ruled out by ka (sidecar s2_r120_ka): filler on W/q/after P, x=kc.x +r with mw, R2 pins, plain q moves, ky pin in top,
filler inputs lx/ky/cx.

Report in at most 25 lines: best score + guest and Windows path of the best source, plain or device, decisive change,
what is left (offset + cause), what you ruled out, one-line sidecar note starting with "s2 r120 (helper kb):".
Save the best source in the guest dir AND in
`C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\ccb32099-f729-43f1-ad81-8fe44b2f3280\scratchpad\kb\`.
STOP AT 25 TOOL CALLS.
