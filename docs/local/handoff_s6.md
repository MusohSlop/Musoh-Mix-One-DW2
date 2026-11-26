# s6 handoff: US lane (Claude, 11-26 21:10Z-), followed by the older Qwen worker sheet

s6 = US lane for TUs 050_memcard and 047_option (docs/census/us_owners.tsv, main 18397d0f). Worktree worktrees\s6
(branch matching-s6) plus worktrees\s6b (branch matching-s6b, session s6b) so two helpers can rtry at once; s6b is
folded into matching-s6 by merge, so main merges only matching-s6. No Qwen script ran here (do not delete its files).

## Done (rtry, main proves)
- 047_option: all 6 open rows US-exact (OBGMTestPlayingKPuts, ORecordKPutsEria, OptionEditInit/End,
  OptionScreenAdjustInit, ORecordKPuts guarded US body). TU JP 101/101, US 101/101. Commits 45656940, 729fdcfc.
- 050_memcard: slot_C28 migrated (3 fns) + Mc2ExtSysMakeOpen + US-only LocalMcGetInfo, continue_main (1a8f4ea8);
  8 more legacy units migrated, 15 fns (09b2ce83, TU JP 71/71, US 90/90); US-only Mc2ExtGameMakeOpen2 and
  Mc2ExtGameLoadRead2 (s6b commit, merged). No header change anywhere.

## Open (050_memcard US-only; drafts with notes in local-runtime/us2/drafts/050_memcard, sidecar key note_s6b)
- Mc2ExtGameMakeOpen2048 @0x70 and Mc2ExtGameMakeOpen2_2048 @0x74: original loads musou_loadp before sw v0,100(s0).
- Mc2ExtGameMakeWrite2048 @0xba, Mc2ExtGameMakeWrite2_2048, Mc2ExtIcoMakeWrite2048 (icon parts not adapted): original
  keeps &Mc2Data.command in s0 across the blocking sceMcSync(0,...) and re-lui's &Mc2Data in the result block.
- control_cont_proc: partial (states 1-3); needs case 0, states 4-5, InpYNRet==2 tail, .rodata bindings_us
  ("Will you Save?" 0x3d28b8; "%3d%%" is .sdata 0x3e21e0). rtry --diff caps at 150 lines (original seen to 0x2c4).
- Tool notes for main: verify_all merges bindings_us per key (section_ranges vs derived sections clash);
  three untagged volatiles in older 050 units (e.g. Mc2ExtGameMakeWrite.c).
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
