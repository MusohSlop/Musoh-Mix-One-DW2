# DW2 cheat inventory for the PC port

Source: Daniel's PCSX2 cheat file `Documents\PCSX2\cheats\SLUS-20079_5B6053E9 DW2.pnach`
("DW2 Pnach Version 1.0", mostly by Michael of the Musou Warriors Discord, plus older
Code Master / StalkerX / Ryan Toluchanian, InterAct and Codejunkies codes). 474 entries,
2,117 patch lines. Region: **US (SLUS_200.79)**.

Machine-readable version: [cheat_inventory.json](cheat_inventory.json) (every patch line, decoded,
with function, original and new instruction). Regenerate with
`python tools/pc_port/cheat_inventory.py <out.json>` then
`python tools/pc_port/cheat_inventory_md.py <out.json> <parts.json>`.

## Does the file fit our US ELF?

Yes. The CRC in the name (5B6053E9) is the ELF on Daniel's emulator disc
(`F:\Emulators\PS2\roms\Dynasty Warriors 2 (USA) (Track 1).bin`, a 2048-byte-sector rebuild).
Our decomp ELF `inputs/extracted/SLUS_200.79` is 5B665C0B. The two ELFs are the same size and
differ only in 563 bytes of `.data` at 0x36d584-0x36df05, which is the disc file table (LBA/size
pairs, because the rebuilt image moved files). All `.text` is identical, so every code address
below is valid for the decomp and was checked against the original instruction at that address.

## How to read the tables

* **Kind**: `code` = rewrites instructions (in the port this becomes an `if (cheat_x)` in the
  named function); `data` = changes an initialised global; `heap` = pokes a runtime address
  (stage-specific unit structs, only valid for one stage layout); `cond` = uses an AR
  conditional (the code toggles itself at runtime); `copy` = AR memcpy code; `master` = AR
  hook code, nothing to port.
* **Where**: the US function that owns the patched instruction (from
  `config/regions/us/functions.csv`), or for data the functions that load that address
  (lui/gp xref scan of the US ELF; `+N` struct-field offsets were matched up to 0x40 below).
  Data globals are still anonymous in the decomp, so they are given by address.
* **Change**: final instruction after all byte writes of that entry are combined.
  Byte-wise writes (the NPC and old AR codes) are folded into whole words.

## Summary

| Category | Entries | Notes |
|---|---|---|
| Visuals | 11 | Widescreen/FOV, draw distance, HUD, interlace, black bars |
| Gameplay/QoL | 25 | Turnlock, item timers, skip with X, minimap officers, juggle, events |
| Difficulty | 15 | AI level (`set_to_unit_group`, `battle_algo_*`), scaling (`default_data_revision`) |
| CPU Features | 9 | Player gets CPU-only behaviour (AI walk, CPU guards, CPU stats) |
| Play as Non-Playable Characters | 227 | 1 enable + 226 character IDs, one pattern |
| Bodyguard Customizer | 66 | model ID (39) and motion/weapon ID (24) + color fix + 2 headers |
| Weather Changer | 8 | one instruction, value 0-7 |
| Allied Forces Codes | 16 | per-stage heap infinite health/musou for the allied side |
| Miscellaneous Codes | 18 | old Ryan Toluchanian codes |
| Legacy (no category) | 76 | old AR codes; many duplicates of other entries; 48 are per-stage heap pokes |
| Credits and Info | 3 | text only |

About 150 distinct effects once duplicates and per-stage variants are merged. Nearly every
code patches **code**, not data; the data patches are: max units rendered, Name/Life always on,
KO steal, skip-with-X pointer, idle timer, CPU inventory table, He Jin meet event, AI walk pad
mapping, bodyguard model/motion table, character/stage select unlocks, infinite arrows, very-hard
arrow damage, and the draw-distance clip constants.

## Notes for turning these into in-game options

1. **Radio groups, not toggles**: Play as NPC (226 choices + off), Bodyguard model (39), Bodyguard
   motion (24), Weather (8). Each is one value fed into one place (below).
2. **Mutually exclusive**: Widescreen (Fixed) vs FOV; CPU juggle vs Player juggle; several
   Difficulty entries are subsets of "Aggressive AI v2" (it already contains Higher AI level,
   Character Difficulty Scaling Override, AI uses full strings, Better aiming archers,
   Anti Air Guns bug patch).
3. **Heap codes** (Inf Health / Inf Musou per stage, Allied Forces codes) hard-code unit addresses
   for one stage. In the port, replace all 64 (48 legacy + 16 Allied Forces) with two options, "Infinite health" and
   "Infinite musou", applied to the player (and optionally allies) in the unit update. They write
   `0x01180118` (current = max = 280) to the HP halfword pair, and the musou pair 4 bytes later.
4. **Not portable / drop**: `Must Be On (M)` (AR hook), the old `Infinite Health` entry (unconverted
   AR type-3 codes), and `YTR Wind` / `Fire` weather (marked "cannot be used" by the author).
