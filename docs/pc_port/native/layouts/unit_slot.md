# The unit display slot (`gDData[56]`, 0x21e0 bytes each): shared by models, names, arrows, the map

Not a packet builder of its own, but the structure most of the battle's builders read by raw offset, under five
different names: `MdlUnit` (`include/008_mdlview.h`, models), `MknjChar` (`MKNJ_DrawName`, name plates),
`BowUnit` (`include/022_object.h`), `ArrowUnit` (`include/041_arrow.h`), `DData` (`include/028_attack.h`), and
`draw_model_vu1`'s `M2C_FIELD(arg0, ...)` (the most raw-offset accesses of any builder: 32). Slots 0-27 are units
(officers and soldiers drawn in full), 28-55 their horses. `disp_unit` draws every active slot.

The views agree on the offsets; their names differ. Joined:

| Offset | Type | Meaning | Names in the views | Read by (drawing) |
| --- | --- | --- | --- | --- |
| 0x00 | u64 | hit mask | `DData.hitmask` | attack |
| 0x08 | pointer | the unit's **info record** (the character/general record): side +0x15, kind/rank +0x17 (0 = an officer whose item glow shows), name/icons (+0x0c, +0x10 in `MknjCharInfo`), colour +0x15, kind +0x25, weapon kind +0x26 and type +0x28, item timers +0x240 (attack), +0x244 (defence), +0x248 (musou) | `info`, `weapon` (`MdlUnit` calls it `MdlWeapon`: it is the same record, whose +0x26/+0x28 hold the weapon's kind and type) | `draw_model_vu1` (item glow), `MKNJ_DrawName`, `disp_unit` (weapon), minimap |
| 0x0c | pointer | the unit's bone frames: `matrix[2]` at +0x1280 (per draw buffer, local to world) | `frames`, `parts`, `coordinates` | `draw_model_vu1` (the bone matrices it uploads), `MKNJ_DrawName` (the head's position) |
| 0x18 | pointer | the **actor** (motion state): state word pointer +0x24, motion number +0x3c, position +0x150, fade-out flag +0x191 (u8; cleared after 30 frames), item flags +0x198 (u16: 4 attack, 8 defence, 0x10 musou glow), +0x1c0 (float; > 0: a hit flash), aim +0x1d0 | `motion`, `actor` | `draw_model_vu1`, `disp_unit`, arrows, bows |
| 0x1c | pointer | the model's packet header (`MdlPacketHeader`: the TEX0 tag, the count and list of the model's batch references) | - | `draw_model_vu1` |
| 0x22 | s16 | bone count (the upload is bones x 4 + 9 quadwords) | - | `draw_model_vu1` |
| 0x26 | s8 | active | `active` | everyone |
| 0x2c | s16 / u16 | frames since the slot became active, saturating at `MDL_FRAME_MAX` (1800; 1500 at 50 Hz) | `mode` (`DData`), `timer` (`MknjChar`), the fade counter (`draw_model_vu1`) | `draw_model_vu1`: fade in over the first 30 frames (alpha = n x 128 / 30 in qw 13 .w); `MKNJ_DrawName`: the name shows for the first 180 frames |
| 0x3b0 | `MdlSide[2]` (0xec0 each) | per hand: the weapon trail (locus) and the weapon model (+0xeb4), event (+0xebc) | `side` | `disp_unit` (`draw_weapon`), the trail (locus) |
| 0x2130 | float[4][4]? | the light scale/position block passed to `set_stage_light` (`arg0 + 0x2130`) | - | `draw_model_vu1` |
| 0x21d4 | s16 | palette block (x 64 added to the model's palette address: the side's colours) | - | `draw_model_vu1` |
| 0x21d8 | s32 | item glow on (non-zero: the glow's ambient is mixed in) | - | `draw_model_vu1` |
| 0x21dc | u32 | stage light flags (`set_stage_light`) | - | `draw_model_vu1` |

`draw_model_vu1` also takes, as `arg0`, a slot-shaped block inside the option screen's work area
(`ocp + 0x36b90`: the model shown on the option and item-result screens), so a rewrite must keep the slot's shape
for that caller too, or give it its own.

## Step 6

`draw_model_vu1`'s packet (see [../model_format.md](../model_format.md)) is already computed natively; Step 6
replaces the packet with the renderer's draw of the model with: bone matrices from `+0x0c` frames' `matrix[frame]`,
TEX0 from the header at `+0x1c` with the palette block `+0x21d4`, the light matrices from `SetLightWithLocal` and the
ambient (item glow from `+0x08`'s timers and `+0x18`'s flags), the alpha from `+0x2c` (fade in) or `+0x18`'s fade
flag. One named struct for the slot (this table) should replace the five partial views first; it changes no PS2
byte (the views are padding-only).

## Checked

- Every row is read off the code that uses it (the five headers and `draw_model_vu1`, `disp_unit`,
  `MKNJ_DrawName`); the views agree on every shared offset (0x08, 0x0c, 0x18, 0x26, 0x2c); the meaning of 0x2c is
  the same in all three readers (a frame counter from activation: `draw_model_vu1` increments it and stops at
  `MDL_FRAME_MAX`, `MKNJ_DrawName` compares it with 180).
- The 0x08 record: `MdlWeapon`'s +0x26/+0x28 and `MknjCharInfo`'s +0x25 sit in one record with the side (+0x15) and
  kind (+0x17) of `BowUnitInfo`/`ArrowUnitInfo`; that it is the general's record (the same one `maindata + 0x3e30`
  points to for the player) is a reading of the names, not measured.
