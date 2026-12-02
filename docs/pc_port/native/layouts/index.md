# Layouts of the drawing-packet builders: index

The structures the game's remaining packet builders read and write, recovered ahead of Step 6 (native plan,
docs/pc_port/NATIVE_PLAN.md section 10) so that each rewrite can start from a note instead of the assembly. Lane
brief: [../lanes/native-layouts.md](../lanes/native-layouts.md).

## How the ranking was measured

US disc, Linux build of `native-layouts` at the main commit 3cf39e16, lockstep, the Free Mode pad script
(`tools/pc_port/pads/us_free.txt`: title, mode menu, character select, briefing, a battle) for 300 s, and the
attract opening (no pad, 240 s); `tools/pc_port/census_run.sh` then `tools/pc_port/census_report.py`.

1. **Every family native (the default), `DW2_GSCENSUS=sender`:** one source only, the renderer (256.8 million kicks
   and 18,713 transfers in 13,015 ticks of Free Mode). Nothing reaches the GS model as a packet any more: the 2D
   reader (`render_pk.c`, `gslib.c`) turns every remaining packet into draws. So this census no longer names
   builders; what still needs rewriting for Step 6 is what that reader reads, measured by run 2.
2. **The same with `2d` off (`DW2_NATIVE=models,stage,clipped,effects,vu0,render`), `DW2_GSCENSUS=1`:** each packet
   the 2D reader would have turned into draws is counted by the symbol of the buffer it comes from. This is the
   traffic of each builder: GS kicks (a vertex of a list, every vertex of a strip) per run.

## Ranked by traffic

US Free Mode, 300 s, 12,796 ticks (title, mode menu, character select, briefing, a battle); run 2 above. Kicks
are GS drawing kicks; transfers are image transfers.

