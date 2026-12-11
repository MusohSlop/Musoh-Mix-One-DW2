# Wave 114 display follow-up

- CheckHitFallenObject now uses MainData.scenario. The original first load at 0x23edf8 reads maindata+0x3e91. The first rock loop uses the shared FragEntry and Gobj layouts from exact SetFragment, confirmed by the 64-byte stride, active byte at +6 and position and bounds loads at +0x20, +0x40 and +0x50.
- Both set_damage2 calls reload the display unit after the damage write and copy a0 into a1. The current source already produces that behavior. Binding the duplicate argument to a scoped local in one or both loops leaves the allocation residual unchanged.
- Six isolated probes and the final source rebuild all remain valid MISMATCH at 888/888 B and score 9. The final relocated instructions, 14 relocations and checker result are identical to the starting draft. No owned data is involved. The first fragment loop's register permutation remains.
