# Battle models: the data the vector unit drew from

Native plan, Step 1 (docs/pc_port/NATIVE_PLAN.md). Read off real models with `DW2_MODELDUMP=1` (port/src/native_dev.c, a
development tool deleted by lane native-byname once the loader was done) and from MPG_Start's microcode (the listing of
`tools/pc_port/vu1_programs.py`).
Drawn natively by port/src/native_model.c (always: the `native=` switch went with lane native-byname).

## The frame

`disp_unit` (008_mdlview) runs `InitDrawVU1` once, then for each active display slot
`draw_model_vu1` (units 0-27 and horses 28-55) and, for units, `draw_weapon`.

`InitDrawVU1` puts into the stream: the 4-quadword `gInitVU1Packet`, an UNPACK V4-32 of 12
quadwords to VU address 0 (`GsWSMATRIX`, `NLMATRIX`, `NCMATRIX`), MSCALF of `INITIALIZE_EVENT`
(0x0c), `_NEAR` (0x0e) or `_NORMAL` (0x10), and BASE 0x180 / OFFSET 0xc7. `INITIALIZE` loads the
camera (`GsWSMATRIX`) into vf04-07 and the depth range I (4185600, 4192000 or 4166400) into vf01.w
and qw383.w; vf29 = 255.

## A unit (`draw_model_vu1`)

The unit's own packet, double-buffered by the frame's parity (`MdlUnitPk.packet[parity]`):

| qw | Content |
|---|---|
| 0 | FLUSH; DIRECT 3 |
| 1-3 | GIF tag (NLOOP 2, A+D) and the A+D writes of TEX0 (the model's header tag) and ALPHA (0x88, or 0x44 while it fades in) |
| 4 | UNPACK V4-32, (bones * 4 + 9) quadwords to VU address 4 |
| 5-8 | the light-direction matrix (SetLightWithLocal), loaded by INIT_POLY into vf08-11 |
| 9-12 | the light-colour matrix: three light colours and the ambient (with the item glow's arithmetic), vf12-15 |
| 13 | .y the palette offset added to every batch's TEX0 .y; .z the bone count; .w the alpha (0x80, or the fade) |
| 14 .. | four rows per bone: the bone's matrix, local to world |

The model's blocks (`header->references`, from the model file): batches of

    UNPACK V4-32 n quadwords to 0 with TOPS
    n quadwords
    MSCAL 0x00 (INIT_POLY, the first batch: it falls through into DRAW_POLY) or MSCAL 0x10 (DRAW_POLY)

with NOPs between blocks. A batch:

| qw | Content |
|---|---|
| 0-2 | a GIF tag and two A+D writes; qw 2 is TEX0, its .y moved by the unit's qw 13 .y |
| 3 | the vertices' GIF tag (STQ, RGBA, XYZF2 packed); .x & 0x7fff the vertex count |
| 4 .. 4+count-1 | per vertex: S, T (floats) and the quadword offsets of its two bones' rows (in .z, .w) |
| then, 4 per vertex | n0, n1 (the normal, already split and weighted for the two bones; n0.w the vertex's fog offset), p0, p1 (the position, likewise) |

`INIT_POLY`: for every bone k and row r, the light row `NL x B[k][r]` (stored over the bone at VU
qw 13 + 4k + r) and the screen row `WS x B[k][r]` (VU qw 200 + 4k + r), each as MULA x, MADDA y,
MADDA z, MADD w. The model's fog: `clamp(vf30.w / max(screen row 3 of bone 0 .w, 1) + vf30.z, 0,
255)`, where vf30 .z .w are the stage's fog base and scale (`Fog_inf[4]`, `[5]`) loaded by
`Stage_initialize_code` from the quadword `set_stage_draw_env` puts in the stream.

`DRAW_POLY`, per vertex: normal = rows 0-2 of bone a times n0.xyz plus rows 0-2 of bone b times
n1.xyz, then max 0; colour = c12 n.x + c13 n.y + c14 n.z + c15, min 255; position = rows 0-3 of
bone a times p0 plus rows 0-3 of bone b times p1; Q = 1 / position.w; the clip flags of the
position against |I|; XYZF2 = (position x, y, z times Q, times 16) and (fog + n0.w) times 16, plus
2048 (the ADC bit) when this vertex and the two before it are all beyond +z. The kicked packet is
qw 0-3 of the batch (qw 2 moved) and per vertex STQ (S, T, 1), RGBA (the colour, the unit's alpha),
XYZF2.

## A weapon (`draw_weapon`)

A DIRECT write of the weapon's TEX0, then an UNPACK of VU quadword 12: (0, the palette offset, the
bone's quadword offset: 128 for the first weapon, 132 for the second, 0), then the weapon's blocks:
batches as above but with MSCAL 0x50 (`DRAW_POLY_NW`) and two quadwords per vertex (the normal with
the fog offset in .w, the position). `DRAW_POLY_NW` has no set-up of its own here: it uses what the
unit's `INIT_POLY` left (the bone's rows, the light colours, the fog, the alpha in vf19.w, the guard
window vf27.w 1708 / vf25.w 2388, vf27.x 2048). Its vertex is beyond the far plane when
`z - I` is not negative, with I 4192000 for a batch's first vertex and 4185600 for the rest; the ADC
bit is set then, or when the screen x or y is over 2388 or under -1708 (two CLIPW).

## Drawn natively

The game's packet gets a VIF MARK naming the model (and one per weapon) in place of the uploads and
blocks; when the DMA thread's VIF reaches the MARK, the model is computed from the stream's own memory
at that moment (exactly what the vector unit would read) and its GS packets go to the GS where the
kicks would have. `DW2_NATIVECHECK=1` computes each model at its MARK and lets the vector unit draw it
too, comparing every kick word for word: 600,000 batches with no difference (2026-11-30, US, a Free
Mode battle). Pictures with `DW2_NATIVE=models` against the packet path: identical (19 battle frames,
DW2_LOCKSTEP, tools/pc_port/shot_compare.py).

Since Step 6 (lane native-stage): `InitDrawVU1` hands its camera and entry over as a job (`dw2_native_initdraw`,
a copy of the 12 quadwords); its INITIALIZE fills the named state of port/src/native_stage.c (the depth range
into vf01.w, vf29 255, qw 0-11 into vf04-15, I 255), and the frame's models take the camera from the copy. A
model's fog constants are vf30 .z .w as the named state holds them at its MARK (`dw2_native_fog`): the stage's
Stage_initialize in a battle, whatever program loaded vf30 last elsewhere. A model whose blocks are another shape,
or drawn before its frame's camera, is still left to the vector unit (logged, none seen); one whose arithmetic
leaves the finite range at its MARK is not drawn (logged as `NOT DRAWN`). `DW2_NATIVECHECK` is gone: the vector
unit no longer gets a model's camera to draw it with. MPG_Start's DRAW_ARROW (the arrows) is in the same file.
