# DW2 PC port: disc inventory (phase 0 step 1)

Written 2026-11-27 from the US disc (`Dynasty Warriors 2 (USA)`, executable `SLUS_200.79`,
SHA-256 `bf00877b…`). Read-only. Generated numbers come from
`python -I tools/pc_port/disc_inventory.py --bin <track 1> --elf inputs/extracted/SLUS_200.79 --out <json>`,
which reads sector headers and the executable's tables and writes names, ranges and counts only.
Everything marked *guess* is a guess. No game data is stored in the repository.

## 1. Summary

* **Two big archives, no index inside either.** `LINKDATA.BNS` (148 MB) and `BGM.BNS` (67 MB) are
  located once at boot (`InitFilePosInfo` → `sceCdSearchFile` on `gDataFileName[] =
  {"\LINKDATA.BNS;1", "\BGM.BNS;1"}`, result in `gDataSector[2]`). After that every read is
  "sector offset + count" from tables **in the executable**: named `.data` tables, anonymous
  `.rodata` initialisers of local arrays, and literal constants in code (the `RD_SEC`, `SEC`,
  `DW2_SECTOR`, `FRDE_SEC` region macros). File 0 of LINKDATA starts at its sector 0; there is no
  directory. The port's VFS must take these tables from the user's executable, per region.
* **Opened by name:** movies (`\MOVIE\*.PSS;1`), `DATA\SCENE.SDF` and `DATA\LOAD.FTX` (through the C++
  `FU::CFile` class), the IRX modules and `IOPRP153.IMG`.
* **Music is streamed, not sequenced.** `BGM.BNS` holds 19 tracks of 44.1 kHz stereo SPU ADPCM,
  addressed by `msBgmFile[19]` (sector offsets) and played through `KOEIADS.IRX`. No `SCEI SQ`
  (MIDI sequence) data exists anywhere on the disc (byte search of LINKDATA, BGM.BNS and SCENE.SDF).
* **Sound effects and voices** are Sony HD/BD sound banks (HD = `SCEI Vers/Head/Vagi/…` header,
  BD = headerless SPU ADPCM) in LINKDATA: 70 HD headers, tables `msCommon`, `msMenu`,
  `msBriefing` (24), `msEnv` (8 stages), `msFa` (8), `msPl` (28 characters). They are played by
  `KESSOUND.IRX` on the IOP's hardware synthesizer (`MODHSYN`, `kesSndHSyn*` on the EE side).
  This answers plan section 8 step 5: **there is no IOP sequencer to reverse; the port needs an
  HD/BD bank player (programs, split sets, samples, ADSR) driven by the EE's existing calls, plus
  an ADPCM stream player.**
* **Voices exist in four languages.** By hash, the voice-carrying banks (`msPl`, `msBriefing`,
  `msFa`, `msCommon`, `msMenu` bodies) are identical in US and EU and differ in JP, FR and DE.
  Ambient banks (`msEnv`), the 39 character models and `BGM.BNS` are identical in all five regions.
* **Textures are PlayStation-style TIM** (magic `0x10`, 4/8 bpp with CLUT, a few 16/24 bpp),
  battle models are a `"PS2 "` container, the opening-scene engine uses its own `TMD20050` models,
  `TOD20040` motions and FTX texture packs.
* **Track 2 is near-silent CD audio** (`SILENCE.DA`, peak sample ±17), the same size on all five
  discs. *Guess:* outer-edge padding. The game never names it. The port ignores it.

## 2. ISO 9660 file list (US)

Track 1: 276,914 raw sectors. All data files are Mode 2 Form 1.

