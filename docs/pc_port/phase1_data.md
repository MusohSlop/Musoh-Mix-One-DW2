# DW2 PC port phase 1: data sections as source

Status 2026-11-27: **Phase 1 exit test met for Japan and the US.** One set of data sources (region guards
where the releases differ) is proven per symbol and linked by GNU ld (`link_build.py --data`). `SLPM_620.05` and
`SLUS_200.79` both rebuild SHA-identical, and no non-zero byte of `.data`, `.rodata`, `.sdata` or `.lit4` is copied
from either original. Only alignment padding is retained.

## Method

Every translation unit (TU) that owns file-scope data gets `_data.c` plus a sidecar `_data.unit.json`
in its source directory (`src/<group>/<unit>/`). TUs without a code directory (data-only C files and
header file descriptors) get `src/<group>/_data/<tu>/`. The sidecar names the TU and its compile flags;
by default these are the flags most of the unit's function sidecars use.

* `tools/data_units.py inventory --region R [--objects RUN/output/objects.json]` lists every data symbol
  in the executable's `.mdebug`, with its TU, section, binding and size (from `.symtab`, or from the
  next symbol when `.symtab` has none). It writes `config/data_inventory.json` (JP) or
  `config/regions/<r>/data_inventory.json`.
* `tools/data_units.py draft-all --region R [--overwrite]` writes the drafts: byte-exact raw arrays
  (`u_int` words or `u_char` bytes). Pointer words become symbol references
  (`(u_int)&sym + off`, functions by name). Pointers to anonymous strings become string literals.
  Zero data gets no initialiser. Names that are not C identifiers (C++ mangling) keep their exact
  symbol name through a declaration label `__asm__("name")`. That is a symbol name, not inline code.
* `tools/data_check.py SRC [--region R]` compiles one data source (guest) and proves it **symbol by
  symbol**. Each sized object it defines must be the same-named file-scope symbol of its TU, in the
  same section, with the same size. Its bytes, after every `R_MIPS_32` relocation is resolved, must
  equal the original bytes at the original address. A string literal reached through a pointer is
  placed at the address the original word holds, and is accepted only if its bytes, through the NUL,
  equal the original there.
* `tools/data_check_all.py --out DIR` runs every `_data.c` in parallel and writes `DIR/summary.json`.
* `tools/data_coverage.py --summary … --objects …` combines those proven ranges with the owned data
  that the link run's function objects already proved, and reports what is left in each section.
* `tools/pc_port/p1_guest.sh 'CMD'` copies the tools, inventories, headers and all `_data.*` files into
  the guest's `~/wt/p1`, then runs `CMD` there. The toolchain and inputs are links to `~/wt/mainscratch`.

**Change from the plan.** Phase 1 step 1 said to switch to a whole-program link. Proving each symbol at
its original address gives the same byte-exact result inside the existing fragment link, and it is
incremental. The layout measurement shows that a real whole-program link would also work later: in
every section each TU's data is one contiguous block, in file-descriptor (link) order. The only
exception is `.bss`/`.sbss`, where linker-allocated commons come last.

## Compiler rules the drafts encode (GCC 2.9 EE, found by experiment)

1. An array sized by its initializer (`T x[] = {…}`) goes to `.data`, or `.rodata` if const, even when
   it is no larger than `-G`. An explicitly sized one goes to `.sdata`. A small original object outside
   small data was therefore written unsized.
2. An uninitialised global is a common, and with `-fno-common` it goes to `.data`. The 3 globals that
   the original keeps in its own unit's `.bss`/`.sbss` (`icon_sys`, `mc_file`, `errno`) are placed there
   with `__attribute__((section(…)))` and no earlier declaration. A prior declaration makes GCC ignore
   the attribute.
3. Static zero data (`.lcomm`) has no symbol size. The checker takes its extent up to the next symbol and
   proves the size both sides agree on.
4. C++ `type_info` nodes (`__ti*`) and exception frame tables (`__FRAME_BEGIN__`, `__EXCEPTION_TABLE__`)
   are emitted by the compiler with the class or function, so they get no definition. Function-local
   statics (`name.NNN`) belong to their function's source. Both kinds are listed as comments in the drafts.
5. A unit whose functions build without `-G` but whose data used small data gets `--small-data 8`.

## Linking the data (`tools/link_build.py --data`)

