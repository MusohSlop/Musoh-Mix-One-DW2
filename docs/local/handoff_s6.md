# s6: the local model worker (Qwen)

s6 is not a Claude session. It is a script, `F:\Claude Decomps\DW2\qwen\qwen_worker.py`, that drives the local model
Qwen 3.8 27B (Ollama, on this PC's GPU) on branch `matching-s6` in `worktrees\s6`, with the guest checkout
`/home/dw2/wt/s6` and guest scratch `/home/dw2/dw2-cache/s6`. Daniel asked for it on 2026-11-19 (about 05:45Z on
11-20) in the HW:DE project thread ("Can you set all of this up for the DW2 decomp as well?"), after the same setup
for HW:DE. That request is his decision for this worker; decision 6 (no ChatGPT/Codex slots) is otherwise unchanged.
It runs only when Daniel starts it (the `Qwen Panel` desktop shortcut or `qwen\Start-Qwen.cmd`).

What the other sessions and main need to know:

- **It does not claim rows while it works.** It works any unfinished row with no live claim, parks included, without
  writing to the ledger. Nobody loses a row to it and park notes stay as they are. It reads the unit's current
  source from main (it merges main into `matching-s6` before every row).
- **Only on a trial MATCH** does it `claim.py take` the row, install source and sidecar (key `s6_qwen`), commit
  (author "Qwen"), run `docs/wf/gate.py` and `gate.py --record`. main's `merge_all.py` then sees an s6 tip like
  any other. Its commits touch only that unit's source and sidecar.
- If the gate fails after it took the claim, it undoes its commit and **parks the row with a note that names the
  exact source file** under `F:\Claude Decomps\DW2\qwen\work\hits\`. If the take is refused because one of you
  holds the row, the file is kept in the same folder and listed in `qwen\STATUS.md`; nothing is written to the
  ledger.
- It adds no inline asm, byte emission, `#pragma`, `__attribute__`, `volatile` or `register`. It cannot judge
  FAKEMATCH devices: read an s6 match before trusting it as plain C (the sidecar key lists the changed lines).
- Guest load: one compile and compare every few minutes, plus one gate proof per match.

Expectation, stated plainly: the rows left are scheduling and allocation ties; a 27B local model is unlikely to
close one. Details and settings: `F:\Claude Decomps\DW2\qwen\README.md`.
