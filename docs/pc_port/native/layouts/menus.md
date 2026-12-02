# Menus and screens outside the battle: title, crystals, selection, options, stage clear, ending

Native plan Step 4 (packet reader), Step 5 (the crystals read the picture) and Step 6. Units `081_title`
(`TITLE_LoadDraw`), `079_crystal`, `054_charsel` (`draw_charsel`, `draw_stagesel`), `047_option`
(`OptionVifTrans`), `068_stgclear` (`stgclear0_draw` .. `stgclear3_draw`), `053_ending` (`ending_funccall`,
`KLVifTrans`), `060_briefing` (`g_make_mode_moji_vifgt`, `g_draw_mode_moji_vifgt`, used by several of them). The
briefing itself: [briefing.md](briefing.md).

All of them follow the HUD's pattern ([hud.md](hud.md)): a work area on the heap with **two copies of every
packet** (one per frame, index `*(int *)0x70003ffc`), written for the frame being built and referenced whole. None
patches a packet the other frame's chain references.

## The glyph packet (144 bytes, 9 qw): one letter of a menu word

`g_make_mode_moji_vifgt`, `g_set_font_moji*`, `OMakeMsgVifgt`, the stage-clear and selection texts: VIF qw
(FLUSH, DIRECT 8), GIF tag (`VGT_TAG`: PRIM + REGLIST), TEX0 (u64 4 of the packet: the font sheet with palette n; callers patch CBP with
`(gulClutData[n][0] >> 6) << 37`), PRIM (u64 5; the briefing's loading text sets 860 = 0x35c: TRISTRIP, Gouraud,
textured, blended, UV, context 2), then 4 x (RGBAQ, UV, XYZ2). Intent: "letter c of the menu font at (x, y), size `OFontSize[font]`, palette n,
colour per corner". Referenced 9 qw at a time; a word is `N` consecutive packets.

## Title: `TITLE_BgDraw`, `TITLE_StartDraw`, `TITLE_FadeDraw` (legacy A54, A22), `TITLE_LoadDraw`

Set up by `TITLE_Init` (two frame copies each, `GSPRM_Init*`): `TitleBgPkt[2]` (224 bytes: VIF qw + one sprite, the
title picture `TitleBgTex0`, z 1, dither on), `TitleStartPkt[2]` (224: "PRESS START", `TitleStartTex0`, z 0x8000,
ALPHA 0x44: blended), `TitleFadePkt[2]` (192: VIF qw + a `GsprmTilePacket` over the picture, z 0xffff, blended).
Per frame the legacy draw functions write one RGBAQ by raw offset and reference the packet: `TITLE_BgDraw`
`+176` (= 0x10 + 0xa0, the sprite's RGBAQ) = grey `TitleBgColor`, alpha 0x80 (14 qw); `TITLE_StartDraw` `+176` =
alpha `TitleStartAlpha` (the blink; only while `TitleStartDisp`); `TITLE_FadeDraw` `+168` (= 0x10 + 0x98, the tile's
RGBAQ) = grey `TitleFadeColor`, alpha `TitleFadeAlpha` (12 qw; only while the alpha is above 0). Intent: "the
title picture at brightness c; PRESS START at alpha a; a grey veil of alpha f over it".


`TitleLoadPkt[2][TITLE_LOAD_QWC * 16]`: a header of 11 qw (176 bytes) then `TITLE_LOAD_GLYPHS` glyphs of 13 qw
(208 bytes; the code steps a `u64 *` by 26) whose first u64 is the RGBAQ; each glyph's colour sweeps (a white-
yellow highlight running along "NOW LOADING" every 160 frames: R = G = 128 + 15 p, B = 128 - 4 p). While
`TitleLoadDisp`.

## Crystals (title and mode menu): `CRYSTAL_Draw`, `CRYSTAL_MakeCubePacket`, `CRYSTAL_SetPlatePacket`

