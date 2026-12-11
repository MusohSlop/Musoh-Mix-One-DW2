# Checker extension 3: per-range section bindings (`section_ranges`)

Branch `tool/checker3`. Defaults are unchanged. A bindings file without `section_ranges` behaves exactly as before, byte for byte. The strict relocation-free check still applies unless `--relocate` is given. Every new path fails closed.

## Gap
- A unit's object has one `.rodata` / `.sdata` / `.lit4` section of each kind. A `sections` binding places that whole section at one original base, so all of its literals are contiguous.
- Some original files interleave one function's literals with other functions' data. A single-function unit then cannot be checked, because no single offset fits all of its literals:
  - **set_sh_moji** (060_briefing, score 12): three `.sdata` strings. The candidate holds them at .sdata+0/8/16; the original has them at 0x3bc350, 0x3bc368 and 0x3bc2a0.
  - **BobjCont** (058_mobcon, score 16): `{20,20,20,1}` at .rodata+0 is 0x3aee40, a constant-pool entry shared with SetFragment. The jump table at .rodata+0x10 is 0x3aee70. FragmentCont's jump table lies between the two.

## Binding format
```json
{"section_ranges": {".sdata": [
   {"offset": "0x0",  "size": "0x8", "address": "0x3bc350"},
   {"offset": "0x8",  "size": "0x8", "address": "0x3bc368"},
   {"offset": "0x10", "size": "0x4", "address": "0x3bc2a0"}]}}
```
- `offset` and `size` describe a sub-range of the named object section. `address` is that range's original address.
- Numbers can be integers or strings with a `0x`/decimal prefix.
- A file may combine `section_ranges` with `symbols` and with `sections` entries for other sections.

## Semantics
1. **Code relocations.** For a relocation against a symbol S defined in a ranged section, take its full addend A: the in-place or RELA addend; for REL HI16, the AHL from its paired LO16 in table order; for a local GPREL16/LITERAL, plus the object's input GP. The target is D = S.st_value + A. It must lie in a range R, and the relocation resolves to
   **V = R.address + (D − R.offset)**.
   The REL/RELA formulas are otherwise unchanged: they use S' = R.address − R.offset + S.st_value.
2. **Owned data** (`data_verify`). Once the function reaches a ranged section, every one of its ranges is an owned-data row. Each range's bytes are patched with the R_MIPS_32 words that lie inside it, then compared with the original bytes at R.address. Rows carry `range_offset`. Bytes outside every range are not compared and are not relocated; condition (d) below ensures no relocation targets them.
3. **Named symbols** in a ranged section bind through their range too. A global symbol, or one bound explicitly under `symbols`, must have exactly that address in the original. The target of such a relocation must also stay inside the range that holds the symbol itself.

## Validity conditions (otherwise INVALID)
These are checked once per bindings file, in `mips_reloc.section_ranges()`. Let X be the object section and B its boundary set:
- 0 and sh_size;
- the start and end of every named NOTYPE/OBJECT symbol defined in X;
- every relocation target D into X, from every relocation table of an allocated section of the object. This covers code of every function and data words, not just the selected function.

The conditions:
- **(a) Section.** X has a unique name, is allocated, non-executable and PROGBITS/NOBITS, and is not also listed under `sections`. A list that is empty or malformed is rejected, and so is a range with keys other than exactly offset/size/address.
- **(b) Range bounds.** 0 ≤ offset, size > 0 and offset + size ≤ sh_size. No two ranges overlap in the object, and no two share original bytes.
- **(c) Alignment and placement.** `address ≡ offset (mod sh_addralign)`. Every object in the range therefore keeps the alignment the compiler assumed. [address, address + size) must lie inside one allocated, non-executable original section **of the same name**.

  *Per-range alignment from the assembly (11-27).* sh_addralign is the largest alignment of anything in the section, so a range holding only an 8-aligned object of a 16-aligned section (control_cont_proc's EU string at 0x3d6108, next to a `.align 4` jump table) was refused although the compiler only asked for 8. With `check.py --asm` (the object's `compile.py --keep-asm` assembly; verify_all and link_build keep and pass it only for units whose bindings for the checked region use section_ranges) the modulus becomes A: `mips_reloc.asm_alignments` reads, per data section, the largest `.align`/`.p2align` (2^n) or `.balign` (n) since the previous data directive in front of each label, and `range_alignment` takes A = the largest of those for the named object symbols in the range. A is used only when the range starts at a named symbol, every relocation target into the range lies inside a named symbol's [value, value + size), and each of those symbols has a label in that section of the assembly; otherwise A = sh_addralign, today's rule, and without `--asm` nothing changes. The escaping-edge alignment in (e) keeps sh_addralign. Tests: `tests/test_section_ranges.py` part 3 (`asm:*`: MATCH with the assembly, INVALID without it, with a `.align 4` assembly and for a range that also covers the unnamed table).