With `--data`, the link stage also collects every proven data piece. That is the owned data the
function checker proved: `data_verify.compare_piece` now reports the object section, offset and resolved
words of each piece, with no verdict change. It is also every symbol and string literal that
`data_check.py` proves, freshly compiled in the run. Each piece becomes an ET_REL fragment
(`make_data_fragment`): its compiled bytes, with every `R_MIPS_32` field cleared and turned into an
explicit-addend relocation against an absolute address symbol. GNU ld places each fragment at its
original address in its own output section (`.d_<addr>`). The linked bytes are then inserted into the
original layout and the whole executable is compared with the original, as for functions.

* Pieces are classified by the original section at their address, not by their input section name.
  Matched sources use named sections such as `.rodata.format527_*` and `.strings.*`.
* Overlapping pieces: a piece inside an accepted one is a duplicate. For a partial overlap, the proven
  tail beyond the accepted piece is kept, unless a relocated word straddles the cut.
* `--no-warn-rwx-segments` is added for `--data`, because code and writable data share the never-loaded
  fragment ELF's segment.
* Without `--data` the link is unchanged. `data_verify.REPORT_SOURCES` (set only by `--data`) adds the
  source fields to owned-data results, so default checker output is identical. The checker test scripts
  give the same results as the unchanged `wt/mainscratch` checkout: `test_owned_data` and
  `test_cross_function_hi` fail on both.

Function-local statics that no function source defines ("orphans": the function binds them by address)
get a definition in the data source under their exact symbol name (`__asm__("water_env.198")`). An
inventory made with `--objects` marks them. There are 41 in JP, 1,658 bytes.

## Unreferenced literals (`data_units.py anonymous`)

After the first data links, 1,889 non-zero bytes were left, all referenced by no code. They are C++ RTTI
type names (`bad_alloc`, `16CCollisionObject`, … repeated per unit), debug strings of functions that
no longer use them, and small `.sdata` constants (`0x7f808080`). `data_units.py anonymous --layout
RUN/output/layout.json` splits the retained non-zero ranges into pieces (strings through their NUL; word
runs otherwise, or when three bytes and a zero form an address) and gives each to the unit of the
nearest preceding data symbol (`config/data_anonymous.json`, 166 pieces, 2,044 bytes, 27 units). The
draft defines each piece as a global `anon_<addr>`, and the sidecar's `"anonymous"` list binds it to its
address. `data_check.py` then proves it like any other symbol. A const string of at most `-G` bytes
uses a brace initialiser, because a string initialiser puts even an unsized array in small data.

## Two regions in one source (`data_units.py draft-regions`)

`draft-regions` drafts every unit for Japan and for the US (each with its own inventory, orphan statics and
unreferenced literals) and merges the two drafts line by line. Shared lines appear once. Each differing run
becomes `#if DW2_REGION >= DW2_REGION_US` (US) / `#else` (Japan) / `#endif`, the chain convention of
`include/region.h`. The sidecar keeps the Japanese unreferenced literals as `anonymous` and the US ones as
`anonymous_us`. Per-symbol comments carry no address, so that only real differences are guarded: 67 of the
180 units have guards (367 in all). `data_check.py --region us` compiles with `-D DW2_REGION=1`.

## Result (Japan and US, final)

| | Japan `SLPM_620.05` | US `SLUS_200.79` |
|---|---|---|
| Link run (`--data`) | `link-20261127-172446-71d04c74` | `link-20261127-171712-fe1f6768` |
| Status, SHA-256 | verified, `e78b7c84…` | verified, `bf00877b…` |
| Data units, symbols | 180/180, 1,741 | 180/180, 1,752 |
| `.data` linked / retained (non-zero) | 487,997 / 915 (**0**) | 621,749 / 859 (**0**) |
| `.rodata` | 72,637 / 5,612 (**0**) | 77,306 / 6,047 (**0**) |
| `.sdata` | 4,456 / 1,324 (**0**) | 3,972 / 720 (**0**) |
| `.lit4` | 6,592 / 0 | 6,568 / 0 |

## Result (JP, before the US merge)

Link run `link-20261127-165835-a375b3d6`: **verified**, 3,704 functions plus 332 inline copies plus data. The rebuilt executable
has SHA-256 `e78b7c84…` (the original). Data units: 180/180 exact, 1,741 symbols. Data pieces: 1,006 from
function objects and 2,956 from data sources, giving 3,289 fragments linked (673 duplicates, 2 overlaps
trimmed, 0 set aside).

