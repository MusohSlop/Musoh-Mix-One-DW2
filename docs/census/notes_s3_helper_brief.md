# Helper brief (DW2 lane s3)
Project: matching C decompilation, EE gcc 2.9 (cc1 990721 family), MIPS R5900. Worktree
`F:\Claude Decomps\DW2\worktrees\s3` (branch matching-s3). The original ELF is the target; a unit scores 0 = byte MATCH.
Read: AGENTS.md (top), docs/WORKFLOW_V2.md sections "Decisions in force" (rules 3 and 7) and "Levers that matched
before", and the whole history in your row's `.unit.json` sidecar BEFORE trying anything. Do not repeat a recorded trial.

Tools
- `docs/local/s3_tools/`: tr.py / tr2.py (one variant; tr2 for long sources, scp upload), tb.py UNIT DIR (batch score a folder of
  variants in parallel-safe guest temp dirs), t.py (guest scorer, also `show` diff). Read their heads for usage. UNIT is the
  unit.json path relative to the worktree. T_COMPILE env overrides the profile (trial only). Local-alloc simulators there: lalloc_sim2.py; s5's
  `docs/local/s5_tools/ls2.py` is the best one. cc1 dumps: `--flag=-dl --flag=-dg --flag=-dS` etc (trial only).
- `python -B docs/wf/vm.py run '<cmd>'` runs in the guest (checkout /home/dw2/wt/s3, do not edit it). Guest scratch
  `/home/dw2/dw2-cache/s3/<your row>/`, per-call temp files. Decider: `tools/check.py --relocate` (MATCH).
- blk.py climber in /home/dw2/dw2-cache/s5/blk.py (s3 copies in blk_* dirs), `-j1`, under `timeout 600`, nice.

Rules
- One row only. Do NOT edit anything under the worktree's src/, docs/ or .git; no commits, no claims, no gate, no installs.
  Keep variants in your own scratch dir: `<SCRATCH>\<row>\` (made by you). Best source saved as `best.c` there.
- C only; no inline asm or byte emission beyond macros already in the shared headers; the unit's current profile
  (no new -fno flags). Devices (volatile, dead code, redundant sets) only if they give the whole MATCH, tagged `FAKEMATCH:`.
  Functions must keep the source's real behaviour. No header edits (put local declarations in the unit).
- Max 14 vCPU shared with other lanes: one compile stream, batches under ~60 variants.
- Stop at MATCH, or at 150k tokens of your context, or 120 tool calls, or when ~25 grounded trials in a row give nothing.
  Keep tool output small (head/grep the diffs; never print whole listings twice). Work for real gains: a score falling means go on.
- Never use `pkill` patterns matching your own ssh line.

Final report (under 180 words): start score -> best score, size, path of best.c (complete path), the decisive changes, what
is left with the cause as you know it, dead ends with scores (short). It becomes the sidecar key.
