# The stage: the data the vector unit drew from

Native plan, Step 2 (docs/pc_port/NATIVE_PLAN.md). Read off the stage programs' microcode (the listing of
`tools/pc_port/vu1_programs.py`) and the game code that feeds them. Drawn natively by port/src/native_stage.c
(`DW2_NATIVE=stage,clipped`).

## The set-up

`set_stage_draw_env` puts into VU memory qw 98-107: the fog base and scale (`Fog_inf[4]`, `[5]`) in qw 98 .z .w,
the vertex GIF tag template in qw 99, the world-to-screen matrix in 100-103 and the clip-to-screen matrix
(SCRNCLIP2, used by the clipper) in 104-107, then MSCAL 0x400 (`Stage_initialize_code`: vf30 = qw 98, vf31 = qw 99,
I = 255, qw 67 = qw 99) and BASE 0x6c / OFFSET 0x1ca.

`init_env_packet` sends 16 quadwords to VU address 0 (no TOPS): the world matrix (0-3), the light-direction matrix
(4-7, row 3 .x the alpha or light value), the clip matrix (8-11) and the light-colour matrix (12-15), then an MSCAL
that picks the program: 0x700 THIRD (mode 0), 0x500 SECOND (1), 0x770 FOURTH (2), 0x448 FIRST (3), 0x380 the
briefing map's Stage_base_code (callers write it over the tail), and an MSCNT. Each program's first instruction
calls `MulMatrix`: vf01-04 = world-to-screen x world, vf13-16 = clip x world, vf05-08 the light rows, vf09-12 the
light colours, vf30.x = qw 7 .x; the program stops just before its START, and the MSCNT takes it to START.

## A batch

What one MSCNT draws, at TOP (the VIF's double buffer):

| qw | Content |
|---|---|
| 0 | .x the group count |
| per group: 0 | .x the set count; .y (Stage_base_code only) whether three header quadwords follow |
| 1-3 | a GIF tag and two A+D writes (TEX0 and the texture's own), copied to the output |
| per set: 0 | the set's GIF tag (STQ, RGBA, XYZF2 or RGBA, XYZF2); .x & 0x7fff the vertex count; .w bit 1 a triangle list (else a strip) |
| then | the positions (V3), the normals (V3), the colours (V3, floats 0-255) and, but for Stage_base_code, the texture coordinates (V2): one array of the vertex count each |

The output starts at TOP + 0x106: each group's three header quadwords, each set's GIF tag, per vertex STQ (texture
coordinates times Q, Q itself 1/w), RGBA, XYZF2 (screen x, y, z times 16, the fog times 16 in .w, plus 0x8000, the
ADC bit, when the vertex must not close a triangle).

## The programs

| Program | Start | Lighting | Clipping |
|---|---|---|---|
| Stage_base_code (0x1c00) | MSCAL 0x380 | lit (vf05-07 . normal, at least 0; vf09-12 x light, times the vertex colour, at most I) | ADC when any of the last three vertices is outside the clip volume (flags carried on from the batch before) |
| Stage_base_code1, FIRST (0x2240) | 0x448 | pre-lit: the vertex colour, the alpha vf30.x | the clipper |
| Stage_base_code2, SECOND (0x2800) | 0x500 | lit, as Stage_base_code | the clipper |
| Stage_base_code3, THIRD (0x3800) | 0x700 | lit | ADC when any of the last three vertices is outside |
| Stage_base_code4, FOURTH (0x3b80) | 0x770 | pre-lit | ADC as THIRD |

The fog is the base plus the scale times Q, clamped to 0..I. The clipper (SECOND's SCISSOR, which FIRST calls
too) takes a triangle with a vertex outside: rejected (the ADC bit only) when a vertex is beyond the far plane or
all three lie outside one plane; otherwise the triangle is grown by 1% about its centre and clipped by
Sutherland-Hodgman against z-, x-, x+, y-, y+ in VU memory (polygons at 0x10 and 0x28, three quadwords a vertex:
clip-space position, colour, texture coordinate, interpolated by the distance to the plane), projected with qw
104-107 and kicked from qw 64 (one tag-only kick, then the polygon), with the registers it uses saved on a stack at
0x5c-0x63. The triangle in the main list gets the ADC bit.

## Who sends batches

* the cells: `draw_one_cell` writes them into the packet; `FlushCells`, `close_stage_base_data` and the link
  renderer's `flush_blocks` close a batch with its count and MSCNT;
* the stage file's blocks, referenced as they are: `draw_general_object_one`, `draw_event_flag`, `draw_model2`,
  `draw_object_packet_VU1`, `draw_vertex_anim_object_one`, the water (`draw_water_object_one`), the precomputed
  cell packets of `draw_stage_by_link_base_main`, and the map of the briefing and stage-clear screens
  (`draw_briefing_stage`, `draw_briefing_object`).

## Drawn natively

The batch's data tag (cells) or the reference (blocks) becomes a VIF MARK; the block is copied when queued (water
and vertex-animated objects are rewritten by the game while the DMA thread is still behind). At the MARK the batch is
laid out as the program would see it at TOP (from zero: no lane the UNPACKs leave alone reaches the output), the
program runs in C and its kicks go to the GS in order (the clipper's before the main list).

Since Step 6 (lane native-stage) the set-ups come the same way, as jobs the builders hand over under the PC guard
(`port/src/native_stage.c`): `set_stage_draw_env`, `set_world_env` and `draw_stage_transparent` hand over the ten
quadwords of qw 98-107 (`dw2_native_drawenv`) and, for the first, the DIRECT block of drawing state
(`dw2_native_direct`); `init_env_packet` its matrices and program (`dw2_native_env`); the `Stage_Giftag_trans`
builders their GIF tag and A+D writes (`dw2_native_gs`); `InitDrawVU1` its camera (`dw2_native_initdraw`). At the
MARK each fills named state: `denv` (the fog constants, the GIF tag template, world-to-screen, SCRNCLIP2) and `st`
(what Stage_initialize, MulMatrix and INITIALIZE leave in vf01-31, I, the clip flags, and the stage program waiting
at its START), which the drawing programs read. The clipper's memory is its own (SCRNCLIP2 at qw 104-107; all
else it reads it has written in the same triangle). The VIF sees none of it but the MARK (and BASE/OFFSET for the
families still on the VIF). Where another program (arrows, particles, the C++ scenes' engines, anything on the
vector unit) starts, the named registers go to vu.c first; a drawing program here that finds a register no set-up
here has set since takes it from vu.c and counts it (`registers from other programs` in the log). There is no
fallback to the vector unit: what cannot be drawn here is logged as `NOT DRAWN`.