| LBA | Size (bytes) | File | Type |
|---:|---:|---|---|
| 28–33 | 484–1,584 each | `/INTCAM/INTCAM{2,3,4,6,7,8}.BIN` | camera key data; header `0x51, 8, …` matches camera records in LINKDATA. US disc only, not named in `SLUS_200.79` (*guess:* leftover) |
| 34–435 | 2,929–138,613 | `/MODULES/*.IRX` (20 files) | IOP modules (ELF type 0xff80) |
| 131, 172, 449 | ~83 KB | `/MODULES/IOPRP15.IMG`, `IOPRP151.IMG`, `IOPRP153.IMG` | IOP replacement images. ROMDIR: `RESET ROMDIR EXTINFO SIFCMD FILEIO CDVDMAN CDVDFSV`. Only `IOPRP153` is named by the game |
| 490 | 33,564 | `/MODULES/EZMIDI.IRX` | old COFF-format IOP module (magic `0x0162`), not named by the game |
| 507, 513 | 11,781 / 24,853 | `/MODULES/CDROM/KESSOUND.IRX`, `KOEIADS.IRX` | the sound driver builds the game loads |
| 526–151,742 | 3.1–74.6 MB | `/MOVIE/*.PSS` (17 files) | movies, section 3.5 |
| 156,567 | 3,069,183 | `/SLUS_200.79` | boot executable |
| 158,066 | 57 | `/SYSTEM.CNF` | `BOOT2 = cdrom0:\SLUS_200.79;1`, `VER = 1.10`, `VMODE = NTSC` |
| 158,067 | 33,936 | `/DATA/LOAD.FTX` | FTX texture pack, 1 texture (loading screen) |
| 158,084 | 28,499,968 | `/DATA/SCENE.SDF` | opening-scene data, section 3.4 |
| 172,000 | 66,572,288 | `/BGM.BNS` | music streams, section 3.2 |
| 204,506 | 147,984,384 | `/LINKDATA.BNS` | all game data, section 3.1 |
| 277,064 | 32,616,448 | `/SILENCE.DA` | points into track 2 (CD-DA) |

