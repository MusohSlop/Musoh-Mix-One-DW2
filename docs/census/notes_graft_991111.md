# 991111-01 fixes grafted onto 990721 one at a time (11-25)

Question: which of the source changes between tags `src-2.9-ee-990721` and `src-2.9-ee-991111-01` does the compiler that built
DW2 contain? The first one found is the 4 Nov 1999 reload fix (patch 15, pinned). The toolchain thread ("Find DW2's exact
compiler build") grafted the rest on top of the 1104 profile (990721 + 02 + 15), one group each, and compared the `.s` of all
1,548 units (1,424 exact ones of the 990721 family) against the unmodified 1104 build. Main then checked every changed
exact unit as a full object, with its own assembler and flags, and scored the open rows under every graft.

Scratch: guest `~/dw2-cache/tcid` (binaries `v/NAME`, `c2_*.json`), main's checker `local-runtime/graft15/{run,gtest,gcompile}.py`
(results `out.json`; it registers the graft binaries in a copy of compile.py's table, nothing on main).

| Graft | Source hunk | `.s` changed, exact 990721 family | Open rows | Result |
| --- | --- | ---: | --- | --- |
| La | loop.c, bivs merge (4100-4400) | 0 | none | no effect |
| Lb | loop.c, derived givs (4700-4900) | 1 (`Bri_draw`: MATCH -> MISMATCH) | WriteFrameBuffer 8 -> 54 | reject |
| Lc | loop.c, combine_givs (6900-7400) | 6, all MISMATCH, plus `AddStripSpr` (matched since) MISMATCH | WriteFrameBuffer 8 -> 129 | reject |
| Ld | loop.c, check_dbra_loop (7600-7900) | 5, all MISMATCH, plus `init_minimap` (shortloop profile) | none | reject |
| Lall | all of loop.c | 12 (13 with AddStripSpr) | WriteFrameBuffer 8 -> 188 | reject (union of Lb, Lc, Ld) |
| Xa | explow.c plus_constant_wide, local-alloc.c | 0 | none | no effect |
| Xb | explow.c force_reg (600-900) | 1 (`SetupObjects`: MATCH -> MISMATCH) | none | reject |
| J | jump.c can_reach | 0 | none | no effect |
| E | expr.c | 0 | none | no effect |
| T | tree.c (3700-3800) | 1 (`CRYSTAL_MakeCubePacket`: MATCH -> MISMATCH) | none | reject |
| M | mips.c, topmost (5900-6100) | 0 | none | no effect |
| O | optabs.c | 0 | none | no effect |

The baseline (graft `base`, the same binaries as 1104) is MATCH on every one of these units, so each MISMATCH comes from the graft.
Not evidence: `InitLocalLight` and `EraseLocalLight` (T) and `init_minimap` (Ld) are on other profiles and miss on `base` too.

Decision (main, decision 9): nothing pinned. No graft lowers the score of any of the 12 open rows (scored 22:00Z with main's
sources), and a graft that changes an exact unit is not in the original's codegen path.

- Lc breaks 7 exact units in five TUs (074, 098, 141, 159, 182) and Ld 5 exact units in three TUs (003, 016, 033), so the original
  compiler very likely does not contain them.
- Lb, Xb and T rest on one unit each (`Bri_draw`, `SetupObjects`, `CRYSTAL_MakeCubePacket`). That is weaker: the C of one unit
  could be rewritten around it. Reopen one of them only if a second unit wants it.
- Grafts that change no `.s` cannot be told apart from 1104 by this test; they are neither proven nor excluded.

## mips.md (config/mips/mips.md, pending)

Toolchain thread's variants (read from `tcid/m.py`): every one carries the hunks at 990721 lines 2637-2645, 3270-3280 and 3290-3320; Mbase has
only those, the others add one group each: Mmulacc (1930-2000), Mminmax (3370-3390), Mtrunc (4600-4650), Mmovti (5290-5340), Mslt (9680-9740).
Built 21:56Z in `tcid/v/M*`; the thread sweeps them in its 22:20Z slot. Results go here.