| Rank | Source (buffer) | GS kicks | Transfers | Builder | Note |
| --- | --- | ---: | ---: | --- | --- |
| 1 | `kc` | 6,714,012 | | `KPutsVifTrans` (text windows and letters) | [kanji_text.md](kanji_text.md) |
| 2 | `map_buff` | 5,419,008 | | `draw_minimap` (the map's 256 tiles) | [minimap.md](minimap.md) |
| 3 | `group_buff` | 2,909,370 | | `draw_minimap` (group markers) | [minimap.md](minimap.md) |
| 4 | heap | 1,761,603 | | heap work areas, see "The heap's share" below | [menus.md](menus.md), [briefing.md](briefing.md), [effects_2d.md](effects_2d.md) |
| 5 | `MKNJ_NamePkt` | 1,654,100 | | `MKNJ_DrawName` (name plates) | [hud.md](hud.md), [unit_slot.md](unit_slot.md) |
| 6 | `GdPlPkt` | 497,448 | | `GDISP_DrawPlayer` | [hud.md](hud.md) |
| 7 | `KCntPkt` | 243,432 | | `KCNT_DrawCount` | [hud.md](hud.md) |
| 8 | `GdMrPkt` | 52,920 | | `GDISP_DrawMorale` | [hud.md](hud.md) |
| 9 | `CrystalCubePkt` | 46,032 | 5,754 | `CRYSTAL_MakeCubePacket` (faces; the transfers are the local copies of the picture) | [menus.md](menus.md) |
| 10 | `pgroup_buff` | 31,752 | | `draw_minimap` (the player's group) | [minimap.md](minimap.md) |
| 11 | `gDBuff` | 26,336 | | `main_callback` / `sceGsSwapDBuffDc` (the frame's clear: two kicks a frame) | [frame_display.md](frame_display.md) |
| 12 | `compass` | 21,168 | | `draw_minimap` | [minimap.md](minimap.md) |
| 13 | `LoadImageEnv` | | 12,959 | `005_texture` uploads | [texture_upload.md](texture_upload.md) |
| 14 | `gItemBuf` | 11,040 | | `disp_item_shadow` (item shadows) | [inline_blocks.md](inline_blocks.md) |
| 15 | `Brief_stgenv` | 9,444 | | `draw_briefing_stage` (depth reset) | [stage_env.md](stage_env.md) |
| 16 | `focus_buff` | 7,518 | | `draw_minimap` | [minimap.md](minimap.md) |
| 17 | `EInf_BanPkt` | 4,992 | | `EINF_DrawBan` | [hud.md](hud.md) |
| 18 | `CrystalPlatePkt` | 3,836 | | `CRYSTAL_SetPlatePacket` | [menus.md](menus.md) |
| 19 | `TitleBgPkt` | 2,286 | | `TITLE_BgDraw` | [menus.md](menus.md) |
| 20 | `StgTL_Pkt` | 2,112 | | `STGTL_MoveDraw` | [hud.md](hud.md) |
| 21 | `TitleStartPkt` | 1,624 | | `TITLE_StartDraw` | [menus.md](menus.md) |
| 22 | `fade_buff` | 952 | | `fade_set_alpha` | [fade_screen.md](fade_screen.md) |
| 23 | `_sCineData` | 724 | | `g_EventSetCinemaScope` | [fade_screen.md](fade_screen.md) |
| 24 | `TitleFadePkt` | 472 | | `TITLE_FadeDraw` | [menus.md](menus.md) |
| - | (renderer) | 213,334,182 | | everything native: models, stage, clipped, effects (VU1 particles, arrows), the C++ engines | [../model_format.md](../model_format.md), [../stage_format.md](../stage_format.md) |

Not drawn in this run (no traffic; the notes cover them): `GdEnPkt` (no officer hit), `TDspPktFont` (no clock in
Free Mode), `KComPkt`, `IMES_InfoPkt`, `SMES_*`, `DMES` (no demo), the stage-clear and ending screens, `map_u_buff`
(the radar: the map was open), `fade_buff_NoPri`, the event effects. The builders that write the frame's packet
directly ([inline_blocks.md](inline_blocks.md)) are counted under the frame packets' addresses (0x120000,
0x190000: `heap`) or as the renderer's, not by name.

### The opening

With every family on (run 1 in the opening: 240 s, 3,601 steps, the whole attract opening), the opening's display
lists are **the only packets left anywhere**: sent by `RunOpening`, 658,743 kicks and 383,334 image transfers
(`WriteFrameBufferImmediate`: 10 transfers), next to 82.8 million renderer kicks. By kind: `CEffect3D` planes and
particles 345,984; `CLocus` trails 183,759; `CEffect2D` sprites about 84,000; the stage render's fans 44,740;
`CTexture::WriteFrameBuffer` 383,334 transfers (every texture of a scene re-sent each step). Details:
[opening.md](opening.md), [feffect2d.md](feffect2d.md).

### The heap's share

The `heap` row of run 2 split by 4 KB page and by the vertical blank each page first appeared at, and matched to
the work areas' pointers read from the running game at those times (`tools/pc_port/mem_peek.py`, see the
spot-checks below):

| Pages (US Free Mode run) | Kicks | First seen | Work area | Builder |
| --- | ---: | --- | --- | --- |
| 0x06d7000-0x06db000 | ~505,000 | vblank ~2,900 | `brbuf` = 0x6d7ab0 at tick 2,950 | the briefing (`Bri_draw`) |
| 0x1e3f000-0x1e42000 | ~298,000 | ~6,290 | `brbuf` = 0x1e3f420 at tick 6,300 (allocated again for the loading screen) | `Bri_main`'s loading screen |
| 0x1bd8000-0x1bf9000, 0x1c12000 | ~400,000 | ~6,090-8,140 | the unit slots (`gDData` = 0x1bd7400 at tick 6,300, 0x21e0 a slot) | `DrawLocus` (weapon trails, inside each slot's `MdlSide`) |
| 0x106e000-0x1074000 | ~238,000 | ~1,290-1,930 | `ssel_buff` = 0x106eb70, `csel_buff` = 0x1071a60 at ticks 1,300-1,950 | `draw_stagesel`, `draw_charsel` |
| 0x0621000-0x0622000 | ~67,000 | ~1,930 | the effect objects (`TopOfEffectObj` = 0x621250 at tick 1,950, 0x6214c0 in battle) | `draw_sheet` and the effect lists |

(Vertical blanks and lockstep ticks are close but not equal; the matches are by address.)

## Families and their notes

| Note | Builders | What |
| --- | --- | --- |
| [hud.md](hud.md) | `GDISP_DrawMorale`/`Player`/`Enemy`, `KCNT_DrawCount`/`Combo`, `TDSP_DrawNum`, `MKNJ_DrawName`, `IMES_DrawInfo`, `EINF_DrawBan`, `SMES_DrawMess`/`Stage`, `DMES_MoveDrawFont`, `STGTL_MoveDraw` | the battle HUD; `069_setprim`'s packet shapes (`GsprmEnv`, sprite, tile, Gouraud) shared by most 2D |
| [kanji_text.md](kanji_text.md) | `KPutsVifTrans`, `KMakeSp`, `KspbufSelect`, `SeatspSelect` | text windows and letters (`kc`) |
| [effects_2d.md](effects_2d.md) | `draw_sheet`, `draw_sheet2D`, `draw_sheet_light`, `draw_List_control`, `setup_set_REG`, `061_eveffect`'s five, `DispShadow`, `DispShadow2` | billboard effects (`Sheet`), the effect lists, shadows |
| [minimap.md](minimap.md) | `draw_minimap` and its `set_minimap_*` | the radar and the full map |
| [fade_screen.md](fade_screen.md) | `fade_set_alpha`, `fade_set_alpha_fixed`, `g_EventSetCinemaScope`, `_EventMeteorAnim` | fades, letterbox, meteor |
| [menus.md](menus.md) | `TITLE_LoadDraw`, `CRYSTAL_*`, `draw_charsel`, `draw_stagesel`, `OptionVifTrans`, `stgclear0..3_draw`, `ending_funccall`, `KLVifTrans`, the glyph packets | screens outside the battle |
| [briefing.md](briefing.md) | `Bri_draw`, `Bri_main`, `Bri_init`, `Bri_set` | the briefing (`brbuf`) |
| [inline_blocks.md](inline_blocks.md) | `DrawItem`, `DrawArrow`, `draw_farscene`, `DrawFireRotateOne4`, `send_myself_vu1` | builders that write into the frame's packet directly (not through `sceVif1PkRef`) |
| [stage_env.md](stage_env.md) | `init_renew_zbuff_env`/`renew_zbuffer_mini` (`Brief_stgenv`), `set_mipmap_off`, `set_alphatest_on2`, `set_draw_ministage_env`, `init_draw_env` | the stage's drawing-state packets |
| [unit_slot.md](unit_slot.md) | `draw_model_vu1`, `disp_unit`, `MKNJ_DrawName`, arrows, bows, the map | the unit display slot `gDData[56]`, five partial views joined |
| [frame_display.md](frame_display.md) | `main_callback`, `set_main_graph`, `SetGraphicMode`, `SetDisplayPosition`, `SetFeedBack`, `StopFeedBack`, `InitFeedBack` | `gDBuff`, the frame's header, the feedback blur |
| [texture_upload.md](texture_upload.md) | `LoadPixel*`, `LoadClut0*`, `LoadTim2*`, `KanjiLoadUV`, `PutKanji`, `FillFB16Extra`, `ClearLine` | `LoadImageEnv`, the texture bank `gulTexData` / `gulClutData` |
| [opening.md](opening.md) | `RunOpening`, `InitGraphics`, `OnHandleVSync`, `CScene00`, `RenderSceneSetup`, `CTexture::WriteFrameBuffer`, `g_FeedBackPCRTC` | `g_gsDBuff`, `g_sprite`, the opening's display lists and texture transfers |
| [feffect2d.md](feffect2d.md) | `CEffect2D::*` | the opening's frame-buffer effects (save, load, defocus, scale, shake) |
| [grayout.md](grayout.md) | `CGrayOut::GrayGetScene`, `GrayOut` | the opening's grey-out |
| [../model_format.md](../model_format.md), [../stage_format.md](../stage_format.md) | models, stage (main's notes) | the native VU1 families' inputs |

## Found on the way (for Step 6)

- **Packets patched after they are queued.** Single-copy packets shared by both frames: `RetDimxReg` and
  `EndOfPacket` (effects: the frame's dither written into a packet the other frame's chain references;
  `EndOfPacket` is referenced once before its write in the same frame), `g_sprite` (opening scene 0: written by the
  main loop and the vertical-blank handler while the list that references it is sent every blank). Retained
  packets: the text printer's letters and seats are referenced from the copy they were last written in, which a
  later frame's change can overwrite while the earlier frame's chain still references it (`kanji_text.md`). Within
  one frame: `draw_farscene` writes the sky colours after reserving the reference.
- **Structures shared between families.** The unit display slot `gDData` (models, names, arrows, bows, attack,
  map: five partial views, one layout: `unit_slot.md`); the briefing's map layout reused by the stage-clear map
  page (`menus.md`); `069_setprim`'s packet shapes and the HUD sprite sheet + palette pattern (`sprt_tex0`,
  `gulClutData[80 + n]`) across all 2D; the effect register packets (`setup_set_REG`) shared by `029_effect` and
  `061_eveffect`; `gDither[frame]` copied into packets by the text printer, the effects and the frame header.
- **Misnamed fields.** `CubePacket.texa` writes TEXFLUSH (0x3f); `FadePacket.prim`/`primReg` write TEST_2;
  `CineData.alpha` writes TEST_2; `MdlUnit.weapon` is the unit's info record (whose +0x26/+0x28 are the weapon's
  kind/type).
- **Hidden means zero area** in the HUD: a slot not to be drawn has its corners at (0, 0) or x1 = x0.
- **Reader edge cases.** `draw_sheet2D` passes `opt1 = 0xffffff` to `sceVif1PkRef` (a VIF NOP on the PS2), so the
  2D reader leaves that reference as a packet; `FadePacket` carries an empty GIF tag (NLOOP 0) between its A+D
  block and its tile.

## Spot-checks against the running game

`tools/pc_port/mem_peek.py` stops the running Linux build (SIGSTOP) when its digest reaches a tick, reads symbols
from `/proc/PID/mem` (addresses from `nm`; `@` follows a pointer), and lets it go on; nothing is written. The run:
the US Free Mode script, ticks 1,300, 1,950, 2,950, 6,300, 7,000, 7,001, 9,000, 11,000, 12,500 (output kept on the
guest only, `/tmp/native-layouts/peek1.txt`; game memory, not committed). What it confirmed:

- **HUD life bar** ([hud.md](hud.md), slot 4 of `GdPlPkt`): at tick 6,300 (battle, life 250 of 250) both frame
  copies hold TEX0 with CBP = 0x8f3 = `gulClutData[99].adr` (0x23cc0) >> 6, i.e. palette 80 + 19, the ">= 60%"
  colour; PRIM 0x356 (SPRITE, textured, blended, UV, context 2); RGBAQ 0x80808080 Q-word 1; UV0 (448, 184) = the
  slot's `GsprmTexInfo` u, v; XYZ0 (1792, 2139) = (`gScreenX` 1728 + x 64, 1940 + 398 / 2); UV1 u = 448 + 250 and
  XYZ1 x = 1728 + 64 + 250: the bar's right edge and texel edge move with `GdPlLifeLenNow`, as the note says.
- **Text printer's environment** ([kanji_text.md](kanji_text.md)): `kc + 0xbe0` (US) holds VIF FLUSH / DIRECT 9 and
  8 A+D writes: TEST_2 0x5000d, DTHE 1, TEX1_2 0x61, ALPHA_2 0x8000000044, PABE 0, TEXA 0x8000008080, FBA_2 0,
  CLAMP_2 5; `kc + 0` (the seats' environment) the same eight.
- **Patched after queueing** ([effects_2d.md](effects_2d.md)): `EndOfPacket`'s DIMX data equals `gDither` of the
  frame being built at every tick read (0x60717160... while frame 1 is built, 0x24353524... while frame 0 is):
  one packet, rewritten every frame. `RetDimxReg` keeps the last value `draw_sheet` gave it.
- **Unit slot** ([unit_slot.md](unit_slot.md)): slot 0 of `gDData` has bone count 0x2a at +0x22, active 1 at +0x26
  in battle, and the +0x2c counter at 0xc6 (198) at ticks 6,300-7,001 (the stage-title wait: it does not advance)
  and 0x708 (1800, `MDL_FRAME_MAX`) at tick 9,000: saturating as read from `draw_model_vu1`.
- **Heap work areas**: the pointers in the table above.

Not spot-checked (only read off the code): the briefing, menus and opening layouts (their packets' raw offsets all
land on fields whose meaning the code itself states: an RGBAQ written with a colour, an XYZ2 with a position), and
the slot meanings of the HUD builders other than the player gauge.

## How a builder records under the PC guard (Step 6, lane native-libs)

On the PS2 a 2D builder writes a packet for the drawing chip (a VIF quadword, a GIF tag, register writes) and
hands it to the frame with `sceVif1PkRef`; until Step 6 the port's 2D reader (render.c's `direct_scan`/`gif_scan`)
read that packet into renderer draws when the frame was played. Under the PC guard the builder now says the same
things as calls of `port/include/dw2_draw2d.h` (implemented in `port/src/draw2d.c` on `dw2_render.h`'s calls), in
the order its packet held them, and no packet is handed on or read:

```c
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2_open(buffer, qwc);            /* r_record_begin + r_object(buffer, qwc): the draws are named by the buffer,
                                        as the reference named them (the widescreen HUD finds its corner by it) */
    d2_tag(0, 0);                    /* a GIF tag's group begins (d2_tag(1, prim) for a tag with PRE) */
    d2_ad(reg, value);               /* an A+D write; d2_ads(pairs, n) for an array of (value, address) pairs */
    d2_tag_end();                    /* the group ends: its draw is made */
    d2_tag(0, 0);
    d2_word(0, prim);                /* a register-list word by its register number: PRIM, RGBAQ (with Q), ST, */
    d2_word(1, rgbaq);               /* UV, XYZ2/XYZF2 (a vertex), TEX0, CLAMP ... (packed quadwords: d2_rgba_packed, */
    d2_word(5, xyz);                 /* d2_st, d2_xyz_packed) */
    d2_tag_end();
    d2_close(pk);                    /* r_record_mark(pk): plays where the reference would have been */
#else
    sceVif1PkRef(pk, buffer, qwc, 0, 0, 0);
#endif
```

- **What is read.** The values the builder computed (its struct's state words, colours, UVs, positions), by field.
  The register numbers come from the builder's code (or from the game's own (value, address) arrays, the format
  its drawing-state data has); the GIF tags' register lists are written out as the calls' order. The VIF codes and
  GIF tags themselves are never read. The packet's other words are still written (the PS2 branch shares the code,
  and the check below compares against them); guarding those writes out is a clean-up after the check is done.
- **Exactly the reader's draws.** The calls make the same `r_draw`/`r_state_word` stream the reader made: a draw
  ends at each `d2_tag`, `d2_tag_end`, `d2_ad` and PRIM, a field of the material not given stays as before, a tag
  sets Q to 1, an A+D word that is no part of a material goes on as a state word. So a builder's conversion is
  pixel-identical by construction when its calls follow its packet word for word.
- **One recording per reference.** Each `sceVif1PkRef` the PS2 makes becomes one `d2_open`/`d2_close` (one
  `r_object` each); consecutive recordings share one mark in the frame (render.c).
- **Shared shapes.** `include/dw2_setprim_rec.h`: `069_setprim`'s packets (`d2s_sprite`, `d2s_tile`, `d2s_gour`,
  `d2s_gourtex`, `d2s_gourtex_strip`, and `d2s_env` for the seven-word environment), from the packet's start; it
  needs no game header, so units that declare `gScreenX` their own way can use it.