- **(d) Coverage.** Every relocation target into X lies in some range, so a reference into an unbound part is rejected. A load/store that reaches its target through %lo/%gp_rel/LITERAL must access bytes [D, D + width) inside the same range. The width is 1/2/4/8/16 for lb…lq, lwc1/ldc1 and lqc2.
- **(e) Whole objects.**
  - Both edges of every range are in B.
  - No sized named symbol has an edge strictly inside it.
  - **Discontinuity edges.** Ranges that are adjacent in both the object and the original are merged first. Each remaining edge strictly inside X must be one of:
    - a named-symbol start or end;
    - the target of an escaping reference (addiu/daddiu %lo/%gp_rel, R_MIPS_32 data word), aligned to min(4, sh_addralign);
    - a load/store-only target whose nearest preceding boundary point (section start, named-symbol boundary or escaping target) is not an escaping target.
- **(f) Relocation forms.**
  - Into a ranged section, only R_MIPS_32, HI16, LO16, GPREL16 and LITERAL are allowed. R_MIPS_26 and anything else are rejected.
  - A REL HI16 must have a paired LO16 in the same table, with an in-place high half of 0, so that the LO16 alone names the same target.
  - Instructions under LO16/GPREL16/LITERAL must be addiu/daddiu or a load/store listed above. lwl/lwr/ldl/ldr and others are rejected.
  - A section larger than 0x8000 bytes cannot be ranged if it has REL LO16 references, because their 16-bit addend would be ambiguous.

## Soundness argument
**Claim.** check.py prints MATCH for function F under `section_ranges` only if both of these hold:
- every byte of F equals the original once each reference into a ranged section is resolved to the original address of the object it names;
- every byte of every bound object equals the original bytes at that address.

So the bindings supply addresses only. The bytes still decide, and nothing is relaxed in the comparison.

**Argument.**
1. **The resolved address is the object's own address.**
   - For a reference with target D in range R, V = R.address + (D − R.offset). By (e), R contains the whole object D points into, so R.address + (D − R.offset) is that object's address plus the same offset. This is exactly what a linker would produce if that object alone were placed at R.address.
   - A one-section binding is the special case of a single range [0, sh_size), and gives the same formulas and the same result (test: `single_section_binding` / old-path regression).
   - `fixture` in the test checks this against real GNU ld. The same function is assembled with its four objects interleaved with other data and linked by ld. The checker, given one range per object, reproduces ld's code bytes exactly.
2. **The object's contents are verified, not assumed.**
   - By (d), every object that any relocation of the object file reaches lies in a range.
   - Every range of a reached section is compared in full against the original at its address, after its own R_MIPS_32 words are resolved by the existing owned-data rules. This includes padding up to the next boundary.
   - Code targets resolve through the selected or named object function; other symbols resolve through their own bindings, and the sections they reach are owned and compared too.
   - Tests: a changed string byte, a changed padding byte or a changed jump-table word each give MISMATCH while the function bytes still match. Swapped addresses give MISMATCH.
3. **Objects are never split.**
   - *Named data.* A named symbol's extent is known, and (e) forbids an edge inside it.
   - *Unnamed data.* Compiler literals ($LC strings and constants, $L jump tables) have no symbol, so their extent is not recorded in the object. The checker uses the facts it can prove instead:
     - A literal referenced at D starts at D, and the next object starts at the next boundary.
     - Ranges end only at boundaries, so each range holds whole inter-boundary chunks.
     - The remaining risk is an interior constant-offset reference (`$LC0+8`), which would add a false boundary inside one literal. (e) closes this for every reference whose extent is bounded:
       - a load/store reads only [D, D + width), and (d) keeps that inside one range;
       - a weak (load-only) edge may separate ranges only if nothing escaping points between the previous true boundary and it. Otherwise an escaping pointer at the earlier point could reach across the edge (test `edge_inside_addressed_object`).
     - What is left is an escaping reference to an interior point of one unnamed literal, i.e. a source-level `"literal" + k` whose address is taken. That edge must also be word-aligned.
     - **This is the one assumption** the checker cannot prove from the object: an address-taken reference into unnamed data points at the start of a compiler-emitted literal. GCC 2.9 emits `$LCn`/`$Ln` labels at the start of each literal and references them at +0. Constant-offset accesses into a literal are loads/stores, which are covered above.
