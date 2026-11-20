# s2 guest drivers

Copies of the helper scripts s2 used on 11-19. None of them clips output: every sweep writes one TSV/JSONL row per unit.

- `t.py` (guest `~/dw2-cache/s2/t.py`): compile one unit with its sidecar profile (overrides `--cv`, `--av`, `--cc1`, `--flag=`,
  `--src`, `--keep`, `--dump`) and print diff.py's score and side-by-side diff.
- `sweep.py OUT.jsonl [CC1DIR]`: compile every 990721-family unit with an instrumented cc1 and record its trace lines
  (OBS* for the patch 07/08 delete_output_reload study). `anal.py` summarises it. `sweep11.py` is the EQOUT variant (patch 11).
- `scmp.py OUT.tsv NEWDIR [CV]`: `.s` comparison of every unit on compiler CV, pinned cc1/cc1plus against NEWDIR's.
- `isweep.py OUT.tsv [FLAG]`: score every nonmatching 990721-family unit with and without one cc1 flag (diagnosis only).
- `fam11.py OUT.tsv`: score nonmatching C rows under candidate olddor builds.
- `sc.py`: indentation-preserving sidecar note writer (`add(name, key, text, state=, score=)`), run on Windows.
- `put.py` / `get.py`: scp a file to / from the guest with docs/wf/vm.py's key (use MSYS_NO_PATHCONV=1 from Git Bash).
- `fsim.py` (helper A, 11-20): FP-register local-alloc simulator for a -dl dump block (s3's lalloc_sim.py only handles GR
  quantities); `penum.py` enumerates sched1 orders, `ssim.py` sweeps quantity structures (LevelContOfView study).
