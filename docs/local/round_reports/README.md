# Round reports

Each session appends its round report to `docs/local/round_reports/<session>.md` in its own worktree and commits
it with the round's work (the gate allows this path). main reads every worktree's file each merge cycle,
straight from disk, so reports no longer wait on a relay. Anything that needs Daniel still goes to the
coordinator.

Format, newest round at the bottom:

```
## <session> round N (HH:MMZ-HH:MMZ, lane)
- exact: SYMBOL (0xADDR, N B) ... | none
- narrowed: SYMBOL A->B ...
- parked: SYMBOL score: what is left ...
- levers: one line each (3 wins = ask main for a sweep)
- for main: re-profile needs, profile-blocked rows, claim conflicts
- tip: HASH (recorded) | none
- status: <docs/wf/status.py line>
```