IRX modules the executable names (`\MODULES\…`): `CDROM\KESSOUND`, `CDROM\KOEIADS`, `MODMSIN`,
`MODMIDI`, `MODHSYN`, `LIBSD`, `PADMAN`, `MCSERV`, `MCMAN`, `SIO2MAN`, plus `IOPRP153.IMG`.
Never named: `CDVDFSV`, `CDVDMAN` (supplied by the IOPRP image), `ILINK`, `ILSOCK`, the
top-level `KESSOUND`/`KOEIADS`, `MODDELAY`, `MODMONO`, `MODSSYN`, `MTAPMAN`, `RSPU2DRV`, `SDRDRV`,
`USBD`, `EZMIDI`. `MODMIDI` is loaded although no sequence data exists (*guess:* the hardware
synth's MIDI-message path, used for note-on/off from the EE).

## 3. Containers

### 3.1 LINKDATA.BNS (72,258 sectors)

No header or index: sector 0 is the first TIM of `tim_file_sec`. Files start on sector
boundaries. A sweep of every sector found these file starts: 222 TIM (147 4bpp+CLUT, 71 8bpp+CLUT,
2 4bpp, 2 16bpp, 2 24bpp), 68 `"PS2 "` models, 70 HD sound-bank headers. Other files have no magic
(offset tables, motion packs, raw ADPCM).

Executable tables found automatically cover **56,787 of 72,258 sectors (78.6 %)**. Entry layout
is `{int sector; int count; int x; int 0}` (16 bytes), except the event and camera tables
(`{sector, count}`, 8 bytes). `count` is in sectors, except in the `ms*File` sound tables, where it
is in bytes. The third word is 0, except in `mov_file_sec` (1,024/3,072), `event_motion_sec` and
`event_mov_sec`, where it is a byte size (*guess*).

Layout in sector order (US):

| Sectors | Content | Tables (entries) | Types |
|---|---|---|---|
| 0x0000–0x05c7 | character textures | `tim_file_sec` (39), `horse_tim` (2) | TIM 8bpp |
| 0x05c8–0x1dcc | character models, each followed by its face motion | `model_file_sec` (39), `face_mot_sec` (39), `horse_model` (2) | `"PS2 "` model; face motion |
| 0x1dcd–0x1e6e | 162 sectors of models not in a table | no table found (*guess:* a code constant) | `"PS2 "` model |
| 0x1e6f–0x3870 | player motion sets, motion and attack data per weapon class | `player_motion_file` (28), `motion_file_sec` (25), `mov_file_sec` (25), `atk_file_sec` (25) | motion packs start with a count (e.g. 0x8b) and an offset table |
| 0x3871–0x3a1d | common and select-screen motions | `DDINIT_COMMON_MOTION_SEC`, `DDINIT_CHARA_MOTION_SEC` (code constants) | motion pack |
| 0x3a1e–0x470a | event (cut-scene) motions | `event_motion_sec` (16), `event_mov_sec` (16) | motion pack |
| 0x470b–0x47cf | weapon textures and models, weapon-trail texture | `weapon_tim`, `locus_tim`, `weapon_mdl_sec` (25) | TIM, `"PS2 "` model |
| 0x47d0–0x48d0 | option-screen models | `OC_GRP_MODEL` (code constant) | `"PS2 "` model |
| 0x48d1–0xb30b | the 8 stages: base, objects, free objects, texture and vertex animation, water (`load_stage_graph_data`'s local tables), plus `gobjFile`, `fobjFile`, `lineFile`, `cobjFile`, `unitLineFile`, `sebFile`, `weatherFile` (8 each) | anonymous `.rodata` @0x3d90c0 (53), @0x3d2980, @0x3cc210 | offset tables. Stage files contain values like 0x68xxxx, which look like **absolute EE addresses** (*guess*; matters for 64-bit, plan section 5.1) |
| 0xb30c–0xc556 | sound banks: HD headers, then BD bodies | `msCommon`, `msMenu`, `msBriefing`, `msEnv`, `msPl`, `msFa` `Hd`/`Bd` | HD `SCEI…`; BD raw SPU ADPCM |
| 0xc557–0xe454 | more BD bodies (menu, briefing) | `msMenuBdFile`, `msBriefingBdFile`; 0xdc71 (481) and 0xdfab (815) not in a table | SPU ADPCM. *Guess:* event or briefing voices read through code constants |
| 0xe455–0xe50b | per-stage AI, map and group data, minimap TIMs | `algo_file_sec` (40), `map_file_sec` (9) | offset tables, TIM 4bpp |
| 0xe50c–0xec7b | 2D screens: title, character and stage select, stage stills and fog, events, gate and stage events, win/lose cameras | `ststill_file_sec`, `stfog_file_sec`, `_nStgEve`, `_nGateEve`, `_nCmnEveCam`, `_nCmnEveCsv`, `_nWinCam`; code constants (`TITLE_ReadData`, `CSEL_TIM_SECTOR`, `SSEL_*`) | TIM, camera records |
| 0xec7c–0x11a41 | 11,718 sectors: option-screen pack (`OC_SECTOR`), ending logo and stills, stop-message and stage-title text images (`SMES_SEC_*`, `STGTL_SEC_*`), game over, main sprites, memory-card icons (`lkpos`) | code constants only | mostly embedded TIM. **Text drawn as images lives here and is region-specific** |

Region notes: LINKDATA sizes are JP 148.3 MB, US 148.0, EU 143.9, FR 151.9, DE 151.4. The source
already carries per-region sector constants for the code-addressed files. The character TIMs
are identical in JP and US and in the three PAL discs, and differ between the two groups.

### 3.2 BGM.BNS (32,506 sectors)

19 tracks. `msBgmFile[19]` gives each track's start sector. `gBGM_Num[stage][side]` picks the
battle track. Each track starts with a one-sector header
`{0x800, 44100, 2, 0x10, n}`: header size, sample rate, channels, *guess:* interleave unit, and
`n` = ADPCM blocks per channel (n × 16 B × 2 ch ≈ track bytes). The SPU ADPCM data follows.
Tracks run 5–133 s. The file is identical in all regions.

### 3.3 Sound banks (inside LINKDATA)

| Table | Banks | HD sectors | BD sectors | Regions |
|---|---:|---:|---:|---|
| `msCommonHd/Bd` | 4 | 10 | 312 | 4 variants (JP, US=EU, FR, DE) |
| `msMenuHd/Bd` | 6 | 13 | 1,229 | 4 variants |
| `msBriefingHd/Bd` | 24 | 26 | 8,779 | 4 variants (briefing narration) |
| `msEnvHd/Bd` | 8 | 8 | 2,065 | identical everywhere (stage ambience, one per stage) |
| `msFaHd/Bd` | 8 | 37 | 1,247 | 4 variants |
| `msPlHd/Bd` | 28 | 28 | 948 | 4 variants (one per playable character) |

The menu, common and briefing tables reuse the same first HD/BD pair (0xb30c/0xb37b) as entry 0.

### 3.4 DATA/SCENE.SDF and DATA/LOAD.FTX

The opening/intro scene engine (`CScene00`, `CSceneManager`, `CSdfReader`, C++) opens `SCENE.SDF`
by name and loads only the entries its `bUse*` flags select (`CreateLoadingRange` merges them
into contiguous reads). The index is again in the executable: `g_sdfTexInfo` (57),
`g_sdfModelInfo` (87), `g_sdfMotionInfo` (318), `g_sdfUserDataInfo` (22), each `{sector, sectors}`.

| Kind | Entries | Sectors | Magic |
|---|---:|---:|---|
| textures | 57 | 3,641 | FTX pack: `{count, ?, offsets…}`, then GS register sets (TEX0 and others) per texture |
| models | 87 | 5,650 | `TMD20050` |
| motions | 318 | 4,588 | `TOD20040` |
| user data | 22 | 37 | no magic |

`LOAD.FTX` is a one-texture FTX read by `SetupOpeningTexture` through `CTextureManager::AddTextureFromFTX`.
SDF is 28.5 MB in JP and US, 27.1 MB in the PAL discs.

### 3.5 Movies (MOVIE/*.PSS)

17 files on the US disc (`OPENING`, `OMEGA`, `TITLE`, `ENDING`, `STAFF`, `KOEILOGO`,
`ADDMOV01`–`11`). The PAL discs add `PALLOGO.PSS`. Each is an MPEG-2 program stream: video
stream 0xe0, 640×480, 30 fps (frame-rate code 5), nominal 4.5 Mbit/s; audio in private stream
0xbd with an `SShd` header `{0x18, type 0x10 (SPU ADPCM), 44100 Hz, 2 ch, 0x20}`. Sizes differ
slightly between regions (*guess:* re-encodes or dubbed audio; not compared further).

### 3.6 IRX and IOPRP

See section 2. The decomp does not cover these. The port re-implements their EE-facing RPC
behaviour (plan section 8) and never loads them.

## 4. Other regions (listings and headers only)

| | JP | US | EU | FR | DE |
|---|---|---|---|---|---|
| Files | 50 | 57 | 51 | 51 | 51 |
| Extra files | `KANJI.BIN`, `KNJPAL.CLT` (font, read by name in `KPutsInit`) | `INTCAM/*`, `EZMIDI.IRX` | `PALLOGO.PSS` | `PALLOGO.PSS` | `PALLOGO.PSS` |
| No `IOPRP15/151.IMG` | yes | | | | |
| `BGM.BNS` | same | same | same | same | same |
| `LINKDATA.BNS` (MB) | 148.3 | 148.0 | 143.9 | 151.9 | 151.4 |
| Voice banks | JP | EN | = US | FR | DE |
| Track 2 (CD-DA) | 37.8 MB, same size | same | same | same | same |

`USBD.IRX` differs only on JP. Every disc has the same two-track `.cue` layout (`MODE2/2352` data,
`AUDIO` track 2).

**What this means for the port's language settings (plan section 9.1):** audio language can be
chosen from four voice sets (Japanese, English, French, German) by serving the sound-bank and
movie files from that region's LINKDATA and MOVIE folder. Text is partly code (the region units)
and partly images inside each region's LINKDATA (the 0xe50c–end block). So the text language must
also select that region's LINKDATA for the 2D block, through that region's sector constants.

## 5. Open points for later phases

1. The 15,471 sectors that no table covers are read through code constants. A full list needs
   the per-call-site sector arguments (part of the SDK and data boundary work, phase 0 steps 2
   and 6).
2. Confirm that the 0x68xxxx words in stage files are absolute EE pointers, and find which loader
   relocates them.
3. HD/BD bank internals (program and sample counts) and the KESSOUND RPC command layout belong to
   plan section 8 step 1.
4. `LINKDATA` contains one `SShd` string outside the movie files. Where it is and what uses it are
   not yet known.
