# Helper kc: KMakeSp (s2 r121)

HARD STOP: stop and report after 25 tool calls. Count them. Batch many trials into one guest command (a grid with
`python3 /home/dw2/dw2-cache/s2/vr.py VARFILE`, a dict of string-replacement variants scored in parallel; strip a UTF-8 BOM
from files you upload: `sed -i '1s/^\xEF\xBB\xBF//' F`).

Read first: `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\brief_1125.md` (guest access, put.py, t.py, report
format) and the r120/r119 entries of `docs/local/handoff_s2.md` ("Start here"). Worktree `F:\Claude Decomps\DW2\worktrees\s2`
is READ-ONLY for you: no edits, commits, sidecar or claim changes, no installs. Guest scratch only `/home/dw2/dw2-cache/s2/kc/`.
Unit `src/game_c/044_kanji/KMakeSp` (t.py run from `/home/dw2/wt/s2`). Keep the sidecar's profile. Sidecar keys s2_r118_j*,
s2_r119_j*, s2_r120_* in the .unit.json list what is ruled out; do not repeat those.

Rules (decision 10): devices are fine for a whole MATCH with a `FAKEMATCH:` comment; no byte emission, no new -fno flags.
Zero-byte `__asm__("" : ...)` (empty template on the keyword's line) and dead `{ int dmy = 1 / (E); }` traps are allowed.

## State

Plain C 304 (installed). Device line 212: guest `/home/dw2/dw2-cache/s2/kb/best_212.c`, diff `kb/d212.txt`.
Dumps of best_212 (made by the lead): `/home/dw2/dw2-cache/s2/L121/k/x.i.sched` and `x.i.sched2`; printer
`python3 /home/dw2/dw2-cache/s2/L121/so.py DUMP 5 FROM TO` (issue index, clock, uid, prio, deps, unit, rtl | ready list).

Original after top's divu (0x194-0x1c8): `divu; lx; R2; kx(v0); ky(a1); cx(a2); X+kx; ox(v0); Y+ky; oy(v1); ox-lx; cy(t7); oy-ly`.
Ours: `divu; lx; R2; kx(a1); X+kx; oy(v1); ky(a0); ox(v0); cx(a1); ... cy(t4)`.

## What the lead found (r121)

sched1 (block 5): t41 kx 250 p58, t42 ky 280 p58 (+ trap 393 p62), t43 udiv 390 + filler trap 411 p61 (cx 315 p58 ready
since t38 but loses the slot), t44 oy 459 p60 + X+kx, t45 ox 423 p59, t46 trap 486 (the 1/offset_y trap) + oy-ly, t47 cx,
t48 cy. So sched1 already has kx, ky first; cx loses to traps 411 at t43 and to oy (p60) and ox (p59) after.

sched2: t41 kx, t42 trap 393, t43 trap 411 (+ X+kx), t44 ready {oy 108, ky 105, ox 105}: oy wins on priority; t45 ky;
t46 ox + trap 486; t47 cx (cx is in kx's register a1, so it also waits for X+kx), t48 cy. sched2 keeps the traps and
asm pins as issue-slot insns (main is building patch 16 so an empty asm takes no sched2 slot; not ready yet).

Register view (new angle): in the original ox REUSES kx's v0, so ox's load is anti-dependent on X+kx in sched2, and kx dies
before ox is born in sched1. cx is a2, ky a1, X a0, Y t1, mh/product/quotient t0 (ours a3), mw t2 (ours t1), lx t6 (ours
t5), R2 a3 (ours t2). Our whole block 5 allocation is shifted from 0x164 on. Target: a sched1 order of
kx, ky, cx, X+kx, ox, Y+ky, oy, ... so local-alloc gives the original's registers, and sched2 then follows from anti-deps.

Ruled out by the lead: chains of 0-5 `+r` pins on cx and 0-4 on ox (grid L121/g1.py): chaotic, 212 only at 1/1, others
237-609 (size changes; one s-reg more or fewer).

## Ideas

1. Make cx win in sched1 without extra pins: move the cx asm pin to `left` after the add, or read kc.cursor_x into a local
   before q / the filler block (a trap gates only memory refs after it in RTL order) so cx is ready and issued at t39-t43.
2. Delay oy: oy is ready at t44 because the 1/offset_y trap 486 and the bottom statement come late; try making oy
   depend on ox (e.g. offset_y read after right's statement, or a pin taking both).
3. Check each candidate's sched1 order and register map (not just the score): progress = original registers for kx/ky/cx/ox.

Report in at most 25 lines: best score + guest and Windows path of the best source, plain or device, decisive change,
what is left (offset + cause), what you ruled out, one-line sidecar note starting with "s2 r121 (helper kc):".
Save the best source in the guest dir AND in
`C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\d392e5c5-fd68-4429-b699-e7675acf67cb\scratchpad\kc\`.
STOP AT 25 TOOL CALLS.
