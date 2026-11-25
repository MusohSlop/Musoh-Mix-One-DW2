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

## mips.md (config/mips/mips.md), 11-25 22:20Z to 22:40Z

The toolchain thread built r00A (1104) plus one 991111-01 mips.md hunk each (`tcid/m.py`, builds `tcid/v/M*`) and compared the `.s` of all 1,548
units (`tcid/c2_Mbase_Mmulacc_Mminmax_Mtrunc_Mmovti_Mslt.json`). Main checked every changed exact unit as a full object
(`local-runtime/graft15/run2.py`, results `out2.json`) and scored the open rows whose `.s` changed.

| Graft | 991111-01 hunk | `.s` changed | Full object | Open rows | Result |
| --- | --- | ---: | --- | --- | --- |
| Mbase | control (the hunks every variant carries) | 0 | | none | no effect |
| Mmulacc | mul_acc_si clobber and mul_acc_si_elim (2 Nov) | 0 | | none | no effect |
| Mminmax | min.s / max.s | 0 | | none | no effect |
| Mmovti | movti_internal (20 Sep) | 0 | | none | no effect |
| Mtrunc | fix_truncsfsi2 through cvt.w.s | 27 | 26 units MATCH on the 1104 baseline turn MISMATCH (18 TUs: 004_view x5, 098_feffect x5, the four libm kernels ...) | none | reject |
| Mslt | slt/sle/sgt/sge_sf without c.olt/c.ole (10 Nov) | 195 | every one that is MATCH on the baseline stays MATCH (191); the 4 MISMATCH are on other profiles and miss on the baseline too | CollideWithParticle 33 -> 33 | no effect |

Mslt changes only the text: on the EE FPU `c.lt.s` and `c.olt.s` assemble to the same word, so the 10 Nov compare change is
byte-neutral here and says nothing about the build date. Its `.s` count alone (177 exact units) made it look contradicted; the
full-object check is the one that decides.

Decision (main, decision 9): nothing pinned. Of the 991111-01 changes after 990721, the 4 Nov reload fix (patch 15) is the only one
the binary supports; trunc and the loop.c changes Lc and Ld contradict exact units, Lb, Xb and T one unit each, and the rest are
byte-neutral on every unit.
