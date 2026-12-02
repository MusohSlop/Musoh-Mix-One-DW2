# Stage drawing-state packets: `Brief_stgenv` and the `Stage_Giftag_trans` builders

Native plan Step 2 (the programs, done: [../stage_format.md](../stage_format.md)) and Step 6 (the callers). Unit
`020_stage` (`init_renew_zbuff_env`, `renew_zbuffer_mini`, `set_mipmap_off`, `set_alphatest_on2`,
`set_draw_ministage_env`, `init_draw_env`; `set_alphatest_on`, `draw_stage_by_link_object(_main)`,
`draw_stage_transparent` still in the legacy slots), called by the battle stage, the briefing (`Bri_draw`) and the
stage-clear map (`stgclear0_draw`).

What the player sees: nothing by itself; these set the drawing state between the stage's own batches (texture
filtering, alpha test, depth test) and, for the briefing's and stage-clear's small 3D map, reset the depth buffer
before the map is drawn over the 2D background.

## `Brief_stgenv` (`020_stage/_data.c`, `u_int[24]`, 6 quadwords): "reset depth to far, colour untouched"

Filled once by `init_renew_zbuff_env` (from `load_briefing_stage`), referenced (not copied) by a DMA REF tag
(`0x30000006`, address `Brief_stgenv`) that `draw_briefing_stage` (legacy slot A123) puts into the frame's VIF1
chain **after the map's batches**: the map is drawn, then the depth is reset, then the markers
(`draw_briefing_object`) are drawn over the map, depth-tested only against each other. (`renew_zbuffer_mini` writes
the same tag but has no caller in the US program: `objdump` of the Linux build finds only `draw_briefing_stage` and
`init_renew_zbuff_env` referring to `Brief_stgenv`.) `draw_briefing_stage` also writes into its 76-quadword
environment after the batches are referenced (MSCAL 0x380 at +288, the light matrix at +96, the colours at +224,
the alpha 128.0 at +144): in the same frame, before the DMA reads it.

| qw | Content | Meaning |
| --- | --- | --- |
| 0 | VIF FLUSH (`0x11000000`), NOP, NOP, DIRECT 5 (`0x50000005`) | wait for the VU, then 5 quadwords to the GS |
| 1 | GIF tag `0x1000000000000001`, regs 14 | 1 loop, A+D |
| 2 | TEST_2 (72 = 0x48) = `0x32001` | alpha test on, NEVER, fail = ZB_ONLY (write depth only); depth test on, ALWAYS |
| 3 | GIF tag from `init_tile_tag(..., 1)` (`TL_TAG`): PRIM = SPRITE, untextured, regs RGBAQ XYZ2 XYZ2 | |
| 4 | RGBAQ (from the tag init), XYZ2 0: `gScreenX*16, gScreenY*16, z 1` | top left of the screen |
| 5 | XYZ2 1: `(gScreenX+gResH)*16, (gScreenY+gResV)*16, z 1` | bottom right |

Intent: "set the depth of the whole screen to 1 (the farthest) without touching the picture". Step 6: a depth
clear of the full drawing area (`r_clear_depth`, or a rectangle draw with colour writes off and depth ALWAYS).
`gScreenX/Y`, `gResH/V` are read when the packet is built, at the briefing's load: a resolution change after that
would leave it stale (none happens in the game).

## The `Stage_Giftag_trans` builders: "set these GS registers, in order with the geometry"

Each reserves room in the frame's VIF1 packet (`sceVif1PkReserve`) and writes, as quadwords (`StageQword`: `d[2]`
u64 / `w[4]` u32 / `q`):

| qw | Content |
| --- | --- |
| 0 | DMA CNT tag `0x1000000n` (n = the quadwords after it), VIF NOP, NOP |
| 0 .w | VIF UNPACK V4-32 to TOPS+0 (`0x6c0m8000`, m = 2 or 3 quadwords) |
| 1 | GIF tag `0x100000000000800k`, regs 14: k A+D writes, EOP |
| 2..k+1 | the A+D writes (data, register) |
| last | VIF MSCAL `0x14000408` (`Stage_Giftag_trans`, VU1 0x2040: copies the quadwords to the output and kicks them), NOP, NOP, NOP |

| Builder | Writes | Intent |
| --- | --- | --- |
| `set_mipmap_off` | TEX1_2 (21) = 96 (MMAG = MMIN = linear, LCM 0, MXL 0), TEXA (59) = 128 (TA0 = 0x80, AEM 0) | "bilinear filtering, no mipmaps; RGB textures count as alpha 0x80" |
| `set_alphatest_on2` | ALPHA_2 (67) = 0, FOGCOL (61) = 0; returns a pointer to the ALPHA_2 quadword for the caller to fill | "blend with this equation (the caller's), fog colour black" |
| `set_draw_ministage_env(pk, ztest)` | TEST_2 (72) = `0x5000f` when `ztest`, else `0x5100f` (fields below) | "draw only where the texel has alpha, depth GEQUAL"; without `ztest` transparent texels still write colour |
| `init_draw_env(pk, matrix, light, flags)` | reserves 76 quadwords, `init_env_packet` writes the matrices and the MSCAL of the stage program (see stage_format.md) | "draw what follows with this world matrix and these lights" |

TEST word, field by field (GS manual): bit 0 ATE, bits 1-3 ATST, bits 4-11 AREF, bits 12-13 AFAIL, bit 14 DATE,
bit 15 DATM, bit 16 ZTE, bits 17-18 ZTST. `0x5000f`: ATE 1, ATST 7 (NOTEQUAL), AREF 0, AFAIL 0 (KEEP), ZTE 1,
ZTST 2 (GEQUAL): "draw where alpha is not 0 and the depth is nearer or equal". `0x5100f`: the same with AFAIL 1
(FB_ONLY): a pixel whose alpha is 0 still writes colour but not depth. `set_draw_ministage_env(pk, 1)` (both
callers pass 1) uses the first.

## Who else uses them

- `Bri_draw` (briefing): `set_stage_draw_env`, the 2D background, `draw_briefing_stage`, then
  `set_draw_ministage_env(packet, 1)` before the generals' and objects' models (`draw_briefing_object`).
- `stgclear0_draw` (stage clear, the map page): the same pair.
- The battle stage: `set_mipmap_off`, `set_alphatest_on/on2` around the transparent and object passes.

## Step 6

Each becomes the material fields it sets (`r_material`: sampler, texture_alpha, blend, atest, ztest), applied to
the stage draws that follow in the same frame; the packet and its MSCAL go. `Brief_stgenv` becomes a depth clear.

## Checked

- Register numbers and bit fields: the GS manual's (TEST 0x47/0x48, ALPHA 0x42/0x43, TEX1 0x14/0x15, TEXA 0x3b,
  FOGCOL 0x3d). The quadword shapes are read from the code (all literal). `Stage_Giftag_trans`'s behaviour:
  docs/pc_port/vu1_programs.md item 2 and `port/src/native_stage.c` (`case 0x2040`).
- Brief_stgenv's traffic in the census: [index.md](index.md).
