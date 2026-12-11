# ee-gcc 2.9-991111b-r4 evaluation (wave 1)

Source: decomp.me archive `ee-gcc2.9-991111.tar.gz` (sha256 9ebbb042eb1e5d33d772293c5e9286a54dbec29865a3d7fbb398c97436f33583),
Windows PE binaries run under wine 9.0 (installed with user permission). Per-member hashes and versions:
`tools/ee-gcc-variants/PROVENANCE-991111b-r4.json`. compile.py runs them only when every pin matches.

Opt-in profiles (defaults unchanged): `--compiler-version 2.9-ee-991111b-r4`, `--assembler-version 2.9-ee-991111b`,
`--assembler-version sn-ps2eeas` (SN Systems Ps2EeAs 1.9.25.758).

Sweep: cc1 {990721, 991111, 991111-01, 991111b-r4} x as {991111, 991111a, 991111-01, 2.10-001003, 991111b, sn} x G {0,8}
over the known toolchain-blocked near misses (short-loop class B, delay-slot class S, delay-slot `sq`, call-argument
scheduling, memcard noreorder loops): 1,104 builds, **0 MATCH**. Raw results: /home/user/dw2/scratch-991111b/sweep/full.jsonl.

Findings:
- cc1 991111b/r4: .s identical to Linux 991111 cc1 (same post-sched2 short-loop lengthening, no div.s NOP prefix).
  Later build (adds -mvu0-use-vf0-, vu0_alu scheduling unit, -mdefault-single-float, -fdevstudio, -Wpromote-doubles);
  none changed any result.
- as 991111b: pads short loops before the back branch like 991111a; never fills/swaps reorder-mode delay slots.
- SN Ps2EeAs: pads loops before the branch, never swaps, ignores .extern sizes for gp addressing, pads DIV near
  branches; never better than GNU as here.

Status of blocker classes after wave 1: div.s prefix -> solved in source (`ee_div_s`); VSQRT encoding -> solved
(`EE_VSQRT_Q_VF1X`); class B, class S, delay-slot `sq` and call-argument scheduling -> still open, not explained by
any available toolchain.

Regression: tests/*.py (11, including test_wine_991111b.py) and tools/test_diff_score.py all pass.
