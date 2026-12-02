# The battle HUD: gauges, counters, clock, name plates, pop-ups

Native plan Step 4 (done through the packet reader, `DW2_NATIVE=2d`) and Step 6 (the builders). Units
`069_setprim` (the packet templates), `071_gagedisp` (+ `GDISP_*Morale` in legacy slots E421/G11), `070_killcnt`,
`078_timedisp`, `072_mainknj`, `073_itemmess`, `074_stopmess`, `075_etcinfo`, `076_demomess`, `077_stgtitle`.

## The shared shape: `069_setprim`'s packets (`include/069_setprim.h`)

Every builder of this note keeps its packets in its own static buffer, **two copies, one per frame**
(`Xxx[2]`, indexed by `*(int *)0x70003ffc`), initialises them once (`*_Init*`, `GSPRM_Init*Packet`) and every frame
rewrites only the fields that move, then hands the whole buffer to the frame with one `sceVif1PkRef`. The buffer
starts with a VIF quadword (`GSPRM_InitVif1Code(p, qwc)`: FLUSH, NOP, NOP, DIRECT qwc) followed by packets:

| Packet | Size | Layout (offsets in the packet) | Drawing intent |
| --- | --- | --- | --- |
| `GsprmEnv` (head of every packet) | 0x90 | 0x00 GIF tag (7 A+D); 0x10 TEX1_2 (filter: `GSPRM_TEX1(1, f, f)`, f = `GsprmTexInfo.filter`); 0x20 CLAMP_2 (REGION_CLAMP to the cell: `GSPRM_CLAMP(2,2,u0,u1-1,v0,v1-1)`); 0x30 ALPHA_2 (0x8000000000: A=B=D=Cs, so the source replaces the picture, FIX 0x80; some slots 0x8000000044: (Cs-Cd)*As+Cd, the usual alpha blend); 0x40 PABE 0; 0x50 TEXA (TA0 0, TA1 0x80); 0x60 TEST_2 (0x5000f: alpha NOTEQUAL 0, depth GEQUAL); 0x70 DTHE 0 (no dither); 0x80 the primitive's GIF tag (`SPTEX_TAG`, `GT_TAG`, `GR_TAG`, `TL_TAG` + 1 loop) | "opaque (or alpha-blended where ALPHA is 0x44), skip texels of alpha 0, no dither" |
| `GsprmSprtPacket` | 0xc8 (+8 pad = 0xd0, a quadword multiple, in every array of them) | 0x90 TEX0_2; 0x98 PRIM (SPRITE, textured, ABE on); 0xa0 RGBAQ (colour 0x80 = 1.0; the Q word is the integer 1, unused with UV coordinates); 0xa8 UV 0 (u, v in 1/16 texel); 0xb0 XYZ2 0 (x, y in 1/16 pixel, z u32); 0xb8 UV 1; 0xc0 XYZ2 1 | "a textured rectangle from (x0,y0) to (x1,y1) showing texels (u0,v0)-(u1,v1) of `tex0`, tinted `rgbaq`" |
| `GsprmTilePacket` | 0xb0 | 0x90 PRIM (SPRITE, untextured); 0x98 RGBAQ; 0xa0 XYZ2 0, 0xa8 XYZ2 1 | "a filled rectangle" |
| `GsprmGourPacket` | 0xd8 (+8) | 0x90 PRIM (TRISTRIP, Gouraud); 0x98 + 16 i: RGBAQ, XYZ2 of vertex i (i = 0..3: top left, top right, bottom left, bottom right) | "a quad with a colour per corner" |
| `GsprmGourTexPacket` | 0x100 | 0x90 TEX0; 0x98 PRIM (TRISTRIP, textured, Gouraud); 0xa0 + 24 i: RGBAQ, UV, XYZ2 of vertex i | "a textured quad with a colour per corner" |

Conventions every builder keeps:

- **Coordinates.** x = (`gScreenX` + screen x) << 4, y = (`gScreenY` + screen y / `gResV_div`) << 4. `gScreenX` =
  2048 - 320, `gScreenY` = 2048 - `gResV`/2 (`set_main_graph`); `gResV_div` is 2 in the interlaced mode the game
  runs in (the frame buffer holds one field, `gResV` = 216 lines in US/JP, 256 in EU: a HUD laid out in full-frame lines has its y halved). The
  layout tables (`GsprmTexInfo`: x, y, u, v, w, h, clut, filter; 32 bytes) are in 640 x full-frame-line units.
