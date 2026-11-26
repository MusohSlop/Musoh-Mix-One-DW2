# Tool-lane attempt 11-25 (s2): sched2 ranking rules, result so far: no rule found

Rows: draw_event_flag (2), msSePointEnv (4), g_EventSetCinemaScope (2), g_SetEventNameDynamic (4). Trial switches `DW2_SV`
in `bld/o11/src/gcc/haifa-sched.c` (patchers: `docs/local/s2_tools/sv.py`, `sv2.py`, `sv3.py`, apply in that order; driver
`svt.sh`; unset = the same scores as the pinned cc1 on the four rows). Scores 2/4/2/4 at baseline (same order).

| Rule changed (sched2 only) | Scores |
| --- | --- |
| no dependents-count tie-break (1) | 28 32 14 10 |
| dependents count ascending (4) | 50 26 10 8 |
| reverse LUID tie (32) | 126 217 22 39 |
| no last-scheduled class (2), class vs the cycle's first insn (64), both (66) | 2 4 2 4 |
| cost-1 hazards queued (8), true-dep successors wait (16), stop at a hazard > 1 (4096) | 2 4 2 4 |
| stop the cycle at any hazard (2048) | 14 6 20 8 |
| USE/CLOBBER take no issue slot (256) | 2 4 2 16 |
| anti/output dep cost 0 (8192) | 6 6 8 4 |
| no free cost for USE consumers (16384) | 2 6 2 15 |
| leaf priority 1 (65536) | 2 4 2 4 |

The same switches in sched1 too (+1024) move nothing that helps. Three rules change the rows' score and none improves any of the
four, so no 1,414-unit sweep was run. The four original orders share no common insn class (move zero, sll of a
just-loaded value, reg move after addiu, trap/addu), so a single rule is unlikely; three of the four still read as a
zero-byte insn in the source. Not tried: function-unit latencies in the r5900 description (would change many exact units),
and plain-C CLOBBER/USE sources (small struct initialisers in registers; `g_SetEventNameDynamic` has a natural USE/CLOBBER
in its block: switch 256 moves it 4 -> 16).
