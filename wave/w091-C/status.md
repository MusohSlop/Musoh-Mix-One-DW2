# Wave 091 C

- Exact: `0x2545f8 SetBoundingBox`, 580 bytes, plain C; native division on divnop plus comparison operand order. Full checker and owned data MATCH.
- Exact: `0x29c228 _EventLightReflect`, 500 bytes, shared VU0 macros; per-arm clamp tails plus native division on divnop. Full checker and owned data MATCH.
- Tried: `CalcLineMinMax`, retained score 4; component temporaries, comparison reversal and explicit pointer forms leave induction increment order or register differences.
- Note: duplicate file-local `SetBoundingBox` must be address-qualified; unqualified diff gives INVALID rather than a useful score.
- Exact: `0x29dfc0 g_EventFlagSwing`, 308 bytes, plain C; explicit angle wrap blocks and `-fno-gcse` preserve result copies. Full checker and owned data MATCH.
- Tried: `DrawFogSheet` retains 36 (unsigned clamp variants lose the HI truncation or change registers); `set_rambuPIKA` retains 13 (u16 plus no-GCSE removes required truncations); `SetFragment` retains 50 (for-loop form worsens allocation).
