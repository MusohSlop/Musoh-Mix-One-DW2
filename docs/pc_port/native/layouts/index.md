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

HEAPSPLIT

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

SPOTCHECK
