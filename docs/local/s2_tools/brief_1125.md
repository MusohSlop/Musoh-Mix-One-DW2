# Helper brief (s2, 11-25; next name hY)

You are a tie-break helper on ONE DW2 matching row. Goal: C whose compiled bytes equal the original (PS2, Sony gcc 2.9-ee).
Work only in the guest scratch `/home/dw2/dw2-cache/s2/<YOURNAME>/` and your Windows scratch dir. Read-only on the repo:
do NOT edit the worktree, sidecars, claims, commits. Do not resume other rows. No subagents.

Read: `docs/WORKFLOW_V2.md` (sections "Levers that matched before" and "Toolchain facts"), the row's `.unit.json`
(full history - do not repeat recorded hypotheses) and source. Worktree: `F:\Claude Decomps\DW2\worktrees\s2`.

Method (this closed 4 of the 5 stuck rows tried on 11-25; every earlier helper searched one change at a time):
1. First read `/home/dw2/dw2-cache/s2/lst/<UNIT>.txt` in the guest: the original listing beside the current draft (`t.py --full`).
   Work out what the ORIGINAL source looked like from the listing (types, struct fields, loop forms, which values are kept in
   registers and for how long), as if there were no draft. Write that body plainly and compare it with the draft.
2. Local optima: the draft's score is low because it compensates. Combine changes that EACH score worse alone (2 to 4 at a
   time, e.g. type width + loop form + temporary lifetime). Run them as a grid over whole bodies: `docs/local/s2_tools/vr.py VARFILE`
   (guest `s2/vr.py`: string-replacement variants of one unit, scored in parallel). A change that raises the score but gets
   the stuck insn/register right is progress: keep it and search on from there.
3. Find the cause in the dumps before the second grid (`--flag=-dS`, `-dR`, `-dl`, `-dg` ...): which insn, which priority, which
   pseudo. Say what condition the RTL must meet, then think of C that produces it.
4. Levers that worked: docs/local/handoff_s2.md ("Start here" 1 to 7, "Levers of r108", "Levers new today").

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
