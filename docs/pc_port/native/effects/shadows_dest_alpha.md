# The opening's shadows: destination alpha

Found by this lane's census (the plan's table says only "the opening ... is built on destination alpha"). Units
`082_BaseScene` (`CBaseScene::RenderShadow`), legacy C198 (`SetupShadow`, the packet `_2PU$g_setupShadow`), the
C++ scenes' Shadow engine (one of the five native engines, Step 1), `CShadowObj::RenderShadow` of the leaders,
soldiers and horses.

## What the player sees

In every opening scene with characters, each officer, soldier and horse has a dark flat shadow on the ground, cast
from the scene's light (`sceVu0DropShadowMatrix`, parallel or point light); where shadows overlap the ground is
darkened once, not twice.

## What the code does

`RenderShadow` (placed by `RenderScene` after the stage, before the characters: chunk 1 of
[effect2d.md](effect2d.md) comes just before it) starts the Shadow engine with the light's shadow colour (alpha =
|colour| / sqrt 3, halved), sends `SetupShadow` (4 quadwords of drawing state) and has each visible character draw
itself squashed onto the ground plane. The drawing state, as the census sees it on the shadow's strips:

- PRIM: triangle strip, flat, untextured, blended (ALPHA 0x44: (Cs - Cd) x As / 128 + Cd);
- TEST 0x0c00d: alpha test GREATER 0 (a shadow pixel with alpha 0 is not drawn), **destination alpha test on,
  DATM 1: the pixel is drawn only where the frame buffer's alpha has its top bit set**, no depth test;
- FRAME: the 32-bit opening buffer, no write mask: the shadow's own alpha (below 0x80) is written.

The ground (stage, floor) is drawn opaque with alpha 0x80, so its pixels carry the top bit. The first shadow
triangle over a pixel darkens it and writes an alpha below 0x80; any later shadow triangle over the same pixel
fails the destination alpha test. So overlapping shadows darken once, and shadows fall only on pixels last drawn with
an alpha of 0x80 or more (never on an earlier shadow).

GS features relied on: destination alpha stored in a 32-bit frame buffer and tested per pixel (DATE/DATM), the
frame's alpha written by blended draws.

## How the port does it today

`gs_gpu.h` `g_state_build` passes the TEST word into the GPU state; the host's pipeline (`vk.c`, `gs.frag`
`F_DATE`) keeps the GS's destination alpha in the target's alpha and tests its top bit, and the alpha a draw writes
is the GS's (`gs.frag`: alpha as min(A, 0x80) / 0x80, so the top bit is "A >= 0x80"). The pictures match the packet
path, as the Step 1 checks showed (the engines' output goes through the same GPU state).

## Seen running

US attract opening: about 5.1 million shadow kicks into each of the two frame buffers in the first 2,000 steps,
at least 24.6 million over the whole opening (test 0x0c00d, ALPHA 0x44, TRISTRIP flat untextured, the 32-bit
buffers 0 and 0x8c0); [README.md](README.md#measurements). Nothing else in the opening or in Free Mode uses the
destination alpha test, a blend by destination alpha, or FBA.

## Replacement with the renderer

Not a screen copy: a material state. The renderer's material already carries it (`dw2_render.h`
`R_SET_TESTS`: `dtest_on`, `dtest_one`; `R_SET_BLEND`), so when the Shadow engine writes `r_draw` itself (Step 6)
it sets those fields. The only requirement on the renderer is that the scene target keeps a destination alpha with
the GS's meaning (a 0..0x80 value whose top bit is tested, written by every draw that does not mask it) through the
opening, which today's targets do. A native renderer that used a stencil bit instead would have to set it exactly
where the GS writes an alpha >= 0x80 and clear it where it writes less.

Work: none for Step 5 beyond keeping the target's alpha; Step 6 for the engine's draws.