5. Codes the author marks as risky ("don't save after a battle", "only if the unit exists in the
   stage") should carry the same warning text in the options menu.
6. Codes with `cond` are self-toggling in PCSX2 (Draw Distance re-checks a list-pool value; L1 camera
   checks the pad byte at 0x34190a). In the port these become plain options.

## Grouped codes

### Play as Non-Playable Characters (227)

`Enable` rewrites three `lbu reg, 16016(base)` loads in `set_player_num` (0x21d298, 0x21d35c,
0x21d41c; 016_comalgo) into `li reg, ID`, so the chosen player character ID is a constant
instead of the saved selection at offset 16016 (0x3e90). It also nops `SetCharaVoice+0x10`
(0x22ab78) so the NPC uses its CPU voice. Each character entry only sets the low byte (the ID).
In the port: one option `player_override_id` (-1 = off) read in `set_player_num`.

| ID | Name | ID | Name | ID | Name | ID | Name |
|---|---|---|---|---|---|---|---|
| 0x1c | Cao Ren | 0x1d | Cheng Pu | 0x1e | Huang Gai | 0x1f | Han Dang |
| 0x20 | Zhang Bao | 0x21 | Zhang Liang | 0x22 | Zhang Man Cheng | 0x23 | Bo Zhang |
| 0x24 | Cao Hong | 0x25 | Yan Liang | 0x26 | Wen Chou | 0x27 | Zhang He |
| 0x28 | Gongsun Zan | 0x29 | Hua Xiong | 0x2a | Xu Rong | 0x2b | Gao Shun |
| 0x2c | Li Ru | 0x2d | Li Jue | 0x2e | Jia Xu | 0x2f | Guo Si |
| 0x30 | Hu Zhen | 0x31 | Xu Huang | 0x32 | Yu Jin | 0x33 | Chun Yuqiong |
| 0x34 | Yue Jin | 0x35 | Li Dian | 0x36 | Xiahou En | 0x37 | Cheng Yu |
| 0x38 | Xun You | 0x39 | Zhou Tai | 0x3a | Ling Tong | 0x3b | Xu Sheng |
| 0x3c | Ding Feng | 0x3d | Pang De | 0x3e | Huang Quan | 0x3f | Guan Xing |
| 0x40 | Zhang Bao | 0x41 | Shamoke | 0x42 | Deng Ai | 0x43 | Zhong Hui |
| 0x44 | Wei Yan | 0x45 | Ma Dai | 0x46 | Guan Suo | 0x47 | Yuan Tan |
| 0x48 | Yuan Xi | 0x49 | Yuan Shang | 0x4a | Ju Shou | 0x4b | Gao Lan |
| 0x4c | Zhao Cen | 0x4d | Niou Fu | 0x4e | Fan Chou | 0x4f | Wang Fang |
| 0x50 | Li Meng | 0x51 | He Jin | 0x52 | Zhu Yun | 0x53 | Lu Zhi |
| 0x54 | Huangfu Song | 0x55 | Zhang Chao | 0x56 | Liu Yan | 0x57 | Zou Jing |
| 0x58 | Cheng Yuanzhi | 0x59 | Deng Mao | 0x5a | Guan Hai | 0x5b | Pei Yuan Shao |
| 0x5c | He Yi | 0x5d | Yan Zheng | 0x5e | Gao Sheng | 0x5f | Liu Yan |
| 0x60 | Song Xian | 0x61 | Wei Xu | 0x62 | Shi Huan | 0x63 | Lu Wei Kuang |
| 0x64 | Xun Chen | 0x65 | Han Meng | 0x66 | Han Xun | 0x67 | Zhou Cang |
| 0x68 | Guan Ping | 0x69 | Sun Qian | 0x6a | Mi Zhu | 0x6b | Mi Fang |
| 0x6c | Liu Feng | 0x6d | Chen Dao | 0x6e | Liao Hua | 0x6f | Liu Qi |
| 0x70 | Cao Pi | 0x71 | Cao Zhang | 0x72 | Zhu Huan | 0x73 | Zhu Ran |
| 0x74 | Jiang Qin | 0x75 | Dong Xi | 0x76 | Pan Zhang | 0x77 | Yan Yan |
| 0x78 | Wu Lan | 0x79 | Lei Tong | 0x7a | Zhang Ji | 0x7b | Zhu Ran - clone |
| 0x7c | Jiang Qin - clone | 0x7d | Dong Xi - clone | 0x7e | Pan Zhang - clone | 0x7f | Yan Yan - clone |
| 0x80 | Private (Wei - sword) | 0x81 | Corporal (Wei - sword) | 0x82 | Sergeant Major (Wei - sword) | 0x83 | Private (Wei - spear) |
| 0x84 | Sergeant (Wei - spear) | 0x85 | Major (Wei - spear) | 0x86 | Private (Wei - pike) | 0x87 | Sergeant (Wei - pike) |
| 0x88 | Major (Wei - pike) | 0x89 | Guard (Wei - sword) | 0x8a | Guard Captain (Wei - sword) | 0x8b | Guard (Wei - spear) |
| 0x8c | Guard Captain (Wei - spear) | 0x8d | Guard (Wei - pike) | 0x8e | Guard Captain (Wei - pike) | 0x8f | Bowman (Wei) |
| 0x90 | First Bow (Wei) | 0x91 | Crossbow (Wei) | 0x92 | First Crossbow (Wei) | 0x93 | Gate Guard (Wei) |
| 0x94 | Gate Captain (Wei) | 0x95 | Private (Wu - sword) | 0x96 | Sergeant (Wu - sword) | 0x97 | Major (Wu - sword) |
| 0x98 | Private (Wu - spear) | 0x99 | Sergeant (Wu - spear) | 0x9a | Major (Wu - spear) | 0x9b | Private (Wu - pike) |
| 0x9c | Sergeant (Wu - pike) | 0x9d | Major (Wu - pike) | 0x9e | Guard (Wu - sword) | 0x9f | Guard Captain (Wu - sword) |
| 0xa0 | Guard (Wu - spear) | 0xa1 | Guard Captain (Wu - spear) | 0xa2 | Guard (Wu - pike) | 0xa3 | Guard Captain (Wu - pike) |
| 0xa4 | Bowman (Wu) | 0xa5 | First Bow (Wu) | 0xa6 | Crossbow (Wu) | 0xa7 | First Crossbow (Wu) |
| 0xa8 | Gate Guard (Wu) | 0xa9 | Gate Captain (Wu) | 0xaa | Private (Shu - sword) | 0xab | Sergeant (Shu - sword) |
| 0xac | Major (Shu - sword) | 0xad | Private (Shu - spear) | 0xae | Sergeant (Shu - spear) | 0xaf | Major (Shu - spear) |
| 0xb0 | Private (Shu - pike) | 0xb1 | Sergeant (Shu - pike) | 0xb2 | Major (Shu - pike) | 0xb3 | Guard (Shu - sword) |
| 0xb4 | Guard Captain (Shu - sword) | 0xb5 | Guard (Shu - spear) | 0xb6 | Guard Captain (Shu - spear) | 0xb7 | Guard (Shu - pike) |
| 0xb8 | Guard Captain (Shu - pike) | 0xb9 | Bowman (Shu) | 0xba | First Bow (Shu) | 0xbb | Crossbow (Shu) |
| 0xbc | First Crossbow (Shu) | 0xbd | Gate Guard (Shu) | 0xbe | Gate Captain (Shu) | 0xbf | Private (Yuan Shao - sword) |
| 0xc0 | Sergeant (Yuan Shao - sword) | 0xc1 | Major (Yuan Shao - sword) | 0xc2 | Private (Yuan Shao - spear) | 0xc3 | Sergeant (Yuan Shao - spear) |
| 0xc4 | Major (Yuan Shao - spear) | 0xc5 | Private (Yuan Shao - pike) | 0xc6 | Sergeant (Yuan Shao - pike) | 0xc7 | Major (Yuan Shao - pike) |
| 0xc8 | Guard (Yuan Shao - sword) | 0xc9 | Guard Captain (Yuan Shao - sword) | 0xca | Guard (Yuan Shao - spear) | 0xcb | Guard Captain (Yuan Shao - spear) |
| 0xcc | Guard (Yuan Shao - pike) | 0xcd | Guard Captain (Yuan Shao - pike) | 0xce | Bowman (Yuan Shao) | 0xcf | First Bow (Yuan Shao) |
| 0xd0 | Crossbow (Yuan Shao) | 0xd1 | Catapult Chief (Yuan Shao) | 0xd2 | Gate Guard (Yuan Shao) | 0xd3 | Gate Captain (Yuan Shao) |
| 0xd4 | Private (Purple - sword) | 0xd5 | Sergeant (Purple - sword) | 0xd6 | Major (Purple - sword) | 0xd7 | Private (Purple - spear) |
| 0xd8 | Sergeant (Purple - spear) | 0xd9 | Major (Purple - spear) | 0xda | Private (Purple - pike) | 0xdb | Sergeant (Purple - pike) |
| 0xdc | Major (Purple - pike) | 0xdd | Guard (Purple - sword) | 0xde | Guard Captain (Purple - sword) | 0xdf | Guard (Purple - spear) |
| 0xe0 | Guard Captain (Purple - spear) | 0xe1 | Guard (Purple - pike) | 0xe2 | Guard Captain (Purple - pike) | 0xe3 | Bowman (Purple) |
| 0xe4 | First Bow (Purple) | 0xe5 | Crossbow (Purple) | 0xe6 | First Crossbow (Purple) | 0xe7 | Gate Guard (Purple) |
| 0xe8 | Gate Captain (Purple) | 0xe9 | Trooper (Yellow Turban - sword) (Turban models only work in Yellow Turban Rebellion) | 0xea | Trooper (Yellow Turban - spear) (Turban models only work in Yellow Turban Rebellion) | 0xeb | Trooper (Yellow Turban - pike) (Turban models only work in Yellow Turban Rebellion) |
| 0xec | Captain (Yellow Turban - sword) (Turban models only work in Yellow Turban Rebellion) | 0xed | Captain (Yellow Turban - spear) (Turban models only work in Yellow Turban Rebellion) | 0xee | Captain (Yellow Turban - pike) (Turban models only work in Yellow Turban Rebellion) | 0xef | General (Yellow Turban - sword) (Turban models only work in Yellow Turban Rebellion) |
| 0xf0 | General (Yellow Turban - spear) (Turban models only work in Yellow Turban Rebellion) | 0xf1 | General (Yellow Turban - pike) (Turban models only work in Yellow Turban Rebellion) | 0xf2 | Bowman (Yellow Turban) (Turban models only work in Yellow Turban Rebellion) | 0xf3 | First Bow (Yellow Turban) (Turban models only work in Yellow Turban Rebellion) |
| 0xf4 | Bowman (Yellow Turban) (Turban models only work in Yellow Turban Rebellion) | 0xf5 | First Bow (Yellow Turban) (Turban models only work in Yellow Turban Rebellion) | 0xf6 | Gate Guard (Yellow Turban) (Turban models only work in Yellow Turban Rebellion) | 0xf7 | Gate Captain (Yellow Turban) (Turban models only work in Yellow Turban Rebellion) |
| 0xf8 | Lady Guard (Lady model only works on He Fei and Chi Bi) | 0xf9 | Lady Guard (Lady model only works on He Fei and Chi Bi) | 0xfa | Lady Guard (Lady model only works on He Fei and Chi Bi) | 0xfb | Lady Captain (Lady model only works on He Fei and Chi Bi) |
| 0xfc | Lady Bowman (Lady model only works on He Fei and Chi Bi) | 0xfd | First Lady Bow (Lady model only works on He Fei and Chi Bi) |  |  |  |  |

### Bodyguard Customizer (66)

The max-rank bodyguard entry in the `.data` table at 0x368d48 (read by `set_to_unit_group`,
`set_butaijyoho`, `Bri_init`, `stgclear2_set_goei`) has a model byte at 0x368d4a and a
motion/weapon byte at 0x368d4b. Each entry writes one of them. "Enable Color Fix" changes
`set_to_unit_group+0x79c` (0x21dfac) from `lbu v1, 0(v0)` to `li v1, 0` when the model ID is a
playable character (< 0x1c), so the guards use palette 0. "Bodyguards get same motion as player"
copies the player's motion byte from 0x359160 (motion table, read by `init_motion_table`,
`change_motion_type`) into 0x368d4b. Models and motions only work if a unit in that stage already
uses them (the assets must be loaded); the port can lift that limit by loading them.

