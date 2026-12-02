# The opening's frame-buffer effects (`CEffect2D`)

Native plan Step 5.2 ("Save, defocus and after-image: `CEffect2D` passes use a buffer as a texture") and Step 6.
Unit `098_feffect` (`CEffect2D::Init`, `Update`, `SetFrameBuffEffectInfo`, `AddFrameBuffEffectSave` / `Load` /
`Defocus` / `Scale` / `Shake`, `SetFrameBuffSpr`, `SetFrameBuffTexReg`, `ChangeFrameBuff`, `Set/ResetAlphaGSReg`,
`Set/ResetZTestGSReg`, `Set/ResetFrameBuffGSReg`, `AddNormalSpr`, `AddMaskSpr`, `AddStripSpr`,
`AddChunkFrameBuffSpr`, `SetFade`, `SetFlash`, `SetLoadColor`, `SetScaleNum`, `g_SetActiveBuffForEffect`). One
instance, `CBaseScene::m_pEffect2D`, made by `CBaseScene::Create`; the scenes add its chunks to their display
lists.

What the player sees in the opening: the picture blurring out of focus (defocus), zooming ghost copies (scale),
a shaking double image (shake), a frozen picture kept and shown again later (save / load), flashes and fades.

## The building blocks (each a DMA CNT + VIF FLUSHA + DIRECT block in the display list)

| Function | Writes | Intent |
| --- | --- | --- |
| `ChangeFrameBuff(p, addr)` | FRAME_1 (76 = 0x4c) = `(addr >> 13) | 0xa0000` (FBP = addr / 8192, FBW 10 = 640) | "draw into the buffer at addr from now on" (the save buffer or the active frame) |
| `SetFrameBuffTexReg(p, addr)` | TEX0_1 (6) = TBP0 addr >> 8, TBW width/64, PSMCT32, TW 10, TH 8 (1024 x 256); TEX1_1 (20 = 0x14) = 96 (bilinear) | "sample the buffer at addr" |
| `SetFrameBuffSpr(p, addr, x0, y0, x1, y1, z, alpha)` | `SetFrameBuffTexReg(addr)`, then a GIF tag (PACKED, 5 registers, PRE: PRIM 0x116 = SPRITE, textured, UV, not blended, when alpha is 128; 0x156 = the same blended (ABE) otherwise) with RGBAQ (`vcRgba`, alpha), UV (`uiUV[0..1]`), XYZ2 (`uiBordPos[0..1]` + x0, y0, minus the half-line offset; z), UV (`uiUV[2..3]`), XYZ2 | "draw the picture at addr as a rectangle with these corners and texels, colour vcRgba, alpha a" |

`uiUV[4]` (texel rectangle, normally 0, 0, width, height) and `uiBordPos[4]` (screen rectangle in 12.4 around
2048) are members; `_nHalfOffset` the field's half line; `_nActiveBuff` the frame being drawn (set by
`g_SetActiveBuffForEffect(field, buffer)` from `RunOpening`); `FEFFECT_SAVEBUFF` the save buffer's address (3
frames of 0x8c000 bytes in US/JP, PAL frames in EU).

## The effects

- **Save** (`AddFrameBuffEffectSave`): draw into the save buffer the active frame's picture (alpha 128), then draw
  into the active frame again: "keep a copy of this picture".
- **Load**: draw the save buffer over the active frame with alpha `m_LoadColor[3]`: "show the kept picture".
- **Defocus**: into the save buffer, the active picture shrunk to 3/4 (and twice to 480 x 168 texels at -160, -56
  offsets: two more halvings); back into the active frame, the save buffer drawn over it twice (z 8192 alpha
  128, then z 24576 alpha 96): "a blurred copy laid over the picture".
- **Scale**: `m_nScaleNum` copies of the active picture over itself, each one pixel larger on every side, alpha
  32: "a zoom blur".
- **Shake**: two copies offset by (2, 1) and (-2, -1), alpha 32 and 64: "a shaking double image".
- `m_aFBType[]` / `m_aFBParam[]` (`SetFrameBuffEffectInfo`) say which effects the scene wants this frame.
- `Update`: the flash fades by 4 a frame; the fade (`m_nFade`) by 1, 2 or 5 by `m_nFadeType`; `m_nFrame` counts.

Every one of these reads a frame buffer as a texture while drawing into another: on the PC the renderer needs the
picture as a texture (`r_copy_scene_to_texture`) and a second target for the save buffer.

## Step 5 / 6

Keep the effect list and parameters; replace each building block: `ChangeFrameBuff` -> select a render target (the
scene, or a "save" target of the same size), `SetFrameBuffTexReg` + `SetFrameBuffSpr` -> draw a rectangle sampling
the other target's colour with the given texel rectangle, tint and alpha (bilinear, as TEX1 = 96 says). Pixel
identity needs the GS's bilinear sampling of a 1024 x 256 texture (TW 10, TH 8) whose 640 x 224 corner is the
picture: the texel coordinates stay in pixels of the source.

## Checked

- Register numbers and fields from the code's literals (FRAME_1 0x4c, TEX0_1 6, TEX1_1 0x14 = 20: context 1, as the PRIM's CTXT bit 0 says) and the GS
  manual; the effect sequences from the `AddFrameBuffEffect*` bodies (all short, shown above).
- Not checked in the running game: the opening's effects run only in the attract opening; the census run of the
  opening (index.md) counts their draws as renderer draws, which says they go through the renderer, not which.
