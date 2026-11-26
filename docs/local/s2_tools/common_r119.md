# Common rules for s2 helpers (r119)

HARD STOP: stop and report after 25 tool calls. Count them. Batch several trials into one guest command (a grid script) instead of
one call per trial. Again: 25 tool calls at most, then report.

Read first: `F:\Claude Decomps\DW2\worktrees\s2\docs\local\s2_tools\brief_1125.md` (the method, guest access, t.py usage, the
report format). It replaces nothing below. Worktree `F:\Claude Decomps\DW2\worktrees\s2` is READ-ONLY for you: no edits, no
commits, no sidecar or claim changes, no installs. Guest scratch is only `/home/dw2/dw2-cache/s2/<YOURNAME>/`.
Profile is the sidecar's (`2.9-ee-990721-divnop-1104` + `2.9-ee-991111-01-swap`); t.py picks it from the sidecar.
Sched/alloc dumps: `--flag=-fsched-verbose-5 --flag=-dS --flag=-dR`, also `--flag=-dl`, `--flag=-dg` (hyphen form). Grid
runner: guest `python3 /home/dw2/dw2-cache/s2/vr.py VARFILE` (dict of string-replacement variants of one unit, parallel).

Decision 10 (Daniel, 11-26): rules are guidelines where they block a byte match. Devices (dead code, volatile, unused locals,
odd casts) are fine for a whole MATCH with a `FAKEMATCH:` comment; no byte emission, no new -fno flags. Inline asm only as
main's gate allows it (11-26): a zero-byte `__asm__("" : ...)` with the empty template on the keyword's line, FAKEMATCH-tagged.
Plain C first.

Do not repeat the ruled-out list in the row's sidecar entries (read every s2_r118_* key of the .unit.json).
Report in at most 25 lines: best score + guest and Windows path of the best source, plain or device, decisive change, what is
left (offset + cause), what you ruled out, one-line sidecar note starting with "s2 r119 (helper <NAME>):".
Save the best source in the guest dir AND in `C:\Users\grays\AppData\Local\Temp\claude\d0106eca2cdaa095\b6d38149-6630-4866-b736-769cd4f19f2a\scratchpad\<NAME>\`.
STOP AT 25 TOOL CALLS.
