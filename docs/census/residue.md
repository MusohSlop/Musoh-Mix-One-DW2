# Documented residue (11-20)

Rows that every lane and the tool lane have worked to a proven dead end with today's toolchain. Do not spend lane
time on them without new evidence; record any new evidence in the row's sidecar first.

| Function | Bytes | Score | Why it is stuck | Evidence |
| --- | ---: | ---: | --- | --- |
| init_event_motion | 188 | 14 | Short-loop pad pass counts 6 where the original pads as 4; init_motion_data2 has RTL-identical loops at the pad pass and stays unpadded, so no pad rule separates them; source devices only add counted insns | sidecars s2_r56/r57, s5_r19; guest ~/dw2-cache/s2/sl |
| InitSelectCharaModels | 532 | 14 | Same as init_event_motion | same |
| InitFaceAnim | 368 | 2 | Needs one NOP at LOOP_CONT under plain 990721, which has no pad pass; not assembler padding (11-word loop) | sidecars s2, s5 |