4. **The relocation formulas are consistent.**
   - Targets are computed with the same addends the patching code uses: the same HI16→LO16 table-order pairing, and input GP for local GPREL16/LITERAL.
   - (f) rejects every case where an in-place REL addend could name a different target than the one the linker would see: a nonzero high half, an unpaired HI16, or a large section with LO16.
5. **Alignment and section kind are preserved.** (c) keeps each object's alignment and keeps it in the same kind of original section, so `.rodata` stays read-only and `.sdata` stays small data. GPREL16 results must still fit in 16 bits.

## Files

| File | Change |
|---|---|
| `tools/mips_reloc.py` | `section_ranges()`: validation (a)–(f). `section_references()`: every relocation target into a section, with its access class. `range_base()`. `Resolver.ranged()` and `Resolver.resolve_at(sym, A)`. `resolve()` refuses a ranged symbol without its target. `relocate_function` resolves ranged rows once their addend is known; non-ranged rows are unchanged. Docstrings. |
| `tools/data_verify.py` | A ranged section's ranges are its owned-data rows, each compared at its address (`range_offset` in the row). Words outside the ranges are skipped, and a word that crosses a range edge is INVALID. The per-piece compare is factored into `compare_piece`. For whole sections the checks, their order and the rows are unchanged. |
| `tools/diff.py` | The strict path already goes through `relocate_function`/`check.compare`. The best-effort fallback computes the addend first and binds ranged symbols through `resolve_at`, so ranged references display as resolved. |
| `tools/check.py` | Docstring and `--bindings` help only. |
| 11-27: `tools/mips_reloc.py`, `check.py`, `data_verify.py`, `verify_all.py`, `link_build.py` | Per-range alignment from the assembly (rule (c)): `asm_alignments`, `range_alignment`, `Resolver(..., asm)`; `check.py --asm`; `verify_all.build` keeps the assembly (`--keep-asm`) for units whose bindings for the checked region use section_ranges and passes `--asm`; `link_build` parses it once per unit for `check.compare` and inline copies. |
| `tests/test_section_ranges.py` | New: 32 checks, listed below. |

## Tests
`tests/test_section_ranges.py` (32 checks, all passing):
- **Part 1: fixture.** Assembled with 991111, original linked by GNU ld.
  - **MATCH:** `fixture` (4 ranges); `named_global_symbol` (gconst relocated by name, cross-checked); `unsorted`.
  - **MISMATCH:** `one_range_for_two_objects`, `single_section_binding`, `swapped_addresses`, `string_byte_differs`, `padding_byte_differs`, `jump_table_word_differs`, `load_only_edge`.
  - **INVALID:**

    | Test | Rejects |
    |---|---|
    | `relocation_into_unbound_part` | a reference into bytes no range covers |
    | `overlapping_ranges` | ranges that overlap in the object |
    | `outside_section` | a range past the section end |
    | `unaligned_address` | an address not congruent to the offset |
    | `edge_not_a_boundary` | an edge that is not in B |
    | `splits_named_symbol` | an edge inside a named symbol |
    | `global_symbol_elsewhere` | a global bound away from its original address |
    | `same_original_bytes_twice` | two ranges sharing original bytes |
    | `outside_original_section` | a range outside the same-named original section |
    | `also_section_binding` | a section in both `sections` and `section_ranges` |
    | `unknown_section` | a section name the object lacks |
    | `malformed_range`, `empty_range`, `empty_list` | malformed entries |
    | `executable_section` | a ranged `.text` |
    | `access_crosses_range` | an lq crossing a range end |
    | `edge_inside_addressed_object` | a weak edge after an escaping pointer |
    | `unsupported_instruction` | lwl under LO16 |
    | `jump_relocation_into_data` | R_MIPS_26 into a ranged section |
- **Part 2: game.**
  - set_sh_moji, compiled from `src/` with its unit profile: MATCH, all 3 ranges MATCH. Dropping the EOF range is INVALID (unbound offset 0x10).
  - BobjCont: both `.rodata` ranges MATCH.