Model IDs (0x368d4a):

| ID | Name | ID | Name | ID | Name |
|---|---|---|---|---|---|
| 0x00 | Zhao Yun | 0x01 | Guan Yu | 0x02 | Zhang Fei |
| 0x03 | Xiahou Dun | 0x04 | Dian Wei | 0x05 | Xu Zhu |
| 0x06 | Zhou Yu | 0x07 | Lu Xun | 0x08 | Taishi Ci |
| 0x09 | Diao Chan | 0x0a | Zhuge Liang | 0x0b | Cao Cao |
| 0x0c | Lu Bu | 0x0d | Sun Shang Xiang | 0x0e | Liu Bei |
| 0x0f | Sun Jian | 0x10 | Sun Quan | 0x11 | Dong Zhuo |
| 0x12 | Yuan Shao | 0x13 | Ma Chao | 0x14 | Huang Zhong |
| 0x15 | Xiahou Yuan | 0x16 | Zhang Liao | 0x17 | Sima Yi |
| 0x18 | Lu Meng | 0x19 | Gan Ning | 0x1a | Jiang Wei |
| 0x1b | Zhang Jiao | 0x1c | Private | 0x1d | Major |
| 0x1e | Lady (Only He Fei/Chi Bi) | 0x1f | Sergeant | 0x20 | Bowman |
| 0x21 | First Bow | 0x22 | Trooper (Only Yellow Turban Rebellion) | 0x23 | Captain (Only Yellow Turban Rebellion) |
| 0x24 | Caped General | 0x25 | Armored General | 0x26 | Strategist |

Motion/weapon IDs (0x368d4b):

| ID | Name | ID | Name | ID | Name |
|---|---|---|---|---|---|
| 0x00 | Zhao Yun | 0x01 | Guan Yu | 0x02 | Zhang Fei |
| 0x03 | Xiahou Dun | 0x04 | Dian Wei | 0x05 | Xu Zhu |
| 0x06 | Zhou Yu | 0x07 | Lu Xun | 0x08 | Taishi Ci |
| 0x09 | Diao Chan | 0x0a | Zhuge Liang | 0x0b | Cao Cao |
| 0x0c | Lu Bu | 0x0d | Sun Shang Xiang | 0x0e | Bow |
| 0x0f | Crossbow | 0x10 | Peon Sword | 0x11 | Sword |
| 0x12 | Ruler Sword | 0x13 | Lady (Only He Fei/Chi Bi) | 0x14 | Peon Spear |
| 0x15 | Spear | 0x16 | Peon Halberd | 0x17 | Halberd |

### Weather Changer (8)

`g_GetWeatherType+0x6c` (0x2b3964): `lbu v0, 0(v1)` -> `li v0, N`. The function returns the
forced weather instead of the stage's value; it takes effect a few seconds later.

| ID | Name | ID | Name | ID | Name | ID | Name |
|---|---|---|---|---|---|---|---|
| 0 | Clear | 1 | Snow | 2 | Rain | 3 | Thunderstorm |
| 4 | Fog | 5 | Fog 2 | 6 | YTR Wind (Cannot be used) | 7 | Fire (Cannot be used) |

## Full inventory (all other entries)

`#` is the entry's index in cheat_inventory.json (file order).

### Visuals (11)

