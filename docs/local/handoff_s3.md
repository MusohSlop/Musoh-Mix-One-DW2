# Handoff: s3

Session s3 works in `F:\Claude Decomps\DW2\worktrees$1` on branch `matching-s3`, guest checkout
`/home/dw2/wt/s3`, guest scratch `/home/dw2/dw2-cache/s3/`. Read `docs/WORKFLOW_V2.md` and `AGENTS.md` first.

## Lane

mid (score 11-50), fresh rows first; then deep. Rewrite plainly from the listing when an old draft is far; 30-minute cap per row.

## Start

1. `python -B docs/wf/claim.py whoami` must print `s3`.
2. `python -B docs/wf/vm.py setup` once, then `python -B docs/wf/claim.py next --lane mid --n 3`.
3. Work each claim under its cap, install MATCHes, commit, `docs/wf/gate.py`, then `gate.py --record`.

## State (update every round)

- Round: 8 done (~12:05Z). Rounds 7-8 (deep): Scene10 Init 339->145 and Scene08 Init 157->146 by moving to the
  family profile (Scene10: divnop, no -fno flags; Scene08: divnop, SetupCut4/6 re-profiled, still exact) and writing
  loops plainly (for(i...) instead of next-trick/cursor loops). OptionGcXYGet 16->12. Lever: rows whose sidecar uses
  -fno-gcse/-fno-strength-reduce crutches can drop a lot when rewritten plainly under the TU's profile.
- Round 6 (~11:20Z). Rounds 5-6: no new matches; still_anime 30->25; GameLoop gated+recorded after main's
  GameMain re-profile (tip b85020cb). Parked ~20 mid rows (notes in claim ledger + sidecars). Mid lane's free rows are
  now mostly deep register-allocation ties; next: remaining fresh mid (MMcMkDirSub, SetLine, get_shortest_root,
  pad_stagesel) or deep lane. Trials: one compile stream (tb.py xargs -P 1) per main's CPU rule.
- Round 4 (~10:40Z). Round 3: _EventMeteorAnim MATCH (recorded tip 39f48680). Round 4: no match;
  _EventCatapultExec 30->17, set_camera_player 24->8, SetLightMotion re-profiled to 991111a (13), LevelContOfView 29 parked.
- Round 2 (2026-11-19 ~10:15Z). Round 2: no matches; general_object_clip2 34->28; parked ShiftOfView,
  draw_sheet, set_complement_pos (profile-blocked: best scores need a profile no exact TU sibling uses),
  move_to_target_org 12, CHumanObj ctor 33 (source in shared header 158_HumanObj.h).
- Tools: scratchpad `tr.py`/`tb.py` (Windows) push variants to guest `/home/dw2/dw2-cache/s3/t.py UNIT SRC NAME [show]`;
  tb.py runs a folder of variants in parallel and sorts by score. RTL dumps: add `--flag=-dg --flag=-dl` to t.py.
  Write variant files with newline='
'.
- GameLoop MATCH on branch `s3-gameloop-pending` (301277d0, profile 990721 + 991111-01-swap). Not recorded: waits for main
  to re-profile GameMain (Daniel's yes pending), then rebase onto main and gate normally.
- Check the profile first: `python -c` over the TU's exact sidecars; gate refuses a profile no exact sibling uses
  (an empty TU is fine). Override profile in trials with env T_COMPILE='[...]' (t.py/tb.py).
- Parked: Scene04 Init 18, Scene01 Init 13, check_chara_coregion 14, RunOpening 14 (sidecar notes list what was tried).
- Levers that worked: function-scope shared temporaries (square/degrees across phases) pin FP regs; reload a pointer
  (c = p->actor) to recover an original copy; move an address/pointer statement ahead of a packed value.
- Earlier levers: a single flag set after a block (reorg fills the branch delay slot from the target, so one
  assignment gives the original's duplicated stores, and fewer refs shift global-alloc priority); per-site helper
  variants where two inline call sites issue constants in different orders; store order inside crossjumped tails.
- greg/lreg priority = floor_log2(refs)*refs/live (refs weighted x2 inside loops); use the dumps to see which pseudo
  outranks which before guessing.
