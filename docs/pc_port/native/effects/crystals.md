# The crystals on the title and the mode menu

Native plan Step 5.2, second row. Unit `079_crystal` (`CRYSTAL_Init`, `CRYSTAL_Draw`, `CRYSTAL_MakeCubePacket`,
`CRYSTAL_SetPlatePacket`, `CRYSTAL_ZSort`); the packet layout is in [../layouts/menus.md](../layouts/menus.md)
(`CubePacket`, 27 quadwords a face).

## What the player sees

On the title screen and the mode menu (Musou Mode, Free Mode, Options ...), up to three spinning glass cubes, one
per choice, each with the mode's name on a plate inside. Every face shows the picture behind the cube, shifted a
few pixels along the face's normal (a refraction), tinted by the cube's colour and the face's light, with a white
highlight when the face turns toward `CrystalReflectDir`. The background moves (the title's picture, the menu's
mist), so what is seen through the glass moves with it.

## What the code does

`CRYSTAL_Draw` (every frame, per active cube) calls `CRYSTAL_MakeCubePacket(giDispFrame, i)`, which writes for each
of the six faces, into the frame's copy `CrystalCubePkt[SPR_FRAME][i][face]`:

1. **A local-to-local copy** (BITBLTBUF, TRXPOS, TRXREG, TRXDIR = 2): from the frame buffer **being displayed**
   (`giDispFrame`: block 0 or `CrystalAlternateFrameBase` = 0x500, i.e. the previous tick's finished picture;
   PSMCT16, width 640) to the work area `CrystalWorkBufferAddr` (set by `CRYSTAL_Init`; PSMCT16, width 640), the
   same rectangle at the same place: the face's screen bounding box (from its displaced vertices) grown by one
   pixel left/up and two right/down, clipped to x 1..637 and y 1..`CUBE_Y_LIMIT` (214 US/JP, 254 Europe).
2. TEX0_2 = the work area as a 1024 x 256 PSMCT16 texture (TBW 10, TCC 1), TEXFLUSH, CLAMP_2 = 0 (repeat), TEST_2 =
   depth GEQUAL, no alpha test.
3. **The face**: a 4-vertex triangle strip, Gouraud, textured, STQ, context 2; RGBAQ the cube's colour times the
   face's brightness (0.5..1.0 by the normal's angle to `CrystalEyeDir`); S, T = the vertex's screen position
   minus 4 x the normal's x, y, divided by 1024 and 256, with **half a line less on field 0** (`if (frame == 0)
   y -= 0.5`): the texture is a field and the copy has to line up with the field being drawn.
4. **The highlight**: the same strip untextured, ALPHA_2 = 0x48 (Cs x As + Cd, additive), colour 0x50 grey,
   alpha = 255 x (normal . `CrystalReflectDir`)^5.

The faces and the plate are drawn back to front (`CRYSTAL_ZSort`). Each face copies before it is drawn; all six
copy from the displayed buffer, which none of them draws into, so the order does not matter for what they sample:
every face samples **the previous tick's picture at its own screen place, displaced**.

GS features relied on: a local-to-local copy out of the displayed frame buffer, a texture inside the frame
buffers' memory (the work area), the half-line offset of interlaced fields (the `y -= 0.5`), 16-bit frame buffer
pixels read as a texture.

## How the port does it today (`port/src/gs_gpu.h`)

- `gpu_xfer`, `dir == 2`: the source rectangle lies in a render target the GPU drew to (the displayed buffer is
  "dirty"), so `gt_download(i, sx, sy, w, h)` reads that rectangle back from the GPU into GS memory, at the
  GS's resolution: **one readback a face**, 18 a frame with three cubes. Then, when the work area's texture already
  exists on the host (`e->handle >= 0 && !e->part`), `texture_copy` copies the same rectangle from the target into
  it at the internal resolution (format 2: 16-bit, alpha from TEXA); otherwise the rectangle is marked written
  (`e->part`) and decoded from GS memory at the next draw (`tex_fetch_raw`, `texture_part`).
- `g_state_build`: a texture marked `fromfb` is drawn linear when the internal resolution is above x1 (its pixels
  are a smoothed copy of the screen), and with `thalf` when the draw has the field's half-line offset: the port
  draws whole 448-line pictures (`g_ymul = 2`, no half-line offset), so `gpu_vertex` adds half a texel to T
  (`v.t += 0.5 * q`) to cancel the game's `y -= 0.5` on field 0.
- The work area is not a target: its blocks belong to no target (`own_mask` 0), so the copy's texture is a plain
  host texture updated in pieces.

## Seen running

US Free Mode script (title, mode menu), this lane's census (`fx8`): every local-to-local copy of the run is the
crystals' (`CrystalCubePkt`), 2,880 from block 0 and 2,874 from block 0x500 (the two frame buffers, each while it
was the **shown** one), all PSMCT16 to the work area at block 0x15c0 (texture slot 3), source and destination at
the same place, the largest 193 x 60 pixels. No other copy anywhere in Free Mode or the opening. `DW2_GPUSTATS` over the same 600 frames: 5,754 readbacks and 5,753 partial decodes, i.e. every copy took the readback-and-decode path (`gt_download`, then `texture_part` from GS memory), not the target-to-texture `texture_copy` (this run was at x1, `DW2_RESOLUTION=1`; why the copy path was not taken was not looked into). (The layouts
lane's run counted 46,032 face kicks and 5,754 transfers, [../layouts/index.md](../layouts/index.md).)

## Replacement with the renderer

The copy exists only to get last frame's picture under the face; the native version samples that picture
directly:

1. At the end of a frame, the renderer keeps its finished picture as a texture (`r_copy_scene_to_texture` into a
   handle `prev`, or the targets ping-pong so the previous one is still there: no copy at all).
2. `CRYSTAL_MakeCubePacket` under the PC switch records, per face, the face strip with texture `prev`, the same S,
   T (the vertex's displaced screen position / 1024, / 256, as fractions of a 1024 x 256 texture whose top-left
   640 x 224 is the picture), repeat wrap, Gouraud colour, depth GEQUAL; then the highlight strip as now.
3. The half line: the native renderer has no fields, so the `y -= 0.5` on field 0 goes (under the PC switch), and
   the port's `thalf` with it (NATIVE_PLAN 9.2 "interlace is gone for good").

Pixel identity at x1: the copy rectangle always contains every sample the face takes (the box is the displaced
vertices' box grown by 1 and 2), so sampling the whole previous picture gives the same texels as sampling the
copy, as long as the sampler is the same (point at x1: TEX1_2 is whatever the 2D set-up left, the port uses it;
linear above x1 for `fromfb`, kept). Two differences to check by picture diff: the 16-bit frame (the PS2 copy is
5:5:5; the port's `texture_copy` copies the target's values as they are, so it matches the port, not the PS2), and
the half line (field 0 samples half a line higher on the PS2; the port's `thalf` already cancels it).

Work: small. One "previous picture" texture per frame, one game function under the PC switch, no readbacks (the
18 a frame today go away).

Needs in the renderer interface: a texture handle for "the picture finished last frame" (`r_copy_scene_to_texture`
does not exist in `dw2_render.h` yet).
