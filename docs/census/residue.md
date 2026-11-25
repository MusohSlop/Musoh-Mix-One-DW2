# Documented residue (11-20)

Rows that every lane and the tool lane have worked to a proven dead end with today's toolchain. Do not spend lane
time on them without new evidence; record any new evidence in the row's sidecar first. Exception 11-25 18:47Z (Daniel's yes):
s2 owns the three rows below and the other parked rows and may retry each once with a fresh helper.

| Function | Bytes | Score | Why it is stuck | Evidence |
| --- | ---: | ---: | --- | --- |
| init_event_motion | 188 | 14 | Short-loop pad pass counts 6 where the original pads as 4; init_motion_data2 has RTL-identical loops at the pad pass and stays unpadded, so no pad rule separates them; source devices only add counted insns | sidecars s2_r56/r57, s5_r19; guest ~/dw2-cache/s2/sl |
| InitSelectCharaModels | 532 | 14 | Same as init_event_motion | same |
| InitFaceAnim | 368 | 2 | Needs one NOP at LOOP_CONT under plain 990721, which has no pad pass; not assembler padding (11-word loop) | sidecars s2, s5 |

## Tool-lane attempt 11-25 (s2): sched2 ranking rules, no rule found

Four parked rows need a different sched2 issue order: draw_event_flag (2), msSePointEnv (4), g_EventSetCinemaScope (2) and
g_SetEventNameDynamic (4). s2 tried 17 variants of the haifa ready-list ranking (tie-breaks, hazard handling, USE/CLOBBER slots,
anti/output costs, leaf priority) on `DW2_SV` switches, in sched2 and also sched1: none improves any of the four, and the
variants that move a score make it worse (baseline 2/4/2/4). The original orders share no insn class (move zero, sll of a
just-loaded value, reg move after addiu, trap/addu), so one rule is unlikely. Full table: `notes_s2_sched2_rules.md`. The
second half, zero-byte-insn sources (struct initialisers in registers, function-value CLOBBER), is still open.
