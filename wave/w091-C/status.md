# Wave 091 C

- Exact: `0x2545f8 SetBoundingBox`, 580 bytes, plain C; native division on divnop plus comparison operand order. Full checker and owned data MATCH.
- Exact: `0x29c228 _EventLightReflect`, 500 bytes, shared VU0 macros; per-arm clamp tails plus native division on divnop. Full checker and owned data MATCH.
- Tried: `CalcLineMinMax`, retained score 4; component temporaries, comparison reversal and explicit pointer forms leave induction increment order or register differences.
- Note: duplicate file-local `SetBoundingBox` must be address-qualified; unqualified diff gives INVALID rather than a useful score.
- Exact: `0x29dfc0 g_EventFlagSwing`, 308 bytes, plain C; explicit angle wrap blocks and `-fno-gcse` preserve result copies. Full checker and owned data MATCH.
- Tried: `DrawFogSheet` retains 36 (unsigned clamp variants lose the HI truncation or change registers); `set_rambuPIKA` retains 13 (u16 plus no-GCSE removes required truncations); `SetFragment` retains 50 (for-loop form worsens allocation).
- Exact: `0x29a868 SetFragment`, 380 bytes, shared VU0 macros; reuse the BobjCont inline family with shared array-vector types, for-header stride, and attr-before-alpha order. Full checker and owned data MATCH.
- Tried: `BobjCont` retains 10; updated sibling source remains identical except the known three spill slots. Explicit byte-stride calculation worsens scheduling.
- Improved nonmatch: `SetLineHeader` 101 -> 3 using signed field offset, inline bump allocator, and per-arm kind stores; only -1 constant register v1/a0 remains. Parked after eight attempts.
- Improved nonmatch: `g_EventRunArc` 168 -> 53 using a C float-to-int cast and staged distance calculation; step-selection branch hoisting remains. Parked after eight attempts.
- Tried: `ExecEvFireSmokeShipOne` remains 5 after wide packing, bitfield packing, and CSE optimization flag hypotheses; `SetUpDownMobj` remains 2 after precomputed high flag bits.
- Improved nonmatch: `SetFobject` 141 -> 27 with shared count/loop index, float bound arrays, early allocation size, and vertex/count store order. Remaining setup registers and loop-entry scheduling; parked after eight attempts.
- Tried: `g_EventSetCinemaScope`, `effect_miyasp_02`, and the line/name/link families retain their prior best scores; helper extraction and temporary/layout hypotheses did not improve them.
- Improved nonmatch: `g_EventCheckStack` 74 -> 8 by retaining scalar snapshots across the copy macro and using a signed byte offset for the previous stack entry. All instructions match except eight frame/local offsets; historical reserved[16] candidate is not allowed without layout evidence.
- Exact: `0x240720 Setsheet_objST`, 724 bytes, plain C; defer index read until after row/column divisions. Full checker MATCH, no owned relocatable data.
- Tried: `OpenCobjectFile` remains 49; local integer widths, inline record reader, field read order and no-GCSE did not improve subtype/kind spill allocation.
- Improved nonmatch: `_EventMoveShipUnit` 87 -> 54 by retaining the horizontal scalar across VU0 macro calls. Vector update block now matches; remaining object/loop registers and final angle-wrap copies. Parked after eight attempts.
