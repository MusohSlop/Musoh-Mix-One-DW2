# The battle map (minimap and the full map)

Native plan Step 4 / Step 6. Unit `017_minimap` (`init_minimap`, `draw_minimap`, `set_minimap_unit`,
`set_minimap_unit_map`, `set_minimap_unit_unit`, `set_minimap_unit_compass`, `set_minimap_group_map`,
`set_minimap_group_unit`, `set_minimap_group_focus`, `move_minimap_group_focus`, `set_situation_minimap`,
`set_u_info`); header `include/017_minimap.h`.

What the player sees: the round radar in the corner (the field around the player, officers and soldiers as dots,
the player as an arrow, a compass), and, when the map is opened (`mm_data.toggle` / `enabled`, the SELECT map),
the whole field with every unit group, the leaders and the focus markers.

## State

`mm_data` (`MiniMapData`): `enabled`, `visible`, `size` (index into `mini_map_data[][4]`: scale x, scale y,
offset x, offset y of the full map), `alpha`, `toggle`, `buffer`, `force` (draw even in an event), `xy[8][2]`.

## Packet buffers (every one in two frame copies)

| Buffer | Size | Holds | Intent |
| --- | --- | --- | --- |
| `m_a_env_on[2][160]` | 10 qw | VIF qw + GIF tag + A+D writes: the map's drawing state (alpha blend on, test, clamp) | "draw the map translucent" |
| `map_buff[2]` (`MapBuffer`: 32-byte header + `MapSprite[256]`) | 1794 qw | the full map: 256 textured quads (TEX0, then 4 x (RGBAQ, UV, XYZ2)), the field's tiles | "the field picture, 16 x 16 tiles, at the map's place and scale" |
| `map_u_buff[2][3104]`, `map_u_buff4[2][3616]` | 194, 226 qw | the radar: the tiles around the player, rotated with the camera (`set_minimap_unit_map`) | "the field around the player, turned so that up is the camera's forward" |
| `unit_buff[324]`, `player_buff_child[8]` (`UnitBuff`: `packet[192]` = 2 frames x 96 bytes (6 qw), unit pointer, visible, timer, distance) | 6 qw each | a dot per unit: `MarkerPacket` (32-byte header (VIF qw + GIF tag), TEX0, PRIM, RGBAQ, UV0, XYZ0, UV1, XYZ1: a sprite) | "a coloured dot at the unit's place on the radar" |
| `player_buff` (`PlayerBuff`: `packet[384]` = 2 packets x 2 frames) | 2 x 6 qw | the player's arrow (`ArrowPacket`: header, PRIM triangle, 3 x (RGBAQ, XYZ2)) and its outline | "an arrow at the centre pointing the player's way" |
| `group_buff[2][255]` (`GroupBuff`: `packet[192]`, info, timer, visible) | 6 qw | full map: a marker per unit group of each side; `[side][0]` the side's leader, drawn last | "a group marker at its place" |
| `pgroup_buff` (`PlayerGroup`: `packet[384]`) | 2 x 6 qw | full map: the player's group | |
| `focus_buff[2][8][3]` (`FocusBuff`: `packet[192]`, active, x, z, timer) | 6 qw | full map: blinking focus markers (objectives, events) | |
| `compass[2]` (`CompassPacket`: 32-byte header, `CompassGif`: GIF tag + 4 `MiniVertex`) | 9 qw | the compass needle/ring, rotated by the camera | |

Positions: unit world x, z (`MiniUnitInfo` at the unit group record: side +0x15, rank +0x17, angle +0x98, x
+0x1a0, z +0x1a8) times `step` plus `origin` (full map: `mini_map_data[size]` scaled by 1/16, origin 1728 +
offset, `MM_Y0` + offset), or through a matrix of the camera's rotation (radar). Units hidden by walls are skipped
(`field_wall_data[row*2+1][col*2+1] & 4`, `MiniUnit` row/col at +8/+9, dead at +0x1c).

## Order (`draw_minimap`)

`m_a_env_on[frame]`; full map: `map_buff[frame]` then every visible group of both sides (from index 1), then the
two leaders, the player's group (two packets), the focus markers; radar: `map_u_buff`, `map_u_buff4`, every
visible live unit not behind a wall, the eight members of the player's group, the player's arrow (two packets);
then the compass. Nothing is drawn when an event runs (`(gGameMode & 0x12) == 2`) unless `force`.

## Packets patched after they are queued

None: each marker's packet field holds both frames' copies (`packet + frame * 96`), and the builders write the
copy of the frame being built.

## Step 6

Two draws per mode: the map picture (256 or ~30 textured quads from the field's tile texture) and the markers
(a sprite or a triangle each, coloured by side and rank). The `UnitBuff`/`GroupBuff` arrays keep their non-packet
fields (unit, visible, timer, distance) and lose the 192-byte packet. The unit and group records it reads
(`MiniUnit`, `MiniUnitInfo`) belong to the unit family; the offsets above should become that family's names.

## Checked

- Sizes: each `sceVif1PkRef` size matches its buffer (10 qw = 160 bytes; 1794 qw = 32 + 256 x 112 bytes; 6 qw =
  96 bytes per frame of a 192-byte field; 9 qw = 32 + 16 + 4 x 24 bytes).
- Meaning of the two modes: `draw_minimap`'s branch on `toggle || enabled`; the radar's rotation:
  `set_minimap_unit_compass` / `GetViewRotStability`.