| # | Name | What it does | Kind | Where | Change |
|---|---|---|---|---|---|
| 3 | No Interlacing | Disables Shaking/Improves Visuals | code | sceGsSetHalfOffset; sceGsSetHalfOffset2 | `sceGsSetHalfOffset+0x6c`: `daddiu v0, v0, 8` -> `nop`<br>`sceGsSetHalfOffset2+0x6c`: `daddiu v0, v0, 8` -> `nop` |
| 4 | Draw Distance (Safe/Recommended) | Increases rendering/fog range. Use EE Cycle Rate 180% if laggy. | code+cond+data | set_sight_stage_range; init_stage_fog; data 0x3503c8 (read by CheckDispUnit, ClipDispUnit, DispShadow); data 0x3503cc (read by bInViewVolume, bInViewVolume2, bInViewVolumeHorse) | `init_stage_fog+0x4c`: `jr ra` -> `nop`<br>`init_stage_fog+0x50`: `swc1 $f0, 8(a2)` -> `nop`<br>`init_stage_fog+0x80`: `swc1 $f0, 8(v0)` -> `nop`<br>`set_sight_stage_range+0xc`: `jal 0x22a180 (set_fog_param)` -> `nop`<br>`init_stage_fog+0x34`: `swc1 $f0, 12(a2)` -> `nop`<br>`init_stage_fog+0x30`: `swc1 $f1, 8(a2)` -> `nop`<br>if (u16)[0x3e2eb1] != 0x66ee: apply next 2 line(s)<br>`0x3503cc` = `0x4628c000`<br>`0x3503c8` = `0x46192000`<br>if (u16)[0x3e2eb1] == 0x66ee: apply next 3 line(s)<br>`init_stage_fog+0x34`: `swc1 $f0, 12(a2)` -> `swc1 $f0, 12(a2)`<br>`init_stage_fog+0x30`: `swc1 $f1, 8(a2)` -> `swc1 $f1, 8(a2)`<br>`set_sight_stage_range+0xc`: `jal 0x22a180 (set_fog_param)` -> `jal 0x22a180 (set_fog_param)` |
| 5 | Increase max units rendered (20 -> 27) | More units rendered. Use EE Cycle Rate 180% if laggy. | data | data 0x3e1cfc (read by InitDispData, SetDispHorse, SetMaxDispCnt) | `0x3e1cfc`: `0000001c` -> `0000001b` |
| 6 | Disable Distance Based Model Disappearing | Experimental fix for disappearing enemies mid-fight. | code | SortDispList | `SortDispList+0x178`: `jal 0x232d38 (ClearDispModel)` -> `nop` |
| 7 | Disable black bars in events | Removes the black bars in cinematic events so you can view the full image. | code | g_EventSetCinemaScope | `g_EventSetCinemaScope+0x18`: `lw v0, 8(a2)` -> `nop` |
| 8 | Widescreen Patch (Fixed) | Disable PCSX2 Widescreen patch when using this. | code+data | SetView; stage_clip_and_draw; data 0x3321f4 (read by SetView) | `SetView+0x5c`: `nop` -> `lui at, 0x3f40`<br>`SetView+0x60`: `nop` -> `mtc1 at, $f30`<br>`SetView+0x70`: `nop` -> `cop1.s fn=0x3 $f0,$f0,$f30`<br>... 5 words total |
| 9 | Field of View/FOV (Camera Zoom) | Don't use with the "Fixed Widescreen Patch" as it uses same method. | code | SetView; stage_clip_and_draw | `SetView+0x5c`: `nop` -> `lui at, 0x3f40`<br>`SetView+0x60`: `nop` -> `mtc1 at, $f30`<br>`SetView+0x70`: `nop` -> `cop1.s fn=0x3 $f0,$f0,$f30`<br>... 4 words total |
| 10 | Higher Camera View Angle | Allows you to see what's in front of you better | code | LevelContOfView | `LevelContOfView+0x158`: `lui at, 0x42c8` -> `lui at, 0x41a0`<br>`LevelContOfView+0x168`: `bc1t 0x20341c` -> `nop` |
| 11 | Fix Buggy Stage Intro Effect | Removes blur effect from pre-battle (after character select) intro screen to fix graphical bug with it | code | STGTL_Main | `STGTL_Main+0x178`: `jal 0x201a78 (SetFeedBack)` -> `nop` |
| 12 | No HUD | Disables HUD (Minimap, Lifebar, KO Count etc) | code | GDISP_DrawMorale | `GDISP_DrawMorale+0x1c`: `addiu a1, a1, -4768` -> `nop` |
| 13 | Custom style healthbars | Changes how the healthbars look, looks a bit like DW3's. | code | MKNJ_DrawName | `MKNJ_DrawName+0x784`: `addu a0, a0, v0` -> `nop`<br>`MKNJ_DrawName+0x7dc`: `addiu t1, s5, 2048` -> `nop`<br>`MKNJ_DrawName+0x818`: `addiu t1, s5, 2256` -> `nop` |

### Gameplay/QoL (25)

| # | Name | What it does | Kind | Where | Change |
|---|---|---|---|---|---|
| 14 | Name/Life always turned on | Forces the Name/Life indicators to always be on (The feature of L2 button). | data | data 0x3e2818 (read by MKNJ_DrawName, MKNJ_InitName, MKNJ_MoveName) | `0x3e2818`: `00000000` -> `00000001` |
| 15 | Disable Turnlock | Allows to turn your body while attacking enemies. Affects everyone including AI. | code | set_damage0 | `set_damage0+0x9ec`: `lwc1 $f0, 452(s4)` -> `nop` |
| 16 | Disable Musou pause (CPU feature) | Removes the pause/delay before musou attack | code | set_effects | `set_effects+0x3c0`: `lbu v0, 23(v1)` -> `li v0, 1` |
| 17 | L1 CAMERA CENTER WHILE FIGHTING | Allows you to center camera using L1 while attacking | code+cond | set_camera_player | `set_camera_player+0x33c`: `jal 0x2085f0 (ChaseOfView_Target)` -> `jal 0x2085f0 (ChaseOfView_Target)`<br>`set_camera_player+0x2a4`: `jal 0x207290 (ChargeOfView_Target)` -> `jal 0x207290 (ChargeOfView_Target)`<br>if (u8)[0x34190a] > 0x0: apply next 3 line(s)<br>if (u8)[0x34190a] < 0x10: apply next 2 line(s)<br>`set_camera_player+0x33c`: `jal 0x2085f0 (ChaseOfView_Target)` -> `jal 0x2086a0 (ShiftOfView_Target)`<br>`set_camera_player+0x2a4`: `jal 0x207290 (ChargeOfView_Target)` -> `jal 0x2086a0 (ShiftOfView_Target)` |
| 18 | Ride through inaccessible areas on horse | Allows player to move in all areas such as yellow turban wind trap area on horse. | code | calc_unit_matrix | `calc_unit_matrix+0x498`: `li v0, 6` -> `nop` |
| 19 | Pick up items while mounted | Allows to pick up items while on a horse like in DW4/5. | code | GetItem | `GetItem+0x28`: `lui at, 0x42dc` -> `lui at, 0x433f` |
| 20 | Infinite Time Limit | Timer will still show 100 mins as normal in the start menu. | code | check_game_end; TDSP_MoveNum | `check_game_end+0x184`: `lui v1, 0x5` -> `lui v0, 0x40`<br>`TDSP_MoveNum+0x5c`: `lui v0, 0x5` -> `lui v0, 0x40`<br>`TDSP_MoveNum+0x6c`: `lui v1, 0x5` -> `lui v1, 0x40` |
| 21 | Disable Knockdown Damage to prevent KO Steal | When units are knocked down by a body, they are dealt damage which can K.O. them, but does not count towards your K.O.Count. | data | data 0x33b024 (read by CheckInvolve) | `0x33b024`: `00008100` -> `00000000` |
| 22 | Skip Everything with X button | Skip Koei Logos and event cutscenes with X. | code+data | GameLoop; movie_skip_key; data 0x3e22b0 (read by msAbortCallback, set_movie_abortfunc) | `GameLoop+0x618`: `andi v0, v0, 0x8` -> `andi v0, v0, 0x4008`<br>`movie_skip_key+0x14`: `andi v0, v0, 0x8` -> `andi v0, v0, 0x4008`<br>`0x3e22b0`: `00000000` -> `002baac8` |
| 23 | Disable idle menu timer | Disables the fmv/demo play/opening when not pressing any button in the menu for a while. | none |  |  |
| 24 | Items Last 60 seconds | Pickup items now last longer before they disappear, as on later DW games. | code | AppearUnitItem; BobjCont | `AppearUnitItem+0x144`: `li a2, 1200` -> `li a2, 3600`<br>`BobjCont+0x598`: `li a2, 1200` -> `li a2, 3600` |
| 25 | Enable Player Hit Sparks for CPU | Enables hit/block effects that are disabled for CPU units by default | code | set_damage_effects | `set_damage_effects+0x7c`: `lbu v0, 23(s1)` -> `li v0, 0`<br>`set_damage_effects+0xb4`: `lbu v0, 23(s1)` -> `li v0, 0` |
| 26 | Bodyguards get same motion as player | For player's bodyguards and for max rank bodyguards only | copy |  | memcpy(0x368d4b, 0x359160, 1) |
| 27 | No Item Glow | Disables player's body glow when atk/def x2 30s are active. | code | draw_model_vu1 | `draw_model_vu1+0x168`: `lw v0, 8664(s2)` -> `nop` |
| 28 | Show Officers on Minimap | Differentiates officers/sub-officers from troops on the minimap | code | set_minimap_group_unit | `set_minimap_group_unit+0x5f4`: `bne v1, t2, 0x224560` -> `slti t2, v1, 5`<br>`set_minimap_group_unit+0x5f8`: `lq t1, 224(sp)` -> `beq t2, zero, 0x224560` |
| 29 | CPU juggle for everyone | Hits by CPU units launch lower than player's by default. | code | set_damage0 | `set_damage0+0x548`: `lbu v0, 23(s5)` -> `nop` |
| 30 | Player juggle for everyone | Don't enable both CPU/Player juggle at the same time. | code | set_damage0 | `set_damage0+0x54c`: `bnel v0, zero, 0x23f1cc` -> `nop` |
| 31 | Disable meet/defeat events | Disables meet (when you encounter playable officer for the first time) and defeat (when they are defeated) cinematic events. | code | scenario_meet_dead | `scenario_meet_dead+0x190`: `lw v0, 60(s5)` -> `nop` |
| 32 | Restore He Jin Meet Event | Restores unused meet event for He Jin in YTR (Side 2) | data | data 0x36eb84; data 0x36ebc0; data 0x36ebec | `0x36eb84`: `00010e01` -> `00010f01`<br>`0x36ebc0`: `01010000` -> `10000010000`<br>`0x36ebec`: `00000000` -> `01000101` |
| 33 | Show allied troop healthbars | As the title suggests, this unhides allied troop's healthbars. I would personally recommend not to use this always because it adds clutter to the game (Too much stuff on the screen can be ugly during battle). | code | MKNJ_DrawName | `MKNJ_DrawName+0x724`: `beq zero, zero, 0x2c524c` -> `nop` |
| 34 | Rebalanced CPU Inventory | Balanced item usage for officers (Reduced healing after standing up) | data | data 0x341e94 (read by InitResultModel, MKNJ_InitTex, _SetEvScheduler); data 0x341e9c (read by InitResultModel, MKNJ_InitTex, _SetEvScheduler); data 0x341ea4 (read by InitResultModel, MKNJ_InitTex, _SetEvScheduler); data 0x341ea8 (read by InitResultModel, MKNJ_InitTex, _SetEvScheduler) ... | `0x341e94`: `01730900` -> `01730900`<br>`0x341e9c`: `01027307` -> `01027307`<br>`0x341ea4`: `03010373` -> `03010373`<br>... 123 words total |
| 35 | Disable usage of items after standing up (Health and x2 30 sec.) | Nobody will use health and x2 items with this mod. Warning: This significantly decreases difficulty of the game, use only if you are a noob! | code | set_to_unit_group | `set_to_unit_group+0x364`: `sb v0, 34(s1)` -> `nop` |
| 48 | Army advance | Makes forces be more offensive and advance to fight the enemy rather than waiting at 1 spot. | code | change_to_normal | `change_to_normal+0xf0`: `beq v1, zero, 0x23d054` -> `nop` |
| 50 | Reveal hidden units from the start | All hidden units appear immediately at the start of the battle. | code | init_comalgo | `init_comalgo+0x404`: `lbu v1, 19(s0)` -> `li v1, 0` |
| 51 | Gates never stop resurrecting troops | This mod allows the gates to keep resurrecting dead troop units forever, regardless of gate captains or officers governing them. | code | group_resurrection | `group_resurrection+0x1c`: `daddu s0, a0, zero` -> `nop`<br>`group_resurrection+0x20`: `lbu a2, 48(s0)` -> `nop`<br>`group_resurrection+0x24`: `sll v1, a2, 2` -> `nop`<br>... 6 words total |