Existing tests:
- All pass: `test_assembler_001003`, `test_checker_boundaries`, `test_cross_function_hi`, `test_empty_rela`, `test_linker_reference` (21), `test_literal_relocation`, `test_local_gprel`, `test_owned_bss`, `test_owned_code_targets`, `test_owned_data` (`--slot …/dw2-worktrees/slot-D`), `test_rebuilt_profiles`, `test_rela_relocation`, `test_wine_991111b`.
- `tools/test_diff_score.py`: PASS (50 exact, 20 mismatch, 10 invalid, 2 data mutations, 0 failures).

## Regression
- **verify_all.py**, run twice: `--tree /home/user/dw2/wave-wt/checker3 --jobs 2 --sdk-results <main>/build/sdk_rebuild/results.json`, output to scratch `checker3/{build,status}`.
  - Result: 2,551 units, **failed_claims 0**. Exact / exact-macro / exact-asm / nonmatching = 2,651 / 308 / 205 / 514. Unit compile failures: the 3 already on main.
- **Against main's `status/ledger.json`** (generated 06:19, before the last merges): 13 state changes, **none from exact to anything else**. The 13 are:
  - 7 nonmatching → exact and 5 todo → nonmatching, which are new sources merged after that ledger was written;
  - 1 unit renamed from .c to .cpp.
  - No unit uses `section_ranges` yet, so none of these come from the checker.
- **Old and new tools on identical inputs.** A second full verify_all run swapped check.py for a wrapper. The wrapper ran the pre-change tools (main 6f52fdf0 `check.py`/`mips_reloc.py`/`data_verify.py`/`mdebug.py`) and the new tools with the same arguments on the same fresh object.
  - Result: all **2,566 check.py invocations gave byte-identical JSON and exit codes**.
  - The second ledger has 0 differences from the first.
- **Tests:** all `tests/test_*.py` and `tools/test_diff_score.py` pass (see Tests).

## Demonstrations (scratch copies; the units were not edited)
- **set_sh_moji** (`src/game_c/060_briefing/set_sh_moji.c` as on main):
  - Current `sections` binding: MISMATCH, score 12.
  - With the binding below: **MATCH** (2036/2036 B; 3 `.sdata` ranges MATCH), diff.py score **0**.
  - Bindings needed (replace `set_sh_moji.bindings.json`):
    ```json
    {"section_ranges": {".sdata": [
      {"offset": "0x0", "size": "0x8", "address": "0x3bc350"},
      {"offset": "0x8", "size": "0x8", "address": "0x3bc368"},
      {"offset": "0x10", "size": "0x4", "address": "0x3bc2a0"}]}}
    ```
  - The candidate `.sdata` is `"\x91\xb7\x8c\xa0"` (+0), `"\x91\xb7\x8c\x98"` (+8), `"EOF"` (+0x10). Every reference is a lui/addiu pair (escaping, 8-aligned).
- **BobjCont** (`src/game_c/058_mobcon/BobjCont.c` as on main):
  - Current binding: MISMATCH, score 16; the owned `.rodata` MISMATCHes at 0x10.
  - With the binding below: both `.rodata` ranges MATCH. 16 B constant at 0x3aee40; 20 B jump table at 0x3aee70, 5 code targets in the function.
  - The verdict is still MISMATCH, first difference 0x104, diff.py score **10**: 10 immediate-only differences, the spill-slot order blocker (2) recorded in the unit.
  - Bindings needed:
    ```json
    {"section_ranges": {".rodata": [
      {"offset": "0x0", "size": "0x10", "address": "0x3aee40"},
      {"offset": "0x10", "size": "0x14", "address": "0x3aee70"}]}}
    ```

## Still unsupported (fail closed)
- **Unsupported relocations into a ranged section:** R_MIPS_26, unpaired REL HI16, a nonzero in-place HI16 high half, REL LO16 into a section over 0x8000 bytes, and partial-word loads (lwl/lwr/ldl/ldr) or other instructions under LO16/GPREL16.
- **Escaping-reference edges:** an edge after an escaping pointer that is neither a named boundary nor itself an escaping target. Example: an address-taken string at +0 followed by a load-only constant at +8. Split such a pair only with a symbol, or keep the two objects in one range.
- **Section placement:** ranges in an original section of a different name, and ranges that break sh_addralign congruence.
