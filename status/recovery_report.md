# Phase 0.2/0.3: legacy unit recovery and rebuild

Generated 2026-11-12 by `tools/recover_units.py` (writes `config/units.json`) and `tools/verify_all.py`
(writes `status/ledger.json`, `status/progress.json`). Every count below comes from a fresh compile plus a
`tools/check.py` MATCH. Stored checker JSON was used only to decide which source and profile to try first.

## Result

| | functions | bytes |
|---|---:|---:|
| Checkpoint-074 accepted set (functions.csv `O` at commit 951bdcd) | 1,633 | 306,784 |
| **Rebuilt from source to MATCH** | **1,633** | **306,784** |
| Not reproduced | **0** | 0 |
| Round-1 MATCH records already in the snapshot (accepted at checkpoint 075), also rebuilt | 12 | 2,036 |
| `config/units.json` total | 1,645 | 308,820 |

`python3 tools/verify_all.py` (default: legacy units, this repo's `src/**/*.unit.json`, the SDK-assisted units)
rebuilt 1,063 units (949 legacy, 114 SDK-assisted) in **145 s** on 3 workers. Results: **1,645 exact / 308,820 B**
(equal to the recovered count), **121 exact-macro / 35,632 B** (SDK-assisted, reported separately), 0 failed
claims, 0 failed units, 0 source-drift warnings.

Per group: game C 1,017 exact (228,924 B) + 121 exact-macro (35,632 B) of 1,854; game C++ 628 exact
(79,896 B) of 730; library 0 of 1,120.

## Not reproduced

None. Every one of the 1,633 accepted functions rebuilds to MATCH from one canonical unit.

## MATCH records outside the 1,633

| address | symbol | why it is not in the 1,633 |
|---|---|---|
| 0x213188 | init_light_cof | round-1 record (D689), written after checkpoint 074; rebuilt, exact |
| 0x2134f0 | SetLight | round-1 (D690); rebuilt, exact |
| 0x216b88 | init_gourtex3_tag | round-1 (D688); rebuilt, exact |
| 0x216c58 | init_gourtex_st_tag | round-1 (D688); rebuilt, exact |
| 0x216d30 | init_gourtex_tag | round-1 (D688); rebuilt, exact |
| 0x2170c8 | init_spritex_tag | round-1 (D687); rebuilt, exact |
| 0x221560 | init_unit_group | round-1 (A410); rebuilt, exact |
| 0x221598 | get_army_id | round-1 (A411); rebuilt, exact |
| 0x22ec00 | init_stage_motion | round-1 (A412); rebuilt, exact |
| 0x257c60 | check_can_use_chara_org | round-1 (B charorg); rebuilt, exact |
| 0x2c9d10 | UpdateSpark__9CEffect3D | round-1 (F spark34); rebuilt, exact |
| 0x2c9ee8 | UpdateSmokeObj__9CEffect3D | round-1 (G02); rebuilt, exact |
| 0x20dd48 | StopSectorReadList | config/excluded_matches.json (unproven volatile qualifiers); no unit recorded |
| 0x25f850 | KPuts2 | excluded (FAKEMATCH volatile); no unit recorded |
| 0x28b498 | MMcFormat | excluded (unproven volatile qualifiers); no unit recorded |

Two further MATCH records carry `rejected`/`accepted:false` (D582 g_IntMinMaxClip, D50_990721
game_flow_movie_play). They are ignored, as in checkpoint.py; both functions are exact through other units.
No stored MATCH record disagrees with functions.csv on name or size.

Checkpoint 075 (16:45Z, after the 16:01Z snapshot) accepts 1,696 functions. 51 of them have no MATCH record
in the snapshot because round-1 agents wrote them later (LoadTim2Img, StopActuator, ... Update__6CKzPad; the full
list is the `todo` rows of status/ledger.json whose functions.csv status is `O`). Re-run
`python3 tools/recover_units.py` (no `--snapshot`) once round 1 stops writing; the compile cache in build/recover
makes the re-run take a few minutes.

## How the units were recovered

1. All MATCH records were collected with the checkpoint.py walk (accepted/rejected, inventory agreement,
   exclusions). Each record also keeps its enclosing JSON context (`source`, `object`, `unit`, `flags`,
   `compiler`, `bindings`, compile commands). That context identifies the unit behind the large re-check
   files, for example `slot_A_owned_data_closure_check.jsonl` (247 functions) and `slot_B_owned_data_recheck.json`.
2. Source candidates come first from the context pointers, then from record-file stems (`slot_A111_990721_991111a_check`
   -> `slot_A111`, with `src/` copies before `build/` and `artifacts/` copies), then from every slot source
   that mentions the function's identifier (demangled g++ 2.9 class/method keys, `_GLOBAL_$I$` keyed on its global).
3. Profiles: recorded ones go first (slot profile JSONs incl. `compiler_flags`, B/E profile tables, unit tables,
   recorded compile commands). Then the full matrix runs (3 compilers x 3 assemblers x -G 0/8), ordered by hints
   from file names and from claims/status lines that name the unit (990721, 991111a, G8, -fno-exceptions, nogcse...).
   C++ units also try `-fno-exceptions`. A second pass for leftovers adds -fno-gcse / -fno-strict-aliasing /
   -fno-schedule-insns(2). The relocate mode is taken from the stored record. Bindings files are found by content:
   they must define every `explicit_symbol:` / `explicit_section:` binding the stored record used.
4. A function counts only when check.py, run as a subprocess on the fresh object, prints MATCH for it.
   Canonical unit: the one found from the function's counted record; otherwise the unit with the fewest functions.

Unit profiles (units / functions): 991111+as991111 -G8 C 238/465; 990721+as991111a -G8 C 189/220;
990721+as991111 -G8 C 181/217; 991111 -G0 C 84/237 (+14/178 without --relocate); 990721 C++ -fno-exceptions
-G8 81/88 (as991111a or as991111); 991111-01 frontend 51 units. Extra frontend flags appear in 156 units:
-fno-exceptions 133, -fno-strict-aliasing 17, -fno-gcse 12, -fno-schedule-insns 5, some combined.
923 of 949 units use --relocate and 256 use a bindings file. 62 units build from a copy under artifacts/ or build/
because the slot's src/ has no copy, or a different one. No source was copied or edited, so build/recover_src/
is unused.

## Caveats

- `profile_origin` in units.json: 563 units (895 functions) reproduce with a recorded profile. 386 units
  (750 functions) were found by the matrix search, so their profile is *a* reproducing one and not necessarily
  the historical one. The assembler in particular is often interchangeable. Phase 0.4 should treat those as
  weak evidence. 22 C units carry `-fno-exceptions` from recorded profile flags; cc1 accepts it and it has no effect.
- Sources are built from the live slot worktrees, verified by sha256 against the snapshot copy
  (`source_sha256`, `bindings.sha256`); verify_all warns on drift. Recovery read a snapshot taken
  2026-11-12T16:01Z.
- Root changed tools/check.py, mips_reloc.py, data_verify.py (REL/RELA support) and compile.py
  (2.10-ee-001003-1 assembler) while recovery ran. The final recovery and verify_all runs used the current tools.
- slot_C11.c renames a symbol with an `__asm__("batch.211")` label. It is not an instruction asm block, and it was
  already accepted at 074.
- verify_all also discovers wave units (`--tree DIR`, repeatable; default: this repo). Sources with preprocessor
  directives go through the tree's tools/cc.py, with DW2_EE_TOOLCHAIN pointing at the main toolchain.
  The SDK-assisted units are rebuilt from build/sdk_rebuild/results.json: the sdk_*.h include lines are redirected
  to ee_macros.h in a copy under build/verify. Both are tier exact-macro, so they never count as exact.
  A trial with the six wave worktrees found 3 exact-macro units (w1-m1, w1-m5), all MATCH.
