# Fades, flashes, the letterbox and the loading picture

Native plan Step 5.2, the "Fades" row. Units `015_fade` (`fade_set_alpha`, `fade_set_alpha_fixed`), `059_evefunc`
(`g_EventSetCinemaScope`, `_EventMeteorAnim`), `081_title` (`TITLE_FadeDraw`), `098_feffect` (`SetFade`,
`SetFlash`, the fade and flash of `AddChunkFrameBuffSpr`, `AddMaskSpr`), `101_Scene00` (`OnHandleVSync`,
`CScene00::Update`, the loading picture). Layouts: [../layouts/fade_screen.md](../layouts/fade_screen.md),
[../layouts/opening.md](../layouts/opening.md), [../layouts/menus.md](../layouts/menus.md).

These are listed because the plan's table has them; **none of them reads the picture as a texture**. They blend
with the frame buffer's colour (Cd) in the ordinary way, which every renderer does, so they need no copy, no
offscreen target and no post pass.

## What the player sees, and how each is drawn

| Effect | Where | Draw | Blend (ALPHA) and tests |
| --- | --- | --- | --- |
| Fade to black / white (`fade_set_alpha`) | between screens, battles | one untextured SPRITE over the whole screen, colour 0x80 grey, alpha from `fade_data` | additive (mode 1: Cs x As + Cd) for white, subtractive (mode 3: Cd - Cs x As) for black; depth GEQUAL, no alpha test |
| Darkening under the pause and event menus (`fade_set_alpha_fixed`) | pause, event menus | the same sprite, alpha 48 | subtractive; alpha test NEVER with FB_ONLY (colour written, depth not) |
| Letterbox (`g_EventSetCinemaScope`) | events | two black SPRITEs sliding in to 32 lines (skipped by the PC's "no black bars" option) | none (opaque), z nearest |
| Meteor (`_EventMeteorAnim`) | an event | a grey quad | as the effect's packet |
| Title veil (`TITLE_FadeDraw`) | title | a grey tile over the title picture | blended (0x44) |
| Opening flash (`m_Flash`, chunk 3) | scenes 03, 07 | texture 4 of the scene as a full sprite | additive (0x48) |
| Opening fade (`m_nFade`, chunk 3) | scene 10, scene ends | untextured full sprite: white, black or grey by `m_nFadeType` | 0x44 with the alpha given; TEST 0x6004b (depth GREATER, alpha GEQUAL 4) |
| Opening masks (`AddMaskSpr`) | every chunk | two black SPRITEs above and below the picture | none |
| Loading picture fade (scene 00, `g_sprite`) | before the opening | the loading picture as one textured quad; its vertex colour stepped by `g_nFadeStep` per vertical blank, by both the main loop and the vertical-blank handler | none (modulate by the vertex colour) |

## How the port does it today

As any draw: through the 2D reader (`render_pk.c`, `DW2_NATIVE=2d`) into `r_draw`, or as opening packets; the
blend is the GS's equation in the host's blend state (`dw2_render.h` `R_SET_BLEND`: (A - B) x C / 128 + D). The
wide picture (`gs_gpu.h` `g_emit`): a flat untextured draw spanning the 640 is widened to the whole window
(fades, the bars), except a blended one over a 4:3 background's black bars.

## Seen running

Counted by the layouts lane (`fade_buff` 952 kicks, `_sCineData` 724, `TitleFadePkt` 472 in the Free Mode run;
the opening's untextured sprites 54,656 + 2,858). No frame-buffer read among them in this lane's tables (`fx3`,
`fx8`).

## Replacement with the renderer

Step 4/6 work, not Step 5: each is an `r_draw` of one or two rectangles with the material above (already so with
`DW2_NATIVE=2d`). Under Step 6 the game functions write the rectangle and colour instead of a packet. The loading
picture's brightness: one value advanced by both its writers, read when the quad is drawn
([../layouts/opening.md](../layouts/opening.md)).

Work: none for Step 5.