### Difficulty (15)

| # | Name | What it does | Kind | Where | Change |
|---|---|---|---|---|---|
| 36 | Aggressive AI v2 | Improves AI and makes them ultra aggressive! | code | set_to_unit_group; default_data_revision; check_can_action; check_obstacle_unit ... | `set_to_unit_group+0x3f8`: `lbu a1, 23(a0)` -> `li a1, 119`<br>`set_to_unit_group+0x9a0`: `lbu a1, 23(v0)` -> `li a1, 119`<br>`default_data_revision+0x18`: `lbu a1, 16016(a3)` -> `li a1, 0`<br>... 48 words total |
| 37 | Higher AI level | AI Fights better | code | set_to_unit_group | `set_to_unit_group+0x3f8`: `lbu a1, 23(a0)` -> `li a1, 119`<br>`set_to_unit_group+0x9a0`: `lbu a1, 23(v0)` -> `li a1, 119` |
| 38 | AI always uses full musou attacks | This will set AI to always use long musou attacks against everyone. | code | battle_algo_unit_renkei | `battle_algo_unit_renkei+0x9c`: `lw v1, 116(s2)` -> `nop`<br>`battle_algo_unit_renkei+0x114`: `.word 0x0003183c` -> `nop` |
| 39 | Character Difficulty Scaling Override | DW2 scales difficulty differently depending on which character you select. This mod forces the scaling to be same for everyone (Zhao Yun's scaling). | code | default_data_revision | `default_data_revision+0x18`: `lbu a1, 16016(a3)` -> `li a1, 0`<br>`default_data_revision+0x138`: `lbu v0, 16016(v1)` -> `li v0, 0` |
| 40 | Difficulty Scaling as if Musou Mode is cleared | Difficulty stat scaling is harder for the character that has completed musou mode by default (in both musou/free modes next time). This mod forces the scaling to always be like that regardless if the character beat it or not. | code | default_data_revision | `default_data_revision+0x5c`: `beq zero, zero, 0x21e3bc` -> `nop` |
| 41 | Very Hard Difficulty | Make the game harder like in DW3XL's very hard difficulty setting. Make sure to set options difficulty to Hard. | code+data | set_to_unit_group; default_data_revision; battle_algo_unit_renkei; battle_algo_unit_range1_archer ... | `set_to_unit_group+0x3f8`: `lbu a1, 23(a0)` -> `li a1, 119`<br>`default_data_revision+0x18`: `lbu a1, 16016(a3)` -> `li a1, 0`<br>`default_data_revision+0x10c`: `lb t5, 13(v1)` -> `li t5, 112`<br>... 10 words total |
| 42 | Guards do not retreat when leader dies | Guards often retreat when their unit leader dies, this should keep them fighting. | code | result_refrection_unit | `result_refrection_unit+0x190`: `li v0, 4` -> `nop` |
| 43 | Disable guard breaking | Prevents everyone's block/guard breaks to increase difficulty. Best used alongside AI difficulty mods. | code | set_damage0 | `set_damage0+0x2f4`: `beq v0, zero, 0x23ef50` -> `nop`<br>`set_damage0+0x318`: `li s1, 49` -> `li s1, 16` |
| 44 | AI attacks instead of AI walk | CPU will now attack instead of AI walking/strafing, making the game harder. | code | normal_action | `normal_action+0x9e4`: `li v1, 112` -> `li v1, 128`<br>`normal_action+0xa44`: `addiu s3, s3, 1` -> `addiu s3, s3, 0`<br>`normal_action+0xa54`: `addiu s3, s3, 2` -> `addiu s3, s3, 0`<br>... 4 words total |
| 45 | Officers get more KOs | Makes all officers get more KOs offscreen. This has potential to make it harder or easier because of morale increase gained from 50 ko | code | data_revision_for_dmg | `data_revision_for_dmg+0x17c`: `addiu v0, v0, 1` -> `addiu v0, v0, 5`<br>`data_revision_for_dmg+0x184`: `addiu v1, v1, 1` -> `addiu v1, v1, 5` |
| 46 | Anti Air Guns bug patch | DW2 has a bug which sometimes makes AI juggle you in the air despite not hitting you directly, it's much more noticeable with aggressive ai mod. This patch fixes the bug and is recommended to use alongside it. | code | unit_algo_one | `unit_algo_one+0x36c`: `lbu v0, 25(s2)` -> `nop` |
| 47 | Better aiming archers | Makes archers more accurate and less random | code | battle_algo_unit_range1_archer | `battle_algo_unit_range1_archer+0x14`: `jal 0x322f48 (rand)` -> `nop` |
| 49 | Disable officers retreating | When the force leader is defeated, all his officers will pull back normally. This mod disables it and makes the sub-officers continue fighting. | code | result_refrection | `result_refrection+0x2c`: `lw a3, 76(s1)` -> `nop` |
| 52 | Everyone can resurrect from gates | Allows sub-officers and troops that dont respawn to respawn from gates. If "Gates never stop" mod is used, everyone resurrects. | code | group_resurrection | `group_resurrection+0x48`: `lbu v1, 16(a3)` -> `li v1, 6` |
| 53 | AI uses full strings | Troops especially will now use full attack strings | code | battle_algo_unit_renkei | `battle_algo_unit_renkei+0xbc`: `lbu v0, 23(s1)` -> `li v0, 3` |

### CPU Features (9)

| # | Name | What it does | Kind | Where | Change |
|---|---|---|---|---|---|
| 54 | AI walk L2 button | Allows player to use the infamous "AI walk" move. Hold L2 button while moving left/right/forward/back. Name/Life switch has been changed to R3 button. | data | data 0x3a5ba8 (read by OptionEditInit, get_pad_data); data 0x3a5bc0 (read by OptionEditInit, get_pad_data) | `0x3a5ba8`: `00000000` -> `00080000`<br>`0x3a5bc0`: `00000000` -> `00014000` |
| 55 | Correct CPU Guards | Disables player's bodyguards and uses cpu guard.Requires the unit to be present in that battle natively, like say Gongsun Zan in Hu Lao Gate or He Jin in Yellow Turban Rebellion, otherwise it will default to private guards. | code | init_player_for_algo | `init_player_for_algo+0xb4`: `sb zero, 18(v1)` -> `nop` |
| 56 | Bodyguard formation | Your guards will actively move to formations just like CPU units' guards do. | code | slave_move_to_form | `slave_move_to_form+0x20`: `lbu v1, 16(v0)` -> `lbu v1, 17(v0)` |
| 57 | Walk through gates | Walk through the gate entry points like CPUs can do | code | calc_unit_matrix | `calc_unit_matrix+0x2ec`: `lbu v0, 23(v1)` -> `nop` |
| 58 | Enable Some CPU features | Using items after standing up or AI targeting. It's weird so I don't recommend using it before understanding all it's effects/drawbacks. | code | unit_algo | `unit_algo+0x60`: `lbu v0, 20(s0)` -> `nop` |
| 59 | Player can be knocked down like CPU | Allows flying bodies to knock down player, an ability that only cpu units have in DW2. With some characters you may also knock yourself down sometimes. | code | CheckInvolve | `CheckInvolve+0xd0`: `li s4, 27` -> `li s4, 28` |
| 60 | CPU Kill Unit Message (Defeated instead of Fallen) | Enables CPU type of message when killing enemy officer units. | code | kill_unit | `kill_unit+0x21c`: `lbu v1, 20(s1)` -> `nop` |
| 61 | Enables CPU only messages | Own Morale Increase and "Has Begun Battle with" messages | code | change_to_army_morale; set_situation_begin_battle | `change_to_army_morale+0xc4`: `lbu v1, 15928(v0)` -> `nop`<br>`set_situation_begin_battle+0x48`: `lbu v1, 15928(v0)` -> `li v1, 255`<br>`set_situation_begin_battle+0x104`: `lbu v1, 15928(t0)` -> `li v1, 255` |
| 62 | Enable CPU Stats  | Only choose characters that already exist in the battle otherwise you will get a blackscreen/issues with this mod. | code | init_player_for_algo; ItemResultATK_UP; ItemResultDEF_UP; ItemResultMAX_UP | `init_player_for_algo+0x7c`: `sb v0, 12(t0)` -> `nop`<br>`init_player_for_algo+0x98`: `sb t1, 13(a3)` -> `nop`<br>`init_player_for_algo+0xa8`: `sh t0, 8(a0)` -> `nop`<br>... 9 words total |

### Miscellaneous Codes (18)

| # | Name | What it does | Kind | Where | Change |
|---|---|---|---|---|---|
| 364 | Aggressive Enemies / Allies | This code works on all levels, but its effect is most visible in Yellow Turban level. In Yellow Turban level, with the code on, the enemy leader Jiao comes down the hill and with all enemy units converges on the allied leader. Ene... | code | change_to_normal | `change_to_normal+0xf0`: `beq v1, zero, 0x23d054` -> `beq v1, zero, 0x23cff0` |
| 367 | Allow For Special Weapon Body Guards | Code overrides default for any in-battle general's default body guards for whatever certain battle you play, meaning you get the default weapon body guards! So, for example if you play as Xiahou Dun in Chi Bi you get his trident w... | code | init_player_for_algo | `init_player_for_algo+0xb4`: `sb zero, 18(v1)` -> `sb zero, 1(v1)` |
| 369 | Alter Button Attacks |  | code | attack_action | `attack_action+0xd4`: `addiu t3, t3, -1` -> `addiu t3, t3, 1` |
| 370 | Attack Frenzy! | With this code, enemies and allies attack each other with a lot more force and action than usual. | code | normal_action; change_to_normal | `normal_action+0x578`: `andi v0, v0, 0x4000` -> `andi v0, v0, 0x1`<br>`change_to_normal+0xf0`: `beq v1, zero, 0x23d054` -> `beq v1, zero, 0x23cff0` |
| 372 | Character Image Modifier |  | code | set_to_unit_group | `set_to_unit_group+0x2fc`: `lbu v1, 2(v0)` -> `lbu v1, 1(v0)` |
| 375 | Choose Enemies/allies Fighting Style | Note: Whatever character you choose to play as, most enemies/allies will have their fighting style! Meaning you can now fight multiple Lu Bu like enemies in any level! | code | set_to_unit_group | `set_to_unit_group+0x334`: `lbu a0, 4(v0)` -> `lbu a0, 1(v0)` |
| 377 | Deactivate/Activate Troops |  | code | init_comalgo | `init_comalgo+0x268`: `lbu v1, 35(s3)` -> `subu zero, zero, at` |
| 379 | Enemies / Allies Are A Lot More Offensive |  | code | normal_action | `normal_action+0x578`: `andi v0, v0, 0x4000` -> `andi v0, v0, 0x1` |
| 380 | Enemies / Allies Are More Defensive |  | code | normal_action | `normal_action+0x56c`: `beq v0, zero, 0x22c19c` -> `beq v0, zero, 0x22c17c` |
| 381 | Enemies / Allies Are More Offensive | Enemies and allies will now do rush attacks and attack more. | code | normal_action | `normal_action+0x568`: `andi v0, a0, 0x2` -> `andi v0, a0, 0x1` |
| 384 | Enemies Don't Attack You |  | code | set_now_range | `set_now_range+0x144`: `cop1.s fn=0x34 $f0,$f1,$f0` -> `cop1.s fn=0x1 $f0,$f0,$f0` |
| 385 | Enemies Leave Behind Double Health Buns | **Same patch as #382 (Enemies Always Leave Behind Double Health Bonus').** | code | set_to_unit_group | `set_to_unit_group+0x36c`: `lbu a0, 22(v1)` -> `lbu a0, 1(v1)` |
| 386 | Enemies Leave Behind Single Health Buns | **Same patch as #383 (Enemies Always Leave Behind Single Health Bonus').** | code | set_to_unit_group | `set_to_unit_group+0x374`: `sb a0, 43(s1)` -> `sb a0, 1(s1)` |
| 394 | Enemy/Allied Troops Get Health Bonuses | Note: Doesn't work with choose fighting style code. **Same patch as #392 (Enemy/Allied Officers & Normal Troops Get Only Health Bonus').** | code | set_to_unit_group | `set_to_unit_group+0x360`: `lbu v0, 75(s3)` -> `lbu v0, 1(s3)` |
| 395 | Game Thinks You're An AI Bot | Just for fun, can't complete levels while code is on. Play as Xiahou Dun, if Xiahou Dun doesn't work on a level, use Guan Yu. Any in-battle officer/general should work though for whatever certain battle you play. Enemy/allied lead... | code | init_player_for_algo | `init_player_for_algo+0x88`: `lbu v0, 15928(a1)` -> `lbu v0, 1(a1)` |
| 466 | Moon Jump Glitch, Game Though In Slow Motion |  | code | check_status | `check_status+0x13c`: `bne v1, v0, 0x22d984` -> `bne v1, v0, 0x22d934` |
| 468 | Play As He Jin Or Twin | WARNING!!! Don't EVER save the game after a battle is done while the code is on!!! Safe to use code as long as you don't save the game. To play as He Jin in the Yellow Turban level, chose to play as Zhao Yun, instead though of Zha... | code | set_player_num | `set_player_num+0xa0`: `addiu t1, v1, 18816` -> `addiu t1, v1, 1` |
| 469 | Play As Unplayable Characters | Note: WARNING!!! Don't EVER save the game after a battle is done while the code is on!!! Safe to use code as long as you don't save the game.Code only works for left of screen side, to play as a new character select from list belo... | code | set_player_num | `set_player_num+0x110`: `addiu t1, t1, 32` -> `addiu t1, t1, 1` |

