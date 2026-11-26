# Helper kn (s2 r127): KMakeSp, register-map pin rewrite

You are helper **kn** for lane s2. One row: `KMakeSp` (src/game_c/044_kanji/KMakeSp.c), the last unmatched function of JP DW2.
Common rules: read `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\common_r119.md` (and the brief_1125.md it names) and obey
them, with these changes: your guest dir is `/home/dw2/dw2-cache/s2/kn/`; save the best source also in
`C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\b8856e79-e196-4b39-abd2-f028cca24c12\scratchpad\kn\`; sidecar note
prefix "s2 r127 (helper kn):". HARD STOP after 25 tool calls. Batch trials in one guest command (write a grid script).

Profile for every trial: `--cv 2.9-ee-990721-divnop-1104-edetach` (patch 17c, counts as the TU profile). Score a file with
`cd /home/dw2/wt/s2; python3 /home/dw2/dw2-cache/s2/t.py src/game_c/044_kanji/KMakeSp --src FILE --cv 2.9-ee-990721-divnop-1104-edetach`
(`score N`, `compiled size` must be 840). Compact diff of 0x15c-0x2d0: `python3 /home/dw2/dw2-cache/s2/r127/one.py ABSFILE`.
Every candidate must pass the semantic checker:
`python3 /home/dw2/dw2-cache/s2/kl/sem.py /home/dw2/wt/s2/src/game_c/044_kanji/KMakeSp.c CAND.c` (prints OK/BAD; strips the devices and
`register`/asm("$N")). If you pin a function-scope local (top declarations), sem.py's decls() part is NOT stripped: keep pins inside the
region (between the KPutsSetRGBAll line and `if (mode)`), or call sem.check(ref_region, cand_region, dref, sem.strip(decls)) as
guest `/home/dw2/dw2-cache/s2/r127/gp.py` does.

Best so far: 101 at 840 B (guest `/home/dw2/dw2-cache/s2/r127/b101.c`, s3's; FAKEMATCH devices). s3 is randomly annealing that draft
with short pins (`register unsigned short h_ asm("$17") = u0 << 4;`). Do NOT run random annealers; your angle is deterministic.

## New fact (lead, r127)
An INT hard-register local takes when the variable also has a zero-byte use `__asm__("" : "+r"(v)); /* FAKEMATCH */` later:
in b101.c, `{ int w, q; register int ly asm("$17");` makes `lw s1,11812(s5)` and `subu v1,v1,s1` exactly like the original (score 136
alone: the rest shifts; guest r127/ly17.c). Without an asm use, cse swaps in a pseudo (s3). Greedy single pins on b101's named locals
(r127/gp.py, every var x $2-$25): no single pin beats 101. A full pin draft of the main block (r127/fp1.c, fp2.c from r127/fp.py)
scores 439/453 and grows the frame to 176 (s8 saved; the kc base moves s5 -> s6, the 42 constants s4,s2,s3 -> s5,s3,s4): pinned hard
regs change global-alloc's choices. Find which pin causes that first.

## Original main block (0x15c-0x248), registers to reproduce
ly s1; 0xffff t3 (then id = kc.sp_enabled reuses t3 at 0x1dc); mh t0; X=gScreenX a0; ly*mh -> t0; Y=gScreenY t1; R=gResV_div v0;
mw t2; divu t0/v0; lx t6; R2 a3; kx v0; ky a1; cx a2; X+kx -> a0; ox v0; Y+ky -> t1; oy v1; ox-lx -> v0; cy t7; z store 108;
oy-ly -> v1; z 36; +1 -> v1; z 60, 84; id t3; mflo t0; lx*mw -> t4; t1+=t0; t1+=t7 (top); divu t2/a3; a0+=t4; left: a2 = a0 + a2;
left<<4 a0 (sh 80, 32); mflo a3 (q); (ox-lx)*mw -> a0; id*s6 -> a1; right v0 = a0 + a2; (oy-ly+1)*q -> a2; top<<4 a0; right<<4 v0;
sh 58, 34, 104; bottom v1 = a2 + t1; sh 56; bottom<<4 v1; a2 = s5 + a1; sh 106; a1 = a2 copy; sh 82; first lw a0, last lw v0.
uv block (0x24c-0x2d0) in b101 differs only in registers: orig fr*24 t1, fc*24 a2, u0<<4 a1 (b101 has the $17 pin), v1 = t1 + v0.

## Task
Reach a lower score than 101 (ideally 0) by pinning values to the original registers with int register locals plus zero-byte "+r"
uses, starting from b101.c (keep its ordering devices) and adding pins in groups (e.g. the X chain a0, Y/top t1, mh/product t0,
lx t6, cy t7, uv regs), splitting expressions into `x = a; x += b;` statements only where a pinned temp needs it. Check the frame
(160, s0-s7) and that s5/s6/s7 stay put after each group. Report what each group did to the score.