- **Recorded when built, not when played.** The reader read a packet when the frame was played (after the game's
  frame); a recording keeps the values of the moment the builder records. The two differ only for a buffer written
  again between its reference and the frame's send: `DW2_D2CHECK=1` finds those (below).
- **The check (`DW2_D2CHECK=1`, while the builders were rewritten; deleted by lane native-lists once the opening's
  builders were done: `DW2_SENDHASH` compares two builds' commands instead, render.md).** At every `d2_close` the builder's own packet
  (the `d2_open` buffer) is read as the reader read it and the two call streams are compared (a hash of every draw
  and state word); a difference is logged once per buffer ("d2 check: ..."), and the log counts the comparisons.
  As main_callback sends a frame, every buffer recorded since the last send is read again and compared with what it
  held when recorded. A family is done when its Free Mode and soak runs log no difference and the A/B against the
  baseline is 30 of 30 frames and every tick equal.
- **Files.** The PC branch is `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1`; a unit that needs the header
  includes `dw2_draw2d.h` (or `dw2_setprim_rec.h`) under the same guard; verify5 on every edited unit (it takes
  seconds). Units with CRLF line ends stay CRLF.
- **Blocks written into the frame's packet** (a DIRECT block a builder wrote with `sceVif1PkOpenDirectCode`/
  `AddDirectDataN`, or copied in with `AddDataN`): `d2_open_inline()` instead of `d2_open` (no object is named: the
  list played such a block under whatever the frame drew before), then the same calls and `d2_close(pk)`.
