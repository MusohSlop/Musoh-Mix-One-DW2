# Billboard effects ("sheets"), the effect lists, the event effects and the shadows

Native plan Step 3 (effects) and Step 4 (their packets go through the 2D reader) and Step 6. Units `029_effect`
(`Sheet`, `draw_sheet`, `draw_sheet2D`, `draw_sheet_light`, `setup_set_REG`), `043_miyalist`
(`draw_List_control`), `061_eveffect` (`DrawEventFogOne`, `DrawFireRotateOne1/4`, `DrawFireTorch`,
`DrawFogSheet`), `039_shadow` (`DispShadow`, `DispShadow2`). Header `include/029_effect.h`, `include/061_eveffect.h`.

What the player sees: hit sparks' flashes, smoke, splashes, dizzy stars (`piyo`), the musou flash, fire on
torches and burning objects, mist and fog sheets in events, lens-flare hexagons, the round shadow under units:
every textured quad that is not a model, the stage or the HUD.

## `Sheet` (624 bytes, one per effect quad, from the effect lists)

| Offset | Field | Type | Meaning | Filled by | Read by |
| --- | --- | --- | --- | --- | --- |
| 0x000 | header | 16 bytes | the list links and flags (`getList`, `UnlinkList`) | effect lists | `draw_List_control` |
| 0x010 | `packet[2]` | `SheetPacket` (144 each) | per frame: VIF qw (DIRECT 8), GIF tag (`SHEET_TAG`: REGLIST, PRIM + TEX0 then 4 x ST, RGBAQ, XYZF2), `body` = PRIM, TEX0, 4 x (s, t, colour, q, x, y, z+fog) | `set_sheet_obj` (PRIM, TEX0, colours), each `draw` (positions, ST, alpha) | the frame |
| 0x130 | `clamp` | `SheetClamp` (48): VIF qw, GIF tag, CLAMP_2 data + address | the texture cell's clamp region | `set_sheet_obj` / `Setsheet_objST` | referenced as the 3rd packet: the event effects call it `SHEET_PACKET(sheet, 2)` (= `packet[2]`, which is the clamp) |
| 0x160 | `position` | float[4] | world position (or, for `draw_sheet2D`, screen position in 12.4) | the effect's `update` | `draw_*`, the z-sort |
| 0x170 | `corner[4][4]` | float | the quad's corners around `position`, before scale/rotation | `set_sheet_obj` (+-width/2, +-height/2) | `draw_*` |
| 0x1b0 | `rotation` | float[4] | x, y, z angles | `update` | `draw_sheet` |
| 0x1c0 | `uv[8]` (`st[4][2]`) | float | per corner texture coordinates 0..1 | `Setsheet_objST` | `draw_*` (`SheetInfo` view: `prefix[0x1c0]`, then `st`) |
| 0x1e0 | `scale[4]` | float | x, y, z scale | `update` | `draw_sheet` |
| 0x1f0 | `state[17]` | u16 | [0] blend: 0 opaque, 1 additive, 2 normal, 3 subtractive (`SheetAlpha*`); [1] dither: 0 `EffDimxReg`, 1 `EffDimxRegD`, 2 the frame's own (`RetDimxReg`); [2] facing: 0 face the camera's x angle with own y, 1 own x with the camera's y, 2/3 face the camera fully, 4 own angles; [3] alpha 0..255 (>= 256: leave the colours' alpha); [4] filtering: 0 bilinear (`Tex1RegOn`), 1 nearest; [7] (fog sheets) fade counter | `set_*` per effect | `draw_*` |
| 0x220 | `anchor`; 0x250 `phase`, `length`, `speed` | | effect-specific motion | `update` | |
| 0x260 | `update`, 0x264 `draw` | function pointers | | `set_*` | the lists |

## The packets, as drawing intent