### Legacy (no category) (76)

| # | Name | What it does | Kind | Where | Change |
|---|---|---|---|---|---|
| 365 | Aggressive Enemies/Allies | **Same patch as #364 (Aggressive Enemies / Allies).** | code | change_to_normal | `change_to_normal+0xf0`: `beq v1, zero, 0x23d054` -> `beq v1, zero, 0x23cff0` |
| 366 | All Special Troop Events Occur |  | code | init_comalgo | `init_comalgo+0x420`: `beq zero, zero, 0x21f5e0` -> `beq zero, zero, 0x21f5a0` |
| 368 | Allow For Special Weapon Bodyguards | **Same patch as #367 (Allow For Special Weapon Body Guards).** | code | init_player_for_algo | `init_player_for_algo+0xb4`: `sb zero, 18(v1)` -> `sb zero, 1(v1)` |
| 371 | Can Use Musou All The Time |  | code | attack_action | `attack_action+0x20`: `beq v0, zero, 0x22b7d4` -> `nop`<br>`attack_action+0x1b0`: `addiu v0, v0, -100` -> `lhu v0, 16(t1)` |
| 373 | Character Select |  | data | data 0x3a78c4 (read by force_can_select_force); data 0x3a78cc (read by force_can_select_force) | `0x3a78c4`: `00000000` -> `00000001`<br>`0x3a78cc`: `00000000` -> `00000001` |
| 374 | Character Select |  | data | data 0x3a78c4 (read by force_can_select_force); data 0x3a78cc (read by force_can_select_force) | `0x3a78c4`: `00000000` -> `203a78c4`<br>`0x3a78cc`: `00000000` -> `203a78cc` |
| 376 | Chose Enemies/Allies Fighting Style | **Same patch as #375 (Choose Enemies/allies Fighting Style).** | code | set_to_unit_group | `set_to_unit_group+0x334`: `lbu a0, 4(v0)` -> `lbu a0, 1(v0)` |
| 378 | Disable FMV |  | code | sceMpegIsEnd | `sceMpegIsEnd+0x8`: `lw v0, 0(v1)` -> `li v0, 1` |
| 382 | Enemies Always Leave Behind Double Health Bonus' |  | code | set_to_unit_group | `set_to_unit_group+0x36c`: `lbu a0, 22(v1)` -> `lbu a0, 1(v1)` |
| 383 | Enemies Always Leave Behind Single Health Bonus' |  | code | set_to_unit_group | `set_to_unit_group+0x374`: `sb a0, 43(s1)` -> `sb a0, 1(s1)` |
| 387 | Enemies Swarm Around You Harmlessly | **Same patch as #384 (Enemies Don't Attack You).** | code | set_now_range | `set_now_range+0x144`: `cop1.s fn=0x34 $f0,$f1,$f0` -> `cop1.s fn=0x1 $f0,$f0,$f0` |
| 388 | Enemies/Allies Are More Offensive | **Same patch as #381 (Enemies / Allies Are More Offensive).** | code | normal_action | `normal_action+0x568`: `andi v0, a0, 0x2` -> `andi v0, a0, 0x1` |
| 389 | Enemy/Allied Bodyguards Get Horses If Officer Starts On A Horse |  | code | set_unit_kind | `set_unit_kind+0x48`: `bne v0, zero, 0x21d7fc` -> `bne v0, zero, 0x21d6f8` |
| 390 | Enemy/Allied Gate Captains, Officers & Normal Troops Get No Bonus' |  | code | set_to_unit_group | `set_to_unit_group+0x364`: `sb v0, 34(s1)` -> `.word 0x00010022` |
| 391 | Enemy/Allied Officers & Normal Troops Get Bonus' After Being Knocked Down |  | code | set_to_unit_group | `set_to_unit_group+0x360`: `lbu v0, 75(s3)` -> `movn zero, zero, at` |
| 392 | Enemy/Allied Officers & Normal Troops Get Only Health Bonus' |  | code | set_to_unit_group | `set_to_unit_group+0x360`: `lbu v0, 75(s3)` -> `lbu v0, 1(s3)` |
| 393 | Enemy/Allied Troops Can Use Musou On Any Difficulty |  | code | set_to_unit_group | `set_to_unit_group+0x3bc`: `bnel v1, zero, 0x21dc00` -> `bnel v1, zero, 0x21dbd4` |
| 396 | Have All Characters |  | data | data 0x3a78cc (read by force_can_select_force) | `0x3a78cc`: `00000000` -> `00000001` |
| 397 | Idiot AI |  | code | unit_algo_one | `unit_algo_one+0x224`: `jal 0x23a290 (leader_algo)` -> `nop`<br>`unit_algo_one+0x238`: `jal 0x23a600 (slave_algo)` -> `nop` |
| 398 | Inf Health - Chang Ban (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1d6879c) |
| 399 | Inf Health - Chang Ban (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1d7e79c) |
| 400 | Inf Health - Chi Bi (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1f074dc) |
| 401 | Inf Health - Chi Bi (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1f1d4dc) |
| 402 | Inf Health - Guan Du (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1d9039c) |
| 403 | Inf Health - Guan Du (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1da639c) |
| 404 | Inf Health - He Fei (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1f37f5c) |
| 405 | Inf Health - He Fei (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1f4df5c) |
| 406 | Inf Health - Hu Lao Gate (1) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1db655c) |
| 407 | Inf Health - Hu Lao Gate (2) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1dccd5c) |
| 408 | Inf Health - Wu Zhang (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1fa72dc) |
| 409 | Inf Health - Wu Zhang (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1fbd2dc) |
| 410 | Inf Health - Y.turban (1) |  | heap | runtime heap | 9 heap writes of 0x1180118 (e.g. 0x1a5f29c) |
| 411 | Inf Health - Y.turban (2) |  | heap | runtime heap | 12 heap writes of 0x1180118 (e.g. 0x1a7429c) |
| 412 | Inf Health - Yi Ling (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1efe0dc) |
| 413 | Inf Health - Yi Ling (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1f140dc) |
| 414 | Inf Mosou - Chang Ban (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1d687a0) |
| 415 | Inf Mosou - Chang Ban (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1d7e7a0) |
| 416 | Inf Mosou - Hu Lao Gate (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1db6560) |
| 417 | Inf Mosou - Hu Lao Gate (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1dcc560) |
| 418 | Inf Musou - Chi Bi (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1f074e0) |
| 419 | Inf Musou - Chi Bi (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1f1d4e0) |
| 420 | Inf Musou - Guan Du (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1d903a0) |
| 421 | Inf Musou - Guan Du (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1da63a0) |
| 422 | Inf Musou - He Fei (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1f37f60) |
| 423 | Inf Musou - He Fei (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1f4df60) |
| 424 | Inf Musou - Wu Zhang (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1fa72e0) |
| 425 | Inf Musou - Wu Zhang (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1fbd2e0) |
| 426 | Inf Musou - Y Turban (1) |  | heap | runtime heap | 9 heap writes of 0x1180118 (e.g. 0x1a5f2a0) |
| 427 | Inf Musou - Yi Ling (1) |  | heap | runtime heap | 10 heap writes of 0x1180118 (e.g. 0x1efe0e0) |
| 428 | Inf Musou - Yi Ling (2) |  | heap | runtime heap | 11 heap writes of 0x1180118 (e.g. 0x1f140e0) |
| 429 | Infinite Arrows |  | data | data 0x33af00 (read by CheckAttack, CheckDispUnit, CheckHitBrokenObject) | `0x33af00`: `00000000` -> `00630000` |
| 430 | Infinite Arrows | **Same patch as #429 (Infinite Arrows).** | data | data 0x33af00 (read by CheckAttack, CheckDispUnit, CheckHitBrokenObject) | `0x33af00`: `00000000` -> `00630000` |
| 431 | Infinite Arrows | **Same patch as #429 (Infinite Arrows).** | data | data 0x33af00 (read by CheckAttack, CheckDispUnit, CheckHitBrokenObject) | `0x33af00`: `00000000` -> `00630000` |
| 432 | Infinite Health |  | heap+unknown | runtime heap | type 3<br>type 3<br>type 3<br>1 heap writes of 0xf4cd (e.g. 0xe56cd8) |
| 433 | Infinite Health - Chang Ban |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1d6879c) |
| 435 | Infinite Health - Chi Bi |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1f074dc) |
| 437 | Infinite Health - Guan Du |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1d9039c) |
| 439 | Infinite Health - He Fei |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1f37f5c) |
| 441 | Infinite Health - Hu Lao Gate |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1db655c) |
| 443 | Infinite Health - Wu Zhang |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1fa72dc) |
| 445 | Infinite Health - Y.Turban |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1a5f29c) |
| 447 | Infinite Health - Yi Ling |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1efe0dc) |
| 450 | Infinite Musou (On Fillup) |  | code | attack_action | `attack_action+0x1b8`: `sh v0, 18(t1)` -> `nop` |
| 451 | Infinite Musou - Chang Ban |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1d687a0) |
| 453 | Infinite Musou - Chi Bi |  | heap | runtime heap | 22 heap writes of 0x1180118 (e.g. 0x1f074e0) |
| 454 | Infinite Musou - Guan Du |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1d903a0) |
| 456 | Infinite Musou - He Fei |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1f37f60) |
| 458 | Infinite Musou - Hu Lao Gate |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1db6560) |
| 460 | Infinite Musou - Wu Zhang |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1fa72e0) |
| 462 | Infinite Musou - Y. Turban |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1a5f2a0) |
| 464 | Infinite Musou - Yi Ling |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1efe0e0) |
| 467 | Must Be On (M) |  | master |  | Action Replay master/hook code (not a memory write) |
| 470 | Stage Select |  | data | data 0x3a78d0 (read by force_can_play_stage) | `0x3a78d0`: `00000000` -> `00000001` |
| 471 | Stage Select | **Same patch as #470 (Stage Select).** | data | data 0x3a78d0 (read by force_can_play_stage) | `0x3a78d0`: `00000000` -> `00000001` |
| 472 | Stage Select | **Same patch as #470 (Stage Select).** | data | data 0x3a78d0 (read by force_can_play_stage) | `0x3a78d0`: `00000000` -> `00000001` |
| 473 | Super Challenge Battle |  | code | set_to_unit_group; normal_action; change_to_normal | `set_to_unit_group+0x360`: `lbu v0, 75(s3)` -> `lbu v0, 1(s3)`<br>`set_to_unit_group+0x3bc`: `bnel v1, zero, 0x21dc00` -> `bnel v1, zero, 0x21dbd4`<br>`normal_action+0x568`: `andi v0, a0, 0x2` -> `andi v0, a0, 0x1`<br>... 4 words total |

