# Texture uploads: `LoadImageEnv` and the texture bank (`gulTexData`, `gulClutData`)

Native plan Step 5.1. Units: `005_texture` (`load_tim` and `LoadPixel`, `LoadPixelToAdr`, `LoadTim2ImgToAdr`,
`LoadClut0`, `LoadClut0ToAdr`, `LoadTim2Clt`, `init_texture_buffer`, `get_buff_w`), `044_kanji` (`KanjiLoadUV`,
`PutKanji`), `002_main` (`FillFB16Extra`, `StartOpening`'s `ClearLine`), `038_mainsprt` (`read_mainsprt`).
The C++ opening's own uploads are in [opening.md](opening.md); the grey-out's in [grayout.md](grayout.md).

What the player sees: nothing directly; every textured 2D and 3D draw of the game afterwards names what these
calls put in GS memory.

## Structures

### `LoadImageEnv` (`005_texture/_data.c`, static, 96 bytes): `sceGsLoadImage`

The SDK's image transfer set-up, one shared instance for every upload of `005_texture`
(`KanjiLoadUV`, `FillFB16Extra`, `ClearLine`, `PutKanji` keep their own on the stack). `sceGsSetDefLoadImage(env,
tbp, tbw, psm, x, y, w, h)` fills it; `sceGsExecLoadImage(env, pixels)` sends it and the pixels on the GIF
channel (path 3) at once (the census's "LoadImageEnv" transfers), then `WaitLoadImage` (`sceGsSyncPath`) waits.
`SetDraw(0)` / `SetDraw(1)` around it stop and restart the frame's drawing so the transfer does not cut into a
packet. Layout (SDK): a GIF tag (A+D, 4 writes), BITBLTBUF (destination base `tbp`, width `tbw` in 64-pixel units,
format `psm`), TRXPOS (`x`, `y`), TRXREG (`w`, `h`), TRXDIR (0: host to GS), then an IMAGE GIF tag whose loop count
is the pixel data's quadwords. Nothing outside the SDK reads it.

| Call | tbp | psm | x, y, w, h | Intent |
| --- | --- | --- | --- | --- |
| `LoadPixel(tim, type, x, y, slot)` | `gulTexData[slot].adr >> 6` | type&7: 0 PSMT4 (20, width x4), 1 PSMT8 (19, x2), 2 PSMCT16 (2), else PSMCT24 (1, x2/3) | the TIM image's own size, at x, y inside the slot | "texture slot `slot`'s pixels at x,y" |
| `LoadPixelToAdr` / `LoadTim2ImgToAdr` | an address the caller allocated | as above | 0, 0, the image's size | "a texture at a given place" |
| `LoadClut0(tim, type, palette)` / `LoadClut0ToAdr` / `LoadTim2Clt` | `gulClutData[n].adr >> 6`, or the given address | the palette's format (PSMCT32 0 / PSMCT16 2) | 8 x 2 tiles (16-colour palettes: one tile; 256-colour: 16 tiles of 8 x 2 at (i%2)*8, (i/2)*2) | "palette n's colours" |
| `KanjiLoadUV` | `gulTexData[2].adr >> 6` (the font page) | PSMT4 (20), width 16 | the glyph cell's x, y, 24 x 24 (`KANJI_CELL_SIZE`) | "glyph c into the font page's cell" |
| `PutKanji` (C++) | the font page | PSMT4 | cell (slot % 42, slot / 42) | the same for a message's glyph |
| `FillFB16Extra`, `ClearLine` | 0 (the frame buffer) | PSMCT16 | one line at a time, `width` x 1 | "fill lines of the picture with white (0xffff)": wipes, not textures |

The return value of the image calls is a TEX0 word (TBP0 = slot address >> 6, TBW = blocks, PSM, TW/TH = log2 of
the slot's width/height, TCC = 1 (bit 34)); of the palette calls the TEX0 bits CBP (bits 37-50) = palette address
>> 6, CPSM (bits 51-54), CSA (bits 56-60, `palette_selector`) and CLD = 4 (bit 63: load the palette when CBP
changes); the caller ORs the two into one TEX0. `load_tim` does both.

### `gulTexData`, `gulClutData` (pointers to `TexBuffData[]`, 32 bytes each)

| Offset | Field | Type | Meaning |
| --- | --- | --- | --- |
| 0x00 | `adr` | u64 | the slot's GS address in 32-bit words (`>> 6` = the block address used in TBP0/CBP) |
| 0x08 | `w`, `h` | int | the slot's width and height in pixels, after `get_buff_w` rounded them to the format's page |
| 0x10 | `psm` | int | the slot's GS format |
| 0x14 | | int[3] | padding |

`init_texture_buffer` (called from `set_main_graph` and again per mode: game, character select, ending) points
them at `game_gulTexData[50]` / `csel_gulTexData[45]` / `ending_gulTexData[3]` and `main_gulClutData[720]` /
`ending_gulClutData[296]`, and lays the slots one after another from a start address (in the frame buffers'
unused last pages, then above them). Every 2D builder reads `gulClutData[n].adr` (as `gulClutData[n][0]`, the
array seen as `u64[4]`) to put palette n into a TEX0: the pattern

    tex0 = (sprt_tex0 & 0xfff8001fffffffff) | ((gulClutData[n][0] >> 6) << 37)

means "the HUD sprite sheet (`sprt_tex0`, texture slot 0, loaded by `read_mainsprt` with its palettes from 80 on)
drawn with palette n". This pattern is in `GDISP_*`, `KCNT_*`, `TDSP_*`, `MKNJ_*`, `Bri_main`, `charsel`, the
stage-clear screens, and most of the HUD: a Step 6 rewrite should turn it into "sprite sheet S, palette n"
(`r_texture_game` today, a palette handle after Step 5).

## Step 5 / 6

`r_texture_create` from the decoded TIM at the place of `LoadPixel`; `r_texture_update` for the font page's
cells (`KanjiLoadUV`, `PutKanji`: a page of 42 x 42 cells of 24 x 24, 4-bit, rewritten while text is on screen);
palettes as their own small textures keyed by `n` (Step 5 item 3; the survey found them uploaded in 8 x 2 pieces
inside the shared palette area, named by the block they lie in). `FillFB16Extra` / `ClearLine` become a white
fill of the given lines (`r_draw` of a rectangle), not a transfer.

## Checked

- The field meanings of `sceGsLoadImage` are the SDK's (Sony's `libgraph` structure, `sceGsSetDefLoadImage`'s
  own arguments); the census sees these transfers as `xfer dir 0` with the BITBLTBUF format of each row
  (`DW2_GSCENSUS=1`: psm column), matching the table above (4-bit for the font, 8-bit and 4-bit for textures,
  16-bit for the lines, 32-bit/16-bit for palettes).
- The `TexBuffData` fields: `init_texture_buffer`'s `set_tex` / `set_clut` write exactly these four fields, and
  `LoadPixel` reads `adr` and `w`/`h` back for TBP0, TBW and TW/TH.
