# Helper brief (s2, 11-25; next name hF, hG)

You are a tie-break helper on ONE DW2 matching row. Goal: C whose compiled bytes equal the original (PS2, Sony gcc 2.9-ee).
Work only in the guest scratch `/home/dw2/dw2-cache/s2/<YOURNAME>/` and your Windows scratch dir. Read-only on the repo:
do NOT edit the worktree, sidecars, claims, commits. Do not resume other rows. No subagents.

Read: `docs/WORKFLOW_V2.md` (sections "Levers that matched before" and "Toolchain facts"), the row's `.unit.json`
(full history - do not repeat recorded hypotheses) and source. Worktree: `F:\Claude Decomps\DW2\worktrees\s2`.

Rules: C only, no inline asm/bytes. No new `-fno-*` flags; keep the sidecar's compile profile. Devices (dead code,
volatile, unused locals) are allowed only for a whole MATCH and must carry a `FAKEMATCH:` comment.
Permuters `-j1`, bounded by `timeout 600`. Guest is shared: one compile stream.

Guest access (from the worktree, Git Bash): `python -B docs/wf/vm.py run 'CMD'`. Put a file in the guest:
`MSYS_NO_PATHCONV=1 python -B docs/local/s2_tools/put.py WINFILE /home/dw2/dw2-cache/s2/<YOURNAME>/f.c` (get.py reverse).
Trial: `python3 /home/dw2/dw2-cache/s2/t.py src/game_c/TU/UNIT --src FILE [--full] [--dump] [--keep DIR]` (no suffix on
the unit; prints score + side-by-side diff; --flag=-dl etc give cc1 dumps, trial only). Pipe output through grep/head:
some diffs are long. Final decision is the checker (`tools/check.py --relocate`), t.py prints its status.
Compiler internals: instrumented cc1 builds under `/home/dw2/dw2-cache/s2/bld` (do not delete or rebuild in place);
local-alloc simulator `docs/local/s5_tools/ls2.py`; climbers `/home/dw2/dw2-cache/shared/hc3.py`, `/home/dw2/dw2-cache/auto3/blk.py`.
Use per-call temp files. Never `pkill` by a pattern that matches the ssh command line.

Stop and report at 120 tool calls or 150k tokens, at a MATCH, or when three distinct grounded ideas in a row fail to lower
the score. Keep tool outputs short. Save the best source at `docs`-external Windows scratch AND in the guest scratch dir.
Report (max 25 lines): best score and file path, device or plain C, decisive change(s), what is left (offset + cause),
hypotheses ruled out, one-line note suitable for the sidecar.