`draw_sheet(sheet, frame)`: builds the world matrix (rotation z, then x/y per `state[2]`, translation, scale,
times `GsWSMATRIX`), rejects the quad when all corners and the centre are outside the screen box
(1728..2368 x `SHEET_CLIP_YMIN..MAX`, depth 64..12000), projects each corner (x, y, z/16, fog = `Fog_inf.a +
Fog_inf.b * q` clamped 0..255, /16 in the integer conversion), sets alpha = `state[3]` x fog / 255 when
`state[3]` < 256, ST = `st[i]` x q, Q = q; then references in order:

1. the blend packet (`SheetAlphaADD1` additive / `ADD2` normal / `SUB` subtractive / `Off` opaque: 6 qwords,
   `SetAlphaEnv`: ALPHA_2, PABE 0, TEXA (TA0 0x80, AEM 1, TA1 0x80), FBA_2 0),
2. `TestReg` (TEST_2 `0x51001`: alpha test NEVER with FB_ONLY = colour without depth write, depth GEQUAL) or, when
   opaque, `TestRegNoAlpha` (`0x5000d`: alpha GREATER 0, depth written),
3. the dither matrix (`EffDimxReg` DIMX `0x2121121221211212`, `EffDimxRegD` `0x1213030212130302`, or `RetDimxReg`
   = the frame's `gDither[frame]`),
4. `Tex1RegOn` (TEX1_2 0x61: bilinear) or `Tex1RegOff` (1: nearest),
5. the sheet's `clamp`,
6. the sheet's `packet[frame]` (9 qwords).

Intent: "a quad with corners (x_i, y_i, z_i) and fog f_i, texture `TEX0` at (s_i, t_i), colour c_i, blended
by mode m, depth-tested but not written (unless opaque), filtered or not, in the effect dither". `draw_sheet2D`:
the same with screen-space corners (rotation z only, y halved for the field, z fixed 0xff00ffff, Q 1); it passes
`0xffffff` as `opt1` of the clamp's reference (harmless on the PS2: a VIF NOP), which makes the port's 2D reader
leave that reference as a packet (`render_pk.c` takes only references without options). `draw_sheet_light`: the
lens-flare and light sheets: additive, `EffDimxRegD`, always bilinear.

`setup_set_REG` (once) fills every shared register packet: `GsRegSet` = VIF qw (NOP or FLUSH, DIRECT 2), GIF tag
(`REGSET_TAG` / `aREGSET_TAG` / `REGSET_TAG_EOP`), one A+D write; the blend packets are DIRECT 5 with four writes.
`WaitVU` = VIF FLUSH + DTHE 1; `DtheRegON` / `OFF` = DTHE 1 / 0; `EndOfPacket` = DIMX with an EOP tag.

## `draw_List_control(frame)`: the effect lists, in their order

1. `TopOfEvrobObj` (event objects) each `draw`;
2. `WaitVU`, `DtheRegOFF`, `EndOfPacket` (dither off, matrix back);
3. `TopOfVu1PartObj` (the VU1 particle objects: [particles], native since Step 3) each `draw(o, frame)`;
4. sets `ViewRotForEffect` (the camera's angles, which `draw_sheet`'s facing uses) and `ViewRotMatForEffLight`;
   `EndOfPacket`'s DIMX data = `gDither[frame]`; `WaitVU`;
5. `TopOfEffectObj`: each effect's position projected; those in front are **depth-sorted** (`Zsort`, far to near,
   by the projected z) and drawn in that order;
6. `TopOfEffLightObj`, then `TopOfSheetObj` each `draw(o, frame)`;
7. `EndOfPacket`.

## Packets patched after they are queued

These register packets are **single copies shared by both frames**, unlike the sheets' own `packet[2]`:

- `RetDimxReg`: `draw_sheet` writes its data (`gDither[frame]`) just before referencing it; the next frame writes
  the other frame's matrix into the same packet while the previous frame's chain still references it.
- `EndOfPacket`: `draw_List_control` references it at step 2 **before** writing `gDither[frame]` into it at step 4
  and references it again at step 7. On the PS2 the whole chain is read after it is built, so both references
  send this frame's matrix; a reader that reads at reference time would send the previous frame's at step 2.