- **Depth.** z = 65535 (or 65534 for a layer under it) with depth GEQUAL: the HUD is in front of everything and
  later HUD draws of the same z still pass.
- **Hidden means zero area.** A slot that must not show is not skipped: its corners are set to (0, 0) (sometimes
  z kept 65535), or x1 = x0. A rewrite must treat a zero-area rectangle as "not drawn".
- **Texture.** `tex0` is the HUD sprite sheet (`sprt_tex0`, texture slot 0, `read_mainsprt`) with the palette
  swapped in: `(sprt_tex0 & 0xfff8001fffffffff) | ((gulClutData[80 + n].adr >> 6) << 37)`; `n` is the
  `GsprmTexInfo.clut` of the slot, or a value chosen at run time (kingdom, health level, character). See
  [texture_upload.md](texture_upload.md).
- **Colour.** RGBAQ `0x1_AA_808080` (Q word 1, unused; neutral tint, alpha AA, 0x80 = opaque in the GS's scale).

## Draw order in a battle frame

`GameLoop` (007_gmain), after the 3D: `draw_List_control` (dither off, see [effects_2d.md](effects_2d.md)),
`draw_minimap` ([minimap.md](minimap.md)), `DMES_MoveDrawFont`, then `MKNJ_DrawName`, `EINF_DrawBan`,
`IMES_DrawInfo`, `draw_mainsprt` = `GDISP_DrawMorale`, `GDISP_DrawPlayer`, `GDISP_DrawEnemy`, `KCNT_DrawCount`,
`KCNT_DrawCombo`, `TDSP_DrawNum`, then `KPutsVifTrans` (text, [kanji_text.md](kanji_text.md)) and the fade or
`SMES_DrawMess` ([fade_screen.md](fade_screen.md)). Order is the painter's order: the rewrite must keep it.

## The builders

### `GDISP_DrawMorale` (legacy slot E421; init `GDISP_InitMorale`, slot G11): the morale bar

`GdMrPkt[2][672]`: VIF qw; +0x10 a `GsprmSprtPacket` (the bar's frame, palette `GdMrTexInfo.clut`); +0xe0 and
+0x1c0 two `GsprmGourPacket`s (z 65534), colours `GdMrGageColor[0]` / `[1]` (our side, the enemy's), corners
`GdMrGageXYPos`. The legacy code writes by halfword index into 224-byte views: `sprites[1].words[88]` and
`[104]` (bytes 0xb0 and 0xd0 of the first quad: vertices 1 and 3's x) and `sprites[2].words[80]`, `[96]` (bytes
0xa0, 0xc0 of the second: vertices 0 and 2's x) all get (`gScreenX` + 472 + `GdMrGageLen`) << 4. Intent: "two
gradient bars, ours from the left edge to x = 472 + len, the enemy's from there to the right edge, under the
frame sprite". qwc 42.

### `GDISP_DrawPlayer` / `GDISP_InitPlayer`: the player's gauge

`GdPlPkt[2]` (`PlayerGaugePacket`): VIF qw, 17 `PlayerGaugeSprite` (Sprite 0xd0 + 8), a `GsprmGourTexPacket` for the
name (JP) or `name_us` letters (US/EU, the ASCII cells of `MKNJ_SetCharaName`), qwc 461 (US; FR 557, DE 573).
Layout table `GdPlTexInfo[17]`.

| Slot | What | Moves with |
| --- | --- | --- |
| 0 | the plate, palette `char_homeland[model] + clut` (the kingdom's colour) | init only |
| 1 | the bar's body, x1/u1 widened by `GdPlMaxLenNow - 64` | max life |
| 2 | the bar's end cap, moved by the same | max life |
| 3 | the damage trail: x1 at `GdPlLifeLenNow + GdPlLifeLenTimer/2`, alpha-blended (ALPHA 0x44) at alpha 0x40 | life lost recently |
| 4 | the life bar: x1/u1 at `GdPlLifeLenNow`; palette 19 / 20 / 21 for >= 60% / >= 30% / less | life |
| 5 | the musou bar: x1/u1 at `GdPlMusoLenNow`, tint `GdPlMusoRGB` (it flashes when full) | musou |
| 6 | the portrait: cell (model % 8, model / 8) of the portrait sheet, palette `model + clut` | init |
| 7, 8 | static parts of the plate | |
| 9, 10 | the arrow count's two digits (`GdPlYumiCount`; digit 10 = blank, drawn as zero area) | arrows |
| 11-13 | the timed power-ups' frames (alpha-blended at alpha 0x60); x1 = x0 (hidden) when `GdPlTimeLen[i]` is 0, else x0 + 56 | item timers |
| 14-16 | the timed power-ups' fill, x1 = x + `GdPlTimeLen[i]` | item timers |

### `GDISP_DrawEnemy`: the gauge of the officer last hit

`GdEnPkt[2]` (`EnemyPacket`, `include/071_gagedisp.h`: 16 sprites in US/EU, 17 in JP; `name` and `corps` text
blocks of `GD_EN_TEXT` bytes, `MKNJ_ChgCharaName` writes the letters; `gage[224]` a `GsprmGourPacket`). Drawn when
`GdEnDispFlag`. Slot 0: plate, palette `GdEnTeamID + clut`; 3, 4: bar body and end cap at `GdEnMaxLenNow`; 5: the
damage trail; 6: the life bar (`GdEnLifeLenNow`); 7: the portrait (`GdEnModelID`); 8.. (`GD_EN_MORALE0`, 8 in
US/EU, 9 in JP) 8 morale pips, each shown (x1 = x0 + width) when `GdEnCorpsMorale` >= 100 (i + 1); `gage`: the
partial pip, its right edge `*(u16 *)(gage + 0xb0)` and `+ 0xd0` (vertices 1 and 3's x) at
`GD_EN_MORALE_X + (morale % 100) * 64 / 100`.

### `KCNT_DrawCount`, `KCNT_DrawCombo`: the KO count and the combo count

`KCntPkt[2]`: VIF qw, `SPRITE_COUNT` = 3 + 4 x 4 + 4 sprites: 0-2 the "KO" label (slot 0 pulses: grows by
`KCntTimer` and brightens), 3-18 four digits x four trail copies (the trail fans out while `KCntTimer` runs, alpha
falling per copy; digit = blank -> zero area), 19-22 the "+N" flash of the last kills (`KCntFlushTime`,
`KCntFlushNum`). `KComPkt[2]`: a label sprite then `COMBO_DIGITS x COMBO_TRAILS` `GourTex` quads, colours per
corner from `KComNumColor`, positions from `KComNumXYPos` (the digits jump), alpha by `KComTimer`.

### `TDSP_DrawNum`: the clock

`TDspPktFont[2]`: VIF qw, 8 sprites (0xd0 each), qwc 0x69. Characters are 32 x 32 cells of the sheet, cell c at
((c % 8) * 32, (c / 8) * 32); 10 = blank, 38 = ':' , 39 = '"' (or '.'). Mode 0 shows `TDspCharaData[8]` (a fixed
text); otherwise h, h, ':', m, m, '"', hundredths, hundredths from `TDspTime` (frames; `FR` converts for 50 Hz).
Colour white `0x180808080` (mode 2) or orange `0x1802010ff`. Mode 3: not drawn.

### `MKNJ_DrawName`: officers' name plates

`MKNJ_NamePkt[2][28]`: per officer on screen a VIF-less packet (`MknjNamePacket`: GIF tag; JP a
`GsprmGourTexPacket` of the name, US/EU a `GsprmEnv` + up to 15 letters of 112 bytes each from the ASCII atlas;
then 4 `MknjIcon` sprites at 0x730 (US) / 0x110 (JP): rank and side icons). Position: the unit's head point
(`MKNJ_NamePoint` + the unit's coordinates) through `GsWSMATRIX`, clipped (`GSPRM_ClipMinv/Maxv`); the name fades
out over `MKNJ_FADE_T` frames. It reads the **unit table** by raw offset: `gDData` (stride 0x21e0) `+0x08` the
unit's info (`MknjCharInfo`: icons at 0x0c/0x10, colour 0x15, kind 0x25), `+0x0c` its coordinates, `+0x26`
active, `+0x2c` the name timer; and `maindata + 0x3e30` the player's info. These belong to the unit family
(`025_dispunit`, `026_unitalgo`), not to the HUD: a rewrite should take them from the unit structure's header once
that is named.

### `IMES_DrawInfo`: item pick-up pop-ups

`IMES_InfoPkt[2][3]` (`ImesPkt`: VIF qw + 4 `ImesQuad` = sprite + pad), up to three at once
(`IMES_InfoMan[3]`: active, type, timer, owner, pos). Each is a billboard at `pos` (projected through
`GsWSMATRIX` with the camera's rotation, fog from `Fog_inf`) made of four sprites (frame and the item's picture,
`IMES_Tex[28]`, `IMES_DispTable[24][4]`). qwc 0x35 per pop-up.

### `EINF_DrawBan`: the banner marker

`EInf_BanPkt[2]` (`BanPacket`), `EInf_BanMan` (active, timer, frame, position). A billboard at a 3D position, alpha
rising to 64 over 16 frames, an animation frame bouncing 0..8; qwc 27.

### `SMES_DrawMess`, `SMES_DrawStage`: the pause / stop messages

`SMesPacket` (`074_stopmess`): VIF qw; +0x10 a base tile (`TilePacket`, 176 bytes: a dark rectangle); +0xc0 two
"hide" tiles; +0x220 two text sprites (`SprtPacket`: RGBA at +0xa0, UV/XYZ after); +0x3c0 two line tiles; qwc 82.
`SMStgPkt[2][608]`: VIF qw, a tile, then two sprites; `SMES_DrawStage` writes the second's RGBAQ at byte 352
(= 0x10 + 0xb0 + 0xa0) with alpha pulsing 0..128 over 128 frames: "the stage name blinks"; qwc 38.

### `DMES_MoveDrawFont`: "DEMO"

`DMesPktFont[2][DMES_N * 208 + 16]`: VIF qw then `DMES_N` sprites of 208 bytes; the RGBAQ of each at
`16 + i * 208 + 160` gets alpha pulsing 0..128 (`DMesTimer`); drawn while `gGameMode & 8` (a demo).

### `STGTL_MoveDraw`: the stage title at the battle's start

`StgDrawPacket` (`077_stgtitle`): VIF qw + `StgDrawSprite`s (a `StgSprtPkt` + 8-byte pad each); the title's letters
slide and fade in, then out (frame counts x5/6 in the 50 Hz build).

## Packets patched after they are queued

None in this family: every builder writes only the copy of the frame being built (`[*(int *)0x70003ffc]`), and
the other copy is the one the DMA reads. (The kanji text and the sheet effects are different: see their notes.)

## Step 6

Each builder becomes calls of the renderer per slot (`r_draw` of a rectangle or a Gouraud quad with the material
of its `GsprmEnv`), reading the same game variables (`GdPl*`, `GdEn*`, `KCnt*`, `TDsp*`...). The two copies and
the VIF quadword go. The `GsprmTexInfo` tables stay (they are the layout); the 12.4 / `gScreenX` / `gResV_div`
arithmetic becomes the renderer's 2D coordinates (`r_origin`); the widescreen rule (battle HUD to the corners,
docs memory) applies here: the slots of the left gauges anchor left, the enemy gauge, the counters and the clock
anchor right.

## Checked

- Packet shapes: `include/069_setprim.h`, `include/071_gagedisp.h` and each unit's own struct; raw offsets
  (`GdMrPkt` halfword indexes, `gage + 0xb0/0xd0`, `SMStgPkt + 352`, `DMesPktFont + 176 + i*208`) resolved against
  those shapes: each lands on an XYZ2 x or an RGBAQ, which is what the code writes there (a position or a colour
  with the Q word 1).
- Slot meanings of the player gauge: from `GDISP_InitPlayer` (which slot gets the kingdom palette, the portrait,
  the blended alpha) and `GDISP_DrawPlayer` (which variable moves which slot). Spot-checked in the running game
  (slot 4, the life bar: TEX0's palette, UV and XYZ against `GdPlLifeLenNow` and `GdPlTexInfo`): [index.md](index.md).