- **The GIF channel's packet** (gPacket): `d2_close_gif(pk)`.
- **Data the port's natives read when the frame is played** (the stage's set-ups and batches, `init_env_packet`,
  the particles' and arrows' jobs): the room is reserved in the frame's packet with `d2_reserve(pk, words)` (the
  library's arithmetic), and the natives' own calls (`dw2_native_ref`, `dw2_native_gs`, ...) announce them, as
  before. A fallback that sent such a block to VU1 when the natives declined it is dropped: there is no VU1.
- **The frame's packets** are begun and ended with `d2_packet_init`/`d2_packet_reset`/`d2_packet_end` and sent with
  render.c's `r_send(chan, list)` (0 VIF1, 1 GIF); a DMA channel handle the game only sets bits in is `d2_channel`.
- **Which copy is linked**: the ledger picks, per region, a `src/game_c` unit or a legacy slot for a function (for
  example `fade_set_alpha` is legacy A292's `global.c`; `draw_stagesel` is legacy E135 in JP/US/EU and game_c in
  FR/DE): convert every copy, and judge "no call left" by `nm -u` of the built objects, not by the sources.

### The opening's display lists (lane native-lists)

The opening's builders wrote DMA records into a display list (a cnt record with its DIRECT block, or a ref to a block
kept elsewhere). Under the PC guard:

```c
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2_list_begin();
    d2_direct();                     /* a block the list held itself (cnt): recorded now */
    d2_tag(1, prim); d2_p_rgba(r, g, b, a); d2_p_uv(u, v); d2_p_xyzf(x, y, z, f); d2_tag_end();
    d2_ref(block, qwc);              /* a block the list referenced (ref): named by its address */
    d2_late(BlockLate, block);       /* ... said by BlockLate(block) when the list is played, as the DMA read it */
    d2_list_end(p);                  /* at the place the list was written up to; p is returned unchanged */
    return p;
#else
    ... the PS2's records ...
#endif
```

`d2_list_ads(p, pairs, n)` is the common case of a block of n drawing-state words; `d2_image(texels, qwc)` a
transfer's texels (read when played). Referenced blocks the game may change before the list is played (a texture's
register block and transfer set-up, the sprites) are said late; blocks in the list itself and constant ones (the
PacketUtils environments) when built.