The port's 2D reader reads each packet when the stream reaches it, so it sees what the DMA saw. A Step 6 rewrite
must take the value as of the end of the frame's build for both (in practice `gDither[frame]` at draw time, which
is what the DMA sent: nothing else writes it between).

## Event effects (`061_eveffect`)

`DrawEventFogOne`, `DrawFireRotateOne1`, `DrawFireRotateOne4`, `DrawFireTorch`, `DrawFogSheet`: `Sheet`s drawn by
the event scripts. Each fixes its own state: fire = `SheetAlphaADD1` (additive), `TestReg`, `EffDimxReg`,
`Tex1RegOn`, the clamp, the packet; fog = `SheetAlphaADD2` (normal), `TestReg`, `Tex1RegOn`, the clamp,
`EffDimxRegD` or `EffDimxReg` by `f1f2`; `DrawFogSheet` fades alpha with `state[7] >> 2` up to `state[3]`.
`DrawFireRotateOne4` adds its quads by `sceVif1PkAddDataN` into the frame's packet (several flames per object).

## Shadows (`039_shadow`)

`DispShadow(pos, shadow, rot_x, rot_y)`: `shadow->packets[frame]` (`ShadowPacket`, 22 qwords: a VIF qw, GIF tags and
a fan of ten points `shadow->points[0..9]`), each point through `GsWSMATRIX` x rotation x translation (pos, y - 5)
with `sceVu0RotTransPers` into its XYZF quadword; fog in `.w` << 4; a point nearer than 200 gets the ADC bit
(0x8000: "do not draw the triangle this vertex closes"). Intent: "a round dark blob on the ground at pos, ten
vertices, faded by fog, not drawn when the camera is too close". `DispShadow2`: the same for the other shadow
kind.

## Weapon trails in battle: `DrawLocus` (`033_locus`; body in a legacy slot-B artifact)

`Locus` (inside each unit slot's `MdlSide.locus`, two per unit: [unit_slot.md](unit_slot.md) +0x3b0 and +0x1270):
`points[2][3][8]` (key points), `coeff[2][3][4]` at 0xc0 (per edge and coordinate, the cubic's four coefficients),
`packet[2]` at 0x120 (per frame, 108 qw: 6 header quadwords (VIF, GIF tags and the trail's drawing state;
`include/033_locus.h` has another view named `Locus`, of the trace data, which this is not) and 102 data quadwords: 17 steps x 2 edges x 3 qw,
the last of each the vertex `sceVu0RotTransPers` writes), `count`. Per frame, when `count`: t = i / 16 for i =
0..16, each edge's point = c0 t^3 + c1 t^2 + c2 t + c3 per coordinate, projected through `GsWSMATRIX` into the
frame's copy, and the copy referenced (108 qw). Intent: "a ribbon of 17 x 2 vertices following the blade's last
motion". The census counts it under the unit slots' heap addresses (`gDData`'s block: 0x1bd8000 and on in the
Free Mode run).

## Step 6

A sheet becomes one `r_draw` of a 4-vertex strip with the material (blend m, test, dither matrix, filter, clamp
region, TEX0); the register packets become material fields; the z-sort stays (it is the painter's order of
blended effects). The VU1 particle objects are already native (Step 3).

## Checked

- `Sheet` offsets: the header's struct and `SheetInfo`'s `prefix[0x1c0]` (the same `uv`); `SHEET_PACKET(sheet, 2)`
  = 0x10 + 2 x 144 = 0x130, the clamp.
- Register values: `setup_set_REG` (all literal) and `SetAlphaEnv` (`005_texture`), decoded with the GS manual's
  ALPHA (A, B, C, D, FIX), TEST, TEX1, CLAMP, DIMX, DTHE fields.
- `state[]` meanings: from the `switch`es of `draw_sheet` (which packet each value picks) and the `set_*` effect
  constructors that write them.