### Allied Forces Codes (16)

| # | Name | What it does | Kind | Where | Change |
|---|---|---|---|---|---|
| 434 | Infinite Health - ChangBan | **Same patch as #433 (Infinite Health - Chang Ban).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1d6879c) |
| 436 | Infinite Health - Chi Bi | **Same patch as #435 (Infinite Health - Chi Bi).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1f074dc) |
| 438 | Infinite Health - Guan Du | **Same patch as #437 (Infinite Health - Guan Du).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1d9039c) |
| 440 | Infinite Health - He Fei | **Same patch as #439 (Infinite Health - He Fei).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1f37f5c) |
| 442 | Infinite Health - HuLaoGate | **Same patch as #441 (Infinite Health - Hu Lao Gate).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1db655c) |
| 444 | Infinite Health - Wu Zhang | **Same patch as #443 (Infinite Health - Wu Zhang).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1fa72dc) |
| 446 | Infinite Health - Yellow Turban | Don't play on Yuan Shao's side in Guan Du! **Same patch as #445 (Infinite Health - Y.Turban).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1a5f29c) |
| 448 | Infinite Health - Yi Ling | **Same patch as #447 (Infinite Health - Yi Ling).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1efe0dc) |
| 449 | Infinite Masou - Chi Bi |  | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1f074e0) |
| 452 | Infinite Musou - ChangBan | **Same patch as #451 (Infinite Musou - Chang Ban).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1d687a0) |
| 455 | Infinite Musou - Guan Du | **Same patch as #454 (Infinite Musou - Guan Du).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1d903a0) |
| 457 | Infinite Musou - He Fei |  | heap | runtime heap | 31 heap writes of 0x1180118 (e.g. 0x1f37f60) |
| 459 | Infinite Musou - HuLaoGate | **Same patch as #458 (Infinite Musou - Hu Lao Gate).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1db6560) |
| 461 | Infinite Musou - Wu Zhang | **Same patch as #460 (Infinite Musou - Wu Zhang).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1fa72e0) |
| 463 | Infinite Musou - Yellow Turban |  | heap | runtime heap | 12 heap writes of 0x1180118 (e.g. 0x1a742a0) |
| 465 | Infinite Musou - Yi Ling | **Same patch as #464 (Infinite Musou - Yi Ling).** | heap | runtime heap | 21 heap writes of 0x1180118 (e.g. 0x1efe0e0) |