Three spinning glass cubes (`CrystalManage[3]`: active, position, rotation, colour). Per cube and frame: a plate
(`CrystalPlatePkt[2][3]`, 27 qw: the mode's name, texture `TitleModeTex0` / `TitleContTex0` / `TitleCont2Tex0`)
and six faces (`CrystalCubePkt[2][3][6]`, `CubePacket` 0x1b0 = 27 qw), drawn back to front (`CRYSTAL_ZSort`, the
plate between the faces where it sorts).

`CubePacket`:

| Offset | Content | Intent |
| --- | --- | --- |
| 0x000 | VIF qw | |
| 0x010 | GIF tag, A+D: BITBLTBUF (0x50: source = the frame **being displayed** (`frame` = `giDispFrame`: 0 or `CrystalAlternateFrameBase`), destination = `CrystalWorkBufferAddr`), TRXPOS (0x51), TRXREG (0x52: the face's screen box + 2, clipped to 1..637 x 1..`CUBE_Y_LIMIT`), TRXDIR (0x53) = 2 (local to local) | "copy the picture under the face's bounding box into a work texture" |
| 0x060 | TEX0_2 (7) = the work page; **0x70 TEXFLUSH (0x3f) = 1** (the code calls this field `texa`: the register is TEXFLUSH, not TEXA); CLAMP (9) = 0 (repeat); TEST (0x48) = 0x50000 (depth GEQUAL, no alpha test) | "sample that copy" |
| 0x0a0 | GIF tag (TRISTRIP, Gouraud, textured, STQ, context 2), 0x0b0 RGBAQ, 0x0c0 4 x (STQ, XYZF2) | "the face, showing the copied picture displaced (refraction), tinted" |
| 0x140 | GIF tag (TRISTRIP, Gouraud, blended, context 2), ALPHA_2 (0x43) = 0x48 (Cs x As + Cd: additive), RGBAQ, 4 x XYZF2 | "a specular highlight over the face by the angle to `CrystalReflectDir`" |

The face samples last frame's displayed picture: Step 5's "copy the scene to a texture" item. The census sees the copy as `xfer dir 2` with a source in
a recent draw buffer.

## Character and stage select: `draw_charsel`, `draw_stagesel`

`csel_buff` (`CselBuff`, 0x7ac4 bytes, `include/054_charsel.h`): before `pkt` the font blocks (`FontBlocks`:
48 bytes, `environment[2]` (`MenuPacket`, 9 qw: `g_set_DefMenuEnv`), `title[2][CSEL_TITLE_N]`,
`subtitle[2][CSEL_SUB_N]`, `mode[2][...]` glyph packets); `pkt[2][0xd60]` at `CSEL_PKT_OFS` (0x1d70 JP): the
frame's panel, 214 qw, in which `+0x720` holds the drifting fog sprites (`kiri_move`: `SpritePacket`s of 8 u64)
and `+0xa30` the left/right selection arrows (`SelGour`: tag, 4 x (RGBAQ, XYZ2), animated by `g_SelLR_move`); then
`obj[28]` (`CselObj` 0x250: character id at 0x26, the model at 0x50 with its display list 0x34, rotation 0x40,
position 0x50, shown 0x190), the selection state (timer, slot, selected, direction, side...). Order:
environment, titles, subtitles, the panel; the 3D characters are drawn by the model family.

`ssel_buff` (stage select): `+frame*144` the environment (9 qw), `+288 + frame*2576` the map panel (161 qw),
`fonts_a[frame][SSEL_TITLE_N]`, `fonts_b[frame][SSEL_SUB_N]` glyph packets.

## Options: `OptionVifTrans`

`ocp` (`Option97`): `header[2][0xa0]` (two environment packets: style 1-2 and style 3), `packet[2][OC_PACKETS]`
(0x90: glyph packets of the menu texts), `extra[2][24]` (0x80: frames and cursors), then the message lists
(`List97`: flags, head; `Message97`: active, style, packet index, fade[10], move[10], next), the message pool, and
`visible[24]`. For styles 1..3, every list's messages of that style are drawn after the environment of their style
(switched only when it changes), then the visible extras. (The PC build draws its own rows first:
`PcOptionDraw`.)

## Stage clear: `stgclear0_draw` .. `stgclear3_draw`

`cl0buf` (page 0: the map) **shares the briefing's map layout**: the same functions draw it
(`set_stage_draw_env`, `g_draw_briefing_back` with a 112-byte background block per frame at `CL0_AT(30528)`,
`draw_briefing_stage` with the three stage packets at `CL0_AT(31152/31216/31280)` (0x40, 0x40, 0x60 apart as in
`brbuf` at 0x4050), `set_draw_ministage_env`, `draw_briefing_object` with matrices of 64 bytes at `CL0_AT(31408)`
and `CL0_AT(36592)`; flags 1 = opaque, 2 = half); then the environment (`CL0_AT(4608)`, 9 qw per frame), the panel
(`CL0_AT(4896)`, 801 qw per frame), the text glyphs `fonts[frame][STG0_FONTS]`. `CL0_AT` adds the regions' longer
text buffers. Pages 1-3 (`cl1buf`.. `cl3buf`): an environment (9 qw) and one panel (17, 90 or 12 qw) per frame at
`STG_AFTER_MODES(2880)` / `(3168)`.

## Ending: `ending_funccall`, `KLVifTrans`

`ecp` (`Ending`): `header[2][160]` (10 qw environment), `packets[2][8][144]` (the eight still pictures, each a
textured quad, shown while `animation[j].active`), the animations, and (US/EU) the current text line. Drawn over
the ending movie by `movie_endingfunc` (frame-locked: ticks 260..2100). `KLVifTrans` (`klp`): the Koei logo
screen: logo (10 qw), two tiles (9 qw), the back (10 qw).

## Others

- `GOVER_Draw(color)` (`080_gameover`, legacy A53): `GOver_Pkt[2]` (224 bytes: VIF qw + one sprite); writes the
  sprite's RGBAQ at +176 = grey `color`, alpha 0x80; 14 qw: "the GAME OVER picture at brightness c".
- `InpYNVifTrans(frame)` (`051_inpyn`): the yes/no question box of the memory card and stage-clear screens.
- `SetAimingTarget` (legacy E243, from `disp_unit`): the bow's aiming marker, one reference a frame.

These last two were not read in detail (no traffic in the measured runs).

## Step 6

These screens are retained layouts: each packet set is built once at the screen's start (`*_init`) and a few
fields animate. A rewrite keeps the layout data and draws each element per frame. The crystals need
`r_copy_scene_to_texture` (Step 5) for their faces.

## Checked

- The buffer sizes against each `sceVif1PkRef` size (9 qw = 144, 10 = 160, 27 = 0x1b0, 214 = `0xd60`/16 + 0).
- The crystal's register numbers (0x50-0x53, 7, 0x3f, 9, 0x48) are the code's literal `addr` stores; 0x3f is
  TEXFLUSH in the GS manual, which is why the field named `texa` holds 1.
- The stage-clear map's sharing of the briefing's layout: `stgclear0_draw` calls exactly `Bri_draw`'s sequence.
