# DW2 other-region port: measured diff and time estimate

Date: 2026-11-19. Baseline: JP `SLPM_620.05` (sha256 e78b7c84…, identical to the decomp's reference), 3,704 functions /
1,183,728 code bytes from `status/ledger.json`. Method: read-only, executables pulled from the five disc images on the host;
nothing written to the repo or VM. Numbers and conclusions only, no game data.

## Executables

| Region | Boot ELF | SYSTEM.CNF VER | .text bytes | Functions in symtab |
|---|---|---|---|---|
| Japan | SLPM_620.05 | 1.20 | 1,217,768 | 3,704 |
| USA | SLUS_200.79 | 1.10 | 1,235,816 | 3,737 |
| Europe (EN) | SLES_500.57 | 1.00 (PAL) | 1,237,544 | 3,737 |
| France | SLES_500.58 | 1.00 (PAL) | 1,238,184 | 3,737 |
| Germany | SLES_500.59 | 1.00 (PAL) | 1,237,992 | 3,737 |

All four Western ELFs are unstripped (full `.symtab` and `.mdebug`), same section layout as JP, same function order
(10 order inversions JP→US, 0 within the PAL builds). Per-region ledgers and address bindings can be generated
automatically from each symtab. No overlays: `.vutext`/`.vudata` (VU microcode) and the DVP overlay blocks are
byte-identical in all five. IRX modules: all 22 shared modules are byte-identical across regions except `USBD.IRX`
(JP differs from the others); the US disc adds `EZMIDI.IRX`. The decomp does not cover IRX, so no impact.

## Function-by-function diff

Classes: *identical* raw bytes; *address-only* = every differing word is a relocation to the same symbol+offset
(j/jal targets, lui/lo pairs, gp-relative), or to unnamed data such as string literals that moved; *operand* = same
instruction sequence, some non-address immediates changed (constants, struct offsets); *small/moderate/structural* =
masked instruction-sequence similarity ≥90% / 60–90% / <60%.

Functions (bytes):

| Class | JP→US | US→EU | EU→FR | EU→DE | (JP→EU direct) |
|---|---|---|---|---|---|
| identical | 755 (54.0 KB) | 694 (46.8 KB) | 934 (88.6 KB) | 928 (88.4 KB) | 691 (46.4 KB) |
| address-only | 2,589 (878.3 KB) | 2,636 (856.9 KB) | 2,688 (1,010.8 KB) | 2,681 (1,003.8 KB) | 2,476 (752.5 KB) |
| **unchanged code total** | **3,344 (932.3 KB, 78.8%)** | **3,330 (903.6 KB, 75.2%)** | **3,622 (1,099.5 KB, 91.4%)** | **3,609 (1,092.2 KB, 90.8%)** | 3,167 (798.9 KB, 67.5%) |
| operand/constant | 152 (78.6 KB) | 171 (114.0 KB) | 97 (89.4 KB) | 107 (91.1 KB) | 193 (88.2 KB) |
| small edit | 46 (66.5 KB) | 69 (83.0 KB) | 1 (0.9 KB) | 2 (3.3 KB) | 76 (110.9 KB) |
| moderate edit | 89 (58.8 KB) | 115 (85.7 KB) | 13 (10.8 KB) | 17 (16.1 KB) | 150 (123.1 KB) |
| structural | 62 (39.0 KB) | 47 (15.0 KB) | 4 (2.9 KB) | 2 (0.8 KB) | 102 (53.2 KB) |
| removed | 11 (8.6 KB) | 5 (0.5 KB) | 0 | 0 | 16 (9.5 KB) |
| new | 44 (20.7 KB) | 5 (1.8 KB) | 0 | 0 | 49 (22.8 KB) |

The builds form a chain: JP → US → EU(EN) → FR and DE. EU is much closer to US than to JP, and FR/DE each differ
from EU only in a few menu TUs (FR vs DE also differ from each other: 64 operand + 24 edited functions).

Where the changes are:
- **US:** 83% of changed bytes sit in 10 TUs: `047_option`, `060_briefing`, `046_situmes`, `044_kanji` (text engine
  reworked for Latin text: word wrap `tango_tani_kaigyou`, `KPutsDotStrLen`, `mojidumewx`), `050_memcard`, `053_ending`,
  `054_charsel`, `068_stgclear`, `016_comalgo`, `026_unitalgo`. The 44 new functions are mostly a mid-battle
  save/continue feature (`save_comalgo`/`load_comalgo`, `MMcSave2Game*`, `MMcLoad2Game*`, `Mc2Ext*2048`, `continue_*`),
  many of them close clones of existing memcard functions. Operand changes are largely shared header facts
  (e.g. one work struct grew by 0x78 bytes and shifts offsets in 10+ functions; text widths 0x100→0x80).
- **EU from US:** PAL/timing and language plumbing: `021_frame`, `010_motion`, `004_view`, `025_dispunit`
  (many JP exact-macro functions), `044_kanji` (`KWindow*` each gain one instruction), `047_option`, `060_briefing`.
  Top 25 TUs hold 81% of changed bytes.
- **FR/DE from EU:** 23 TUs; `060_briefing`, `054_charsel`, `047_option`, `068_stgclear` hold ~80%.

Of the US changed bytes, 97.7 KB sit in functions that are still nonmatching in JP today; the estimate assumes JP
reaches 100% first.

Owned data also differs (named objects only): JP→US has 155 KB of new data objects, 74 KB size-changed and 49 KB
content-changed (localized text and tables); EU→FR has 26 KB content-changed, no new objects. This is extraction work,
not matching.

## Toolchain evidence

- Same compiler/assembler builds. Of the 61 JP-exact functions that need the reconstructed `990721-divnop`,
  `991111-01-swap` or `990721-shortloop` profiles, 54 are identical or address-only in US and 51 in EU; the rest are
  functions whose source changed. The short-loop NOP, div NOP and branch-swap patterns are therefore present
  byte-for-byte, so the JP per-TU profiles carry over unchanged.
- Same GCC/newlib build (`/usr/local/sce/ee/gcc/build/...`, libgcc2/frame/cp sources) in all five.
- SDK: libgraph/dma/ipu/pkt/mpeg/mc/pad 1510 in all five. libcdvd and libkernl are **1510 in JP/US and 1530 in
  EU/FR/DE**. US library code is otherwise unchanged (0.5 KB operand); EU library code has ~5 KB of changes from the
  1530 libs, a handful of SDK functions to rematch.
- Different build hosts (JP `/home/asuzuki/act3`, US `/home/tsuji/work/ps2`, EU `/HD/home2/morinaka/pale|palf|palg`).
  This only matters if path strings are owned data.

## Time estimate (after JP is at 100%)

Model, in session-hours (one matching session for one hour), then divided by 5 for wall-clock with five sessions:
address-only = 0 (one full proof); operand = 5 min/function (mostly shared header edits); small edit = 10 min +
bytes at 10 KB/h; moderate = 10 min + bytes at 5 KB/h; structural and new = 15 min + bytes at 3 KB/h (fresh matching
with JP siblings to crib from). For comparison, the current JP tail runs at about 8.5 KB/h across all five sessions
(scoreboard 10:02–11:03 UTC today) on the hardest remaining functions.

| Region | Infra + data + proofs | Code changes | Session-hours | **Wall-hours, 5 sessions** |
|---|---|---|---|---|
| USA (first) | 18 (region build/ledger/link 10, data 6, proofs 2) | 101 | ~120 (range 80–170) | **~25–35** |
| Europe (from US) | 11 (incl. SDK 1530 libs 3) | 89 | ~100 (range 60–140) | **~20–28** |
| France (from EU) | 5 | 15 | ~20 | **~5–6** |
| Germany (from EU) | 5 | 16 | ~21 | **~5–6** |
| **All four** | | | **~260** | **~55–75** |

The wall-hour figures run higher than session-hours/5 because the changes concentrate in a few large TUs
(`044_kanji`, `047_option`, `050_memcard`, `060_briefing`), and sessions own whole TUs. `044_kanji` alone is about
20 session-hours for US. Splitting those TUs by function would bring US toward ~24 wall-hours.

Biggest uncertainties: (1) the EU number could shrink a lot if the PAL timing edits come from a few shared macros or
constants, which is worth checking first; (2) owned-data handling depends on how JP sources express tables (generated
includes are cheap, hand-written initializers are not); (3) any JP functions that end as toolchain-blocked stay
blocked in every region, since they are address-only there.

## Project structure that supports it

- One source tree; `include/region.h` with `DW2_REGION` = JP/US/EU and `DW2_LANG` = EN/FR/DE for the PAL builds.
  Guard regional code as a chain (`#if DW2_REGION >= REGION_US`), since each build derives from the previous one.
  Struct-layout changes go in the shared headers under the same guards.
- Key functions by symbol name (plus occurrence index for static duplicates), not address. Generate
  `config/<region>/` bindings and `status/<region>/ledger.json` + progress from each region's symtab. The unit sidecars
  keep their JP compile profile (shown to carry over) and gain an optional `regions` list.
- `check.py` / `verify_all.py` / the link stage take `--region`. A full region proof is the address-only 79–92%
  passing with no source edits, so run that first as a sanity gate.
- Owned data per region from that region's ELF, kept outside Git like the JP reference; localized tables as
  generated per-region includes.
- Feed the region diff (class, JP source path, diffing words) into the existing claim/queue tooling as the work
  queue. Start once JP shared headers are frozen; JP header churn would invalidate region proofs.
