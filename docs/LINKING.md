# Linking the recovered DW2 code

The link stage targets the current Japanese executable, `SLPM_620.05`. It uses
the existing source files, unit profiles, checker, and accepted-function ledger.
It does not change matching sources, compiler defaults, or progress accounting.
The user's request to begin linking supersedes the older objects-only scope.

## Run locally on Windows

The existing Debian build guest supplies the pinned Linux tools. Start it if
needed, then run from the `decomp` directory in PowerShell:

```powershell
& ..\local-runtime\Start-Dw2BuildGuest.ps1
.\docs\local\run_link_build.ps1 -GuestSource 'wt/mainscratch' -GuestCache 'dw2-cache/main' -BuildArguments @('--out','build/link','--jobs','6')
```

`-GuestSource` must be a guest checkout with the current runtime links (`wt/mainscratch` has every pinned
compiler variant and a current `build/sdk_rebuild`; the old default `decomp` lacks the 1104/easm/edetach
variants). Do not redirect the script's streams (`*>&1`) in Windows PowerShell 5.1: ssh's stderr becomes an
error record and the wrapper stops. The ledger the run selects from is refreshed only by a full proof.

The wrapper captures the **current working-tree contents**, including local
edits, into a fresh guest checkout. It does not replace either existing checkout.
Only ignored reference/toolchain directories are shared with the guest's
existing installation. Compilation and linking outputs are isolated per run.
The source archive, snapshot hashes, logs, run information, and retrieved outputs
are kept under `artifacts/link-runs/<run-id>/` on this PC.

To exercise a smaller selection first:

```powershell
.\docs\local\run_link_build.ps1 -BuildArguments @('--out','build/link','--limit','15')
```

To prepare an isolated snapshot without building:

```powershell
.\docs\local\run_link_build.ps1 -PrepareOnly
```

## Run within a restored Linux checkout

```bash
python3 tools/link_build.py --out build/link-run-001 --jobs 3
```

Output directories must be new or empty. A later run never deletes or overwrites
an earlier result. `--address 0x201d70` selects one accepted function; repeat it
for several. `--group game_c` selects a source category. `--plan` resolves the
selection without compiling. The default selects all accepted ledger entries,
including plain C/C++, reviewed macros, and original assembly, with separate
coverage totals for each tier.

If a selected source fails compilation or fresh verification, the default build
fails. The explicit `--allow-partial` option permits a partial integration while
retaining original bytes for those failed units. Such a run reports `partial`
and exits nonzero; it is not presented as a complete selected-source build.

## What is linked

1. Rebuild the source unit that owns each selected function, using its existing
   profile through `verify_all.build`. Existing cached object claims are not
   accepted as proof.
2. Run the existing `check.compare` implementation with the original function
   address and the unit's grounded bindings. Both code and referenced owned
   data must pass its exact comparison.
3. Construct a relocatable function object from the freshly compiled instruction
   bytes. Its checked MIPS relocations become explicit-addend RELA records.
   Only relocation fields are cleared; all opcode and other instruction bits
   come from the compiler object. Reference instruction bytes are never used to
   construct these inputs.
4. Use global synthetic address symbols to avoid collisions between independently
   compiled file-local symbols. Included functions define their own symbols;
   remaining dependencies use original addresses already resolved by the checker.
   GP-relative addends retain the checker's validated original input-GP adjustment.
   The normalized objects have zero input GP, and the linker script sets `_gp`
   explicitly to the reference value.
5. Run the pinned **GNU ld** on those objects at their original virtual addresses.
   The linker performs the relocations. Check the resulting symbol addresses,
   symbol sizes and every function byte against the reference again.
6. Insert only those verified GNU-linked function ranges into the original ELF
   layout. Retain other code, original data, headers, and debug information.
   Compare the resulting executable in full against the original.

### Header-inline copies

