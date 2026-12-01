# Full-screen fades, the event letterbox and the meteor

Native plan Step 5 table ("Fades: already `r_sprite` with `FULL_WIDTH` after Step 4") and Step 6. Units `015_fade`
(`init_fade`, `fade_start`, `fade_proc`, `fade_set_time`, `fade_set_alpha`, `fade_set_alpha_fixed`), `059_evefunc`
(`g_EventSetCinemaScope`, `_EventMeteorAnim`); header `include/015_fade.h`, `include/059_evefunc.h`.

What the player sees: the screen fading to black or white between scenes, the picture darkened under the pause
and event menus, the black bars sliding in at the top and bottom when an event starts, a streak of light (the
meteor) in an event.

## `FadePacket` (`fade_buff[2]`, `fade_buff_NoPri[2]`; 176 bytes = 11 qw)

| Offset | Field | Content |
| --- | --- | --- |
| 0x00 | `dma[4]` | VIF FLUSH, 0, 0, DIRECT 10 |
| 0x10 | `tag` | GIF tag: 5 loops, EOP, one register A+D |
| 0x20 | `prim`, `primReg` | named so in the code, but the write is TEST_2 (0x48): `fade_buff`: `0x5000e` (`GS_TEST_DEPTH_GEQUAL | GS_TEST_ATST_NE`: ATST 7 but ATE **off**, bit 0 clear): no alpha test, depth GEQUAL| GS_TEST_ATST_NE` = ZTE + ZTST GEQUAL + ATST 7 with ATE **off** (bit 0 clear): no alpha test, depth GEQUAL; `fade_buff_NoPri`: depth GEQUAL, alpha test on, NEVER, FB_ONLY (colour only, no depth write) |
| 0x30 | `alpha[0..7]` | `SetAlphaEnv` (`005_texture`): ALPHA_2, PABE 0, TEXA, FBA_2 0 |
| 0x70 | `alpha[8..9]` | zero: after the 5 A+D loops the GS reads this quadword as a GIF tag with NLOOP 0 (nothing): a reader must accept an empty tag |
| 0x80 | `tile` (`FadeTile`) | GIF tag (`init_tile_tag`: SPRITE, untextured), PRIM, RGBAQ, XYZ2 (0x6c00, `FADE_TILE_Y0`, 65535), XYZ2 (0x9400, `FADE_TILE_Y1`, 65535) |

The tile covers the whole screen: x 1728..2368 (640 pixels), y 1940..2156 (US/JP: `gResV` is 216, the
lines of one field) or 1920..2176 (EU, 256 lines), z the nearest.

`fade_data[4]`: [0] frames left, [1] total frames, [2] direction (0: alpha rises, fade out; 1: falls), [3] blend
mode (non-zero: `SetAlphaEnv` mode 1, additive: a fade to white; zero: mode 3, subtractive: a fade to black).

- `fade_set_alpha(pk, frame)`: alpha = progress x 255 (or 255 minus it), RGBAQ = (0x80, 0x80, 0x80, alpha, Q 1);
  references `fade_buff[frame]`. Intent: "add (or subtract) 0x80 x alpha / 128 to every pixel's colour": at alpha 255 that is
  about 0xff, so the picture saturates to white (additive) or black (subtractive).
- `fade_set_alpha_fixed(pk, frame, alpha)`: `fade_buff_NoPri[frame]`, always subtractive, alpha given (48 when
  `gGameMode & 0x1400`): "darken the picture a little" under the pause and event menus.

## `g_EventSetCinemaScope(pk, frame)`: the letterbox

`_sCineData[2]` (`CineData`): VIF qw, GIF tag, TEST_2 (named `alpha`/`alpha_reg` in the code: the comment says TEST),
two `CineTile`s (GIF tag, PRIM, RGBAQ black, XYZ2 x 2). `_sCineMger`: active, count, mode (frames left of the
slide), step (its length). Per frame the upper bar's bottom edge and the lower bar's top edge move by `mode x 32 /
step` lines (in 1/16 pixel) toward (active) or away from (inactive) the screen's middle; z 0xffff. Intent: "two
black bars, 32 lines high when in, sliding". (The PC build's NO BLACK BARS modification skips the reference.)

## `_EventMeteorAnim`: the meteor

`_sMeteorData[2]` (13 qw per frame), `_sMeteorMger` (angle, speed, count): a streak whose colour is a grey level
(`meteor_rgbaq`: R = G = B = level, alpha 0x80, Q 1) rotating 0.1396 rad per frame and speeding up by 4. Referenced
into the scratch frame's packet.

## Step 6

A fade is one full-screen rectangle with blend (A, B, C, D) = (Cs, 0, As, Cd) additive or (0, Cs, As, Cd)
subtractive, colour 0x80 grey, alpha from `fade_data`; the letterbox two black rectangles; the meteor a quad.
`FULL_WIDTH` in widescreen (the fades and the bars must cover the whole window; the widescreen rules say 4:3
backgrounds get black bars, but a fade is not a background).

## Checked

- Field offsets: `FadePacket` from `include/015_fade.h` (16 + 16 + 16 + 80 + 48 = 176 = 11 qw, the size
  `sceVif1PkRef` sends); `init_fade` writes exactly these (and nothing at `alpha[8..9]`, zero from the data).
- TEST words: `init_fade`'s enums (`GS_TEST_DEPTH_GEQUAL = (1 << 16) | (2 << 17)`, `GS_TEST_ATST_NE = 7 << 1`,
  `GS_TEST_ALPHA_FB_ONLY = (1 << 12) | 1`).