| Section | Size | Linked from source | Retained (all zero padding) | Retained, non-zero |
|---|---|---|---|---|
| `.data` | 488,912 | 487,997 | 915 | **0** |
| `.rodata` | 78,249 | 72,637 | 5,612 | **0** |
| `.sdata` | 5,780 | 4,456 | 1,324 | **0** |
| `.lit4` | 6,592 | 6,592 | 0 | **0** |

The retained bytes are alignment padding between objects, the same standard the code link accepts for
`.text`. Earlier run (before the unreferenced literals): `link-20261127-162837-ad9461d9`, which left 1,756 B of
`.rodata` and 133 B of `.sdata`.

### Before linking (`data_check_all.py` with `data_coverage.py`)



`data_check_all.py`: **174/174 data units exact, 1,534/1,534 symbols**. Coverage, combining the data
sources with the owned data proved by link run `link-20261126-212327-14877cb3`
(`docs/pc_port/phase1_status_jp.json`):

| Section | Size | From data sources | From function objects | Covered | Left | Left, non-zero |
|---|---|---|---|---|---|---|
| `.data` | 488,912 | 485,655 | 7,052 | 486,669 (99.5%) | 2,243 | 560 |
| `.rodata` | 78,249 | 37,780 | 26,257 | 60,041 (76.7%) | 18,208 | 12,212 |
| `.sdata` | 5,780 | 4,053 | 284 | 4,258 (73.7%) | 1,522 | 144 |
| `.lit4` | 6,592 | 0 | 6,592 | 6,592 (100%) | 0 | 0 |
| `.sbss` | 548 | 420 | 15 | 424 | 124 | 0 |
| `.bss` | 751,892 | 750,516 | 70,276 | 750,888 | 1,004 | 0 |

## What is left for phase 1

1. **Typing (step 3).** Replace raw arrays with typed definitions, cheat-inventory tables first. The PS2 bytes
   are proven, but the PC build needs real types for every table that code reads through a struct.
2. **29 pointer words per region are still plain numbers.** The bytes match, but they are not yet symbol
   references. 20 point to another unit's static (`unit_buff`, `group_def_data`, `_arsStgEfctBuff`, `kc`,
   `group_buff`, `gArrowBuf`, `DMesPktFont`), and 9 point to C++ exception tables. Each draft lists its own.
3. **Europe, France, Germany** (not needed for the port's first release): add the EU/FR/DE arms the same way.

### Earlier list (kept for reference)



1. **Anonymous `.rodata` (12.2 KB non-zero)**, mostly in one block at 0x3a7f80–0x3aac00 before the first
   named `.rodata` symbol. These are switch jump tables, float constants and strings of functions whose
   compiled `.rodata` is not proved as owned data today. Next step: have the function checker report
   each object's whole `.rodata` contribution, or prove the blocks with `section_ranges`.
2. **Function-local statics** (`water_env.198`, `batch.189`, `wwx.189` and others; most of the `.data` and
   `.sdata` remainder). Their functions' sources must define them, and the checker must prove them as
   owned data.
3. **Link integration.** `tools/link_build.py` must insert the proven data ranges at their addresses, the
   way it inserts function ranges, and report retained data bytes. The exit test is 0 retained bytes in
   `.data`, `.rodata`, `.sdata` and `.lit4` for `SLPM_620.05` and `SLUS_200.79`.
4. **US.** Drafts are generated for JP. US needs `#if DW2_REGION` arms in the data sources whose values
   or sizes differ (`config/regions/us/data_inventory.json` exists), proved with `--region us`.
5. **Typing (step 3).** Replace raw arrays with typed definitions, cheat-inventory tables first. Each
   change is re-proved by `data_check.py`.
6. **301 pointer words are still plain numbers.** The bytes match, but on a PC the pointer would be
   wrong. 275 point into anonymous `.rodata` that is not a string (tables, see item 1). 26 point to
   another unit's static (`unit_buff`, `group_def_data`, `_arsStgEfctBuff`, `kc`, `gArrowBuf` and the C++
   `__EXCEPTION_TABLE__`s). Each draft lists its own in the header comment. They are resolved by giving
   the target a definition this file can name.
