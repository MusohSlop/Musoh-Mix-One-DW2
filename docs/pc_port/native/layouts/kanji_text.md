# Text: the kanji/ASCII printer (`kc`, `KPutsVifTrans`)

Native plan Step 4 (packet reader) and Step 6. Unit `044_kanji` (some 70 functions: `KPuts*`, `KMakeSp`,
`KspbufSelect`, `SeatspSelect`, `KPutsSeatSub`, `KanjiLoadUV`, `PutKanji`); header `include/044_kanji.h`.
Drawn every frame of a battle (messages, the officers' lines), the option and memory-card screens, the briefing.

What the player sees: text windows ("seats": translucent boxes with a gradient edge) and lines of text in them,
each letter a sprite from the font page; letters can slide, fade, blink, shake; the whole text can pixelate
(mosaic) for a scene change.

## The context `kc` (`KanjiContext`, one global; JP 0x1eed0 bytes, US and EU larger)

The front of `kc` is the printer's packet store; the window state, the string and sprite tables and the
animations follow. Offsets by release (`include/044_kanji.h` has the C view; `KC_*` macros):

| Offset (JP / US / EU) | What | Type |
| --- | --- | --- |
| 0x0000 | `seat_env`: VIF qw (FLUSH, DIRECT) + GIF tag + 8 A+D writes (`EnvironmentPacket`, 0xa0): the seats' drawing state, from `KPutsInitSub(&kc, 2)` | packet |
| 0x00a0 | `fixed_dither[2]` (`RegisterPacket`, 0x30 each: VIF qw, GIF tag 1 A+D, one write) | packet, per frame |
| 0x0100 | the seats' bands: `[2 frames][4 seats]` x 336 bytes (3 `SeatBand`s of 112: VIF qw, GIF tag, PRIM, 4 x (RGBAQ, XYZ2), pad), reached through `SeatspSelect` | packets |
| 0x0b80 | `restore_dither[2]` | packet, per frame |
| 0x0be0 | `sprite_env` (`EnvironmentPacket`): the letters' drawing state, `KPutsInitSub(+0xbe0, 0)` | packet |
| 0x0c80 | `mosaic[2]`, 0x0ce0 `normal[2]` (`RegisterPacket`s writing CLAMP_2) | packets, per frame |
| 0x0d40 | the letters: `[2 frames][KC_SPRITES]` x 144 bytes (`GlyphPacket`: VIF qw (FLUSH, DIRECT 8), GIF tag `VGT_TAG`, TEX0, PRIM 0x31c, 4 x (RGBAQ, UV, XYZ2)); KC_SPRITES = 256 / 544 / 1024 | packets |
| 0x12d40 / 0x27140 / 0x48d40 | `final_env` (`EnvironmentPacket`, `KPutsInitSub(.., 1)`): the state put back after the text | packet |
| 0x12de0 / 0x271e0 / 0x48de0 (`KC_FRONT`) | the window: put mode, centring, cursor x/y, window x/y/w/h, pen offset, main / back / frame colour, letter width, glyph height (US/EU), line pitch, loop id/mode | ints |
| then | `seat[4]` (used, colour), `entry[KC_ENTRIES]` (one per string: active, start sprite, end sprite), `sprite[KC_SPRITES]` (used, first/last cell), `sp_enabled` (at `KC_SP_ENABLED`; also the next sprite index while a string is made), `sp_anim[KC_SPRITES][2]` and `str_anim[256]` (`SpAnim`: move / fade / up-down; from/to x, y, step, time, counter), the seat animations (`KC_SEAT_FADES`: 4 x 40 bytes), the mosaic level | state |
| JP only | `first_cell`, `occupied[42 x 42]` (the font page's cells in use: 0 free, 1 used, 2 freed this frame) | state |

`KspbufSelect(mode, id)` / `SeatspSelect(mode, id)` hand out a letter's / a seat's packet: mode 0 allocates a slot
(first unused) and records the frame it was written in; mode 1 returns this frame's copy, first copying the other
frame's copy over it if the letter was last written in the other frame; mode 2 returns the copy of the frame it
was **last written in**, which can be the other frame's.

## The packets, as drawing intent

`KPutsVifTrans` (once per frame, after the HUD) references, in order:

1. If any seat is used: `seat_env`; `fixed_dither[frame]` = DIMX (0x44) `0x2121121221211212` (a fixed dither
   matrix for the gradients); for each used seat its three bands (`SeatspSelect(2, i)`): "a box at (x, y, w, h) of
   colour `kc.seat[i].color`, its edges fading out" as three Gouraud quads; `restore_dither[frame]` = DIMX
   `gDither[frame]` (the frame's own matrix back).
2. If any letter exists (`kc.sp_enabled`): `sprite_env`; for each active string, its letters
   `KspbufSelect(2, j)` for j = start..end: "letter c of the font page (cell (slot % 42, slot / 42), 24 x 24, or
   the ASCII cell of `gAsciiCell[c - 32]` in US/EU) at (x, y)-(x + `moji_w`, y + `glyph_h`), colour per corner
   (`KPutsSetRGBAll`, `kc.frame_color`, alpha by the fade), palette `280 + kc.main_color`"; z 0xffff. When the
   mosaic is on (`kc.mosaic & 15` = level), the strings marked `pad == 1` are drawn after `mosaic[frame]` =
   CLAMP_2 REGION_REPEAT with UMSK = VMSK = 0x3ff - `mosaic_masks[level]` (texel coordinates lose their low bits:
   the letters turn to blocks) and `normal[frame]` = CLAMP_2 5 (clamp) puts it back.
3. `final_env`.

TEX0 of a letter: the font page `gulTexData[2]` (4-bit, 1024 or 512 wide, TCC 1, TFX 0 (modulate)), CBP from
`gulClutData[280 + main_color]` (the text colours are palettes, `KPutsTexPalInit` loads them: `knjpal.clt` / a
sector of the disc). PRIM 0x31c (bits: type 4 TRISTRIP, IIP, TME, FST, CTXT; ABE and FGE off): "a textured, Gouraud-coloured strip of
two triangles in context 2 with UV (texel) coordinates, not blended". The eight writes of `sprite_env` (and of `seat_env`, the same) come from
`KPutsInitSub`, which is not in C yet; read from the running game (US, `kc + 0xbe0`, [index.md](index.md)): TEST_2
0x5000d (alpha GREATER 0, depth GEQUAL), DTHE 1, TEX1_2 0x61 (bilinear), ALPHA_2 0x8000000044 (the usual blend), PABE
0, TEXA 0x8000008080 (TA0 0x80, AEM 1, TA1 0x80), FBA_2 0, CLAMP_2 5 (clamp). The blend equation is set, but the
letters' PRIM has ABE off, so they are drawn opaque with their alpha-0 texels skipped; the seats' bands carry
their own PRIM.

## Packets referenced after they are rewritten (important for Step 6 and the packet period)

The letters and seats are **retained**: written once when the text is made (`KMakeSp`, `KPutsSeatSub`) and then
referenced every frame for as long as the text stands, from the copy of the frame they were written in
(`KspbufSelect(2, ...)`), which may be the other frame's. Frame N can therefore reference packets of frame N-1's
copy; when frame N+1 changes that letter (mode 1), it copies into frame N+1's copy, which is the very copy frame
N-1 used and frame N still references. On the PS2 the DMA of frame N is over long before; on the PC a late DMA
thread could read the letter as frame N+1 rewrote it. (The port's 2D reader reads the packet when the stream
reaches it, so it sees what the DMA would have seen.) A Step 6 rewrite has no such issue: it draws from `kc`'s
state each frame.

The two dither packets are also per frame, but `restore_dither` is rewritten every frame with `gDither[frame]`
just before it is referenced: harmless.

## Step 6

Keep `kc`'s state (window, strings, sprites, animations); replace the packet store at its front with per-letter
records (cell, position, colours) and draw each frame: seats as three Gouraud quads with the fixed dither (or a
renderer gradient), letters as textured quads with the palette `280 + main_color`, the mosaic as a texel-coordinate
mask in the material (`r_material.region` with REPEAT). The region differences (`KC_*`) disappear with the packet
store, since only the packet store's size differs between releases at the front.

## Checked

- Offsets: `PacketView` in `KPutsVifTrans.c` and `KspbufSelect`'s `State` give the same store (0xd40 + 2 x
  KC_SPRITES x 144 = 0x27140 in US, the `before_final` size); `KPutsInit` calls `KPutsInitSub` on exactly 0, 0xbe0
  and 0x12d40 (JP) / `KC_WIN`: the three environment packets.
- The mosaic: CLAMP_2 = register 9; data `(mask << 4) | (mask << 24) | 15`: WMS = WMT = 3 (REGION_REPEAT), MINU =
  MINV = mask: the GS manual's UMSK/VMSK.
- In the running game: `kc` is the largest 2D source of the Free Mode run (6.7 million kicks, [index.md](index.md));
  the environment packet's eight writes read from memory with `tools/pc_port/mem_peek.py` (above).