GCC 2.9 emits a static copy of an inline header function in each C++ unit that needs one out of
line. The original's `.mdebug` lists 332 such procedures (26,760 bytes: `PtrArray.hpp`
`FreeAll`/`DeleteAll`, `CTexture` destructors, `MEMFREE`, `CMatrix`/`CVector` helpers, `__tf*`)
that have no symtab entry and are not `functions.csv` rows. `tools/inline_copies.py` writes them to
`config/inline_copies.json` with the address of the one same-named inventory row. When that row is
selected, its unit's compiled function is checked again at every copy's address (relocations and
owned data exactly as `check.compare` does; one `__tf7CCamera` copy carries an explicit binding to
its own unit's type-name literal) and linked there. Copies are reported under `inline_copies`, apart
from the inventory tiers; `--no-inline-copies` keeps their original bytes.

### Region builds (US)

`--region us` links the US executable `SLUS_200.79` (`config/regions/us/region.json`, SHA-256
`bf00877b182803d77ad27f524f27746e5e1187d577973dfb4af5c2b43cbf5abd`) from the same source tree. It selects
the exact rows of `status/us/ledger.json` (US addresses; region-only units included, ownership and
exclusions by the Japanese key as `verify_all.py --region` keys them), compiles every unit with
`-D DW2_REGION=1` through `verify_all.build`, and checks each function at its US address with the
bindings `verify_all.py --region us` derives (`verify_all.region_unit_bindings`: Japanese bindings
re-based, then the sidecar's `bindings_us`; written to `region_bindings/` in the run output). The US
header-inline copies are `config/regions/us/inline_copies.json` (`tools/inline_copies.py --region us`):
the same 332 name/file pairs as Japan at US addresses, with the `__tf7CCamera` copy at `0x2f7450`
bound to its own literal (`.rodata + 0x11938`). The output is `SLUS_200.79` and is compared in full
with the US original. `--address` takes US addresses. Without `--region` nothing changes: the JP
`--plan` selection is byte-identical. `run_link_build.ps1` shares `inputs/extracted/SLUS_200.79`
when the guest source checkout has it; pass `--region us` in `-BuildArguments`.

Rehearsal 2026-11-26 at US 3,732/3,737 (branch `main-uslink`, guest `wt/s5`, `--allow-partial` not
needed): all 2,584 units rebuilt and passed, GNU ld linked 3,732 functions (1,196,360 bytes, 99.55%:
3,070 plain, 457 macro, 205 asm) plus the 332 US copies (26,760 bytes), and the rebuilt `SLUS_200.79`
equals the original (SHA-256 above, 0 differing bytes; all 4,064 linked ranges equal
`linked_functions.elf` and the original). Retained `.text`: 1,808 all-zero padding ranges (7,244 bytes,
at most 12 each) and the 5 open rows (5,428 bytes, plus 24 adjacent padding bytes).

Normalization handles relocation-table pairing across function boundaries and
legacy local-GP biases without changing the shared checker. A validated legacy
LITERAL relocation is represented as equivalent GPREL16 with the already
adjusted explicit addend. Unsupported or conflicting relocations fail closed.

Official US link 2026-11-27 01:03Z at 3,737/3,737 (run link-20261127-010306-8675076c, main 59353c5a, status verified):
rebuilt SLUS_200.79 SHA-256 bf00877b182803d77ad27f524f27746e5e1187d577973dfb4af5c2b43cbf5abd, identical to the original.
3,737 functions (1,201,788 B) + 332 inline copies from source; independent check (local-runtime/link/verify_link.py ORIG OUTDIR
SLUS_200.79): 0 differing bytes, 4,069 linked ranges equal to the original, retained .text non-zero ranges 0 (zero padding only).
Data, VU, headers and debug sections are still copied from the original, as for JP.

Official EU link 2026-11-27 06:52Z at 3,737/3,737 (run link-20261127-065211-542ea17d, main c8e40b51 + LF fix, status verified):
rebuilt SLES_500.57 SHA-256 189d8b4713341b0226da3edf9a4efc0fd82f327e55ed83f5186e246adf994b7c, identical to the original.
3,737 functions (1,203,488 B) + 336 inline copies (26,796 B, config/regions/eu/inline_copies.json); independent check
(verify_link.py ORIG OUTDIR SLES_500.57): 0 differing bytes, 4,073 linked ranges equal to the original, retained .text non-zero
ranges 0. `run_link_build.ps1` shares SLES_500.57/58/59 (092d5e91). The first attempt (link-20261127-064455-ed9b849e) failed one
unit, EU control_cont_proc (.rodata section_ranges at 0x3d6108 checked against the section alignment 16): link_build --region did
not set verify_all.REGION, so build() kept no assembly for units whose only section_ranges are in a region sidecar (fixed c8e40b51).

Official FR and DE links 2026-11-27 08:31Z / 08:37Z at 3,737/3,737 each (main 07e9195f, proof base cd983691, status verified):
FR run link-20261127-083110-50ebf051 rebuilt SLES_500.58 SHA-256 1749ca34dbfd0712dbda5c46a72894fb9006e4187e4c80f665ec0608524fdb28 and
DE run link-20261127-083706-087cd7f5 rebuilt SLES_500.59 SHA-256 a28e41c57936bb1028c5ca1df819000521a6020966cbc8aba031ca744ee18e22, both
identical to the originals: 3,737 functions + 336 inline copies (26,796 B) each; verify_link.py: 0 differing bytes, 4,073 linked
ranges equal, retained .text non-zero ranges 0. All five executables (JP, US, EU, FR, DE) now link SHA-identical from source.

## Outputs and accounting

The official 100% link was verified on 2026-11-26 (run `link-20261126-212327-14877cb3`, main
`2d870256`, after the full proof of `f751caa7` reached 3,704/3,704; guest runtime `wt/mainscratch`).
All 2,537 selected source units rebuilt and passed fresh checking, and GNU ld linked all **3,704**
inventoried functions, 1,183,728 bytes (100% of inventoried function bytes): 3,040 plain C/C++,
459 with reviewed macros and 205 original-assembly functions, plus the **332 header-inline copies**
(26,760 bytes). All 20 link tests passed on Linux. The integrated executable matched the reference
SHA-256 exactly, and no function bytes are retained (`retained_function_bytes` 0).

An independent check of the outputs confirmed that every one of the 4,036 GNU-linked ranges
(1,210,488 bytes) equals both `linked_functions.elf` at its address and the original at its file
offset, and that the whole rebuilt file differs from the original in 0 bytes. `.text` (1,217,768
bytes) is 1,210,488 bytes GNU-linked source plus 7,280 retained bytes in 1,809 ranges that are all
zero (alignment padding, at most 44 bytes each). Everything else is still reference-backed: the ELF,
program and section headers, `.vutext` (VU microcode), `.text_nop`, `.data`, `.vudata`, `.rodata`,
`.gcc_except_table`, `.lit4`, `.sdata`, `.reginfo`, `.mdebug`, `.stab`/`.stabstr`, the `.DVP`
overlay sections and `.symtab`/`.strtab` (1,696,632 bytes in all). `linked_functions.elf` SHA-256:
`6d7c363692110a19635124a9e4a0469214553d20dd47bfe6a9fff1f958e6f13b`.

The first full integration (2026-11-18) linked 3,372 functions (803,244 bytes) and matched the same
hash. The source snapshot, detailed report, link map, and executable are saved locally under
`artifacts/link-runs/`; `reports/linking-latest.json` (ignored by git) points to the latest verified
run. The snapshot archive records the exact source contents used without overwriting concurrent
working-tree edits.

| File in the run output directory | Meaning |
| --- | --- |
| `SLPM_620.05` | Original-layout executable containing the verified GNU-linked code ranges |
| `linked_functions.elf` | Real GNU ld output for the recovered function subset; **not a standalone bootable game image** |
| `functions.ld`, `linked.map` | Exact function placements, dependencies, and GNU link map |
| `fragments/*.o` | Relocatable inputs derived from freshly compiled function bytes |
| `obj/` | Original freshly compiled source-unit objects |
| `objects.json` | Source hashes, compilation outcomes, fresh checker evidence, and fragment hashes |
| `layout.json` | Every executable-file range labeled `gnu_linked_source` or `retained_reference` |
| `report.json` | Result state, hashes, source coverage, tier totals, failures, and retained-byte counts |
| `plan.json` | Exact ledger entries and source units selected for this run |
| `linker.log`, `linker_version.txt` | Link diagnostics and version evidence |

`verified` means every selected unit passed fresh checking, GNU ld linked the
selected functions, their linked bytes matched, and the integrated image matched.
An identical integrated image does **not** establish a fully decompiled game:
data, VU code and metadata still come from the reference. Source-owned data
is verified by the existing checker but remains reference-backed in this first
link stage. Replacing those retained data ranges is separate future work.

The reference SHA-256 must be:
`e78b7c84f80a598af2366556139f2e0460dba63b6aed224aa785e91ec46a025e`.
Original inputs are never modified. This link build does not repack a disc,
launch an emulator, update `status/ledger.json`, or promote nonmatching code.

## Tests

The new regression tests are independent of the old fixture scripts that run
work at import time:

```powershell
python -m unittest discover -s tests -p test_link_build.py -v
```

They cover ELF symbol metadata, relocation field/addend preservation, legacy
GP/LITERAL normalization, exact placement and comparison, overlap rejection,
and retention of untouched image bytes. Real GNU ld builds provide the separate
integration check that normalized relocations resolve to the expected bytes.

## Data stage (`--data`, PC port phase 1)

`--data` also links proven data: the function objects' owned data plus every `src/**/_data.c`, which
`tools/data_check.py` proves symbol by symbol. These are ET_REL fragments placed at their original
addresses by GNU ld, and the whole image is compared as before. The report adds `data_units`,
`data_pieces` and `data_sections` (linked, retained and retained non-zero bytes for `.data`, `.rodata`,
`.sdata` and `.lit4`). JP run `link-20261127-172446-71d04c74` and US run `link-20261127-171712-fe1f6768` (`--region us --data`, 2026-11-27) are verified SHA-identical,
with 0 non-zero retained bytes in all four sections (only alignment padding is retained). Details: `docs/pc_port/phase1_data.md`.
