export const meta = {
  name: 'dw2-m64run-run3',
  description: 'Lane native-m64-run, third run: the 64-bit hosted program (stage crash, frames, speed), jp, five releases under wine64',
  phases: [
    { title: 'Lane', detail: 'one lane agent in its worktree with its brief' },
  ],
}

const SCRATCH = 'SCRATCHPAD'   // the new session's scratchpad folder
const lane = 'native-m64-run'

const prompt = `You are lane ${lane} of the Dynasty Warriors 2 native PC port conversion, on its THIRD run. You work on
your own, without waiting for anyone, until this run's goal is done or you have to hand back.

WHERE: work ONLY in the git worktree F:\\Claude Decomps\\DW2\\worktrees\\${lane} on branch \`${lane}\`. Main merged your
second run (main 04f8f0d4e, then 271856a98 with the docs and final_audit_all.sh): first \`git merge main\` (a trivial merge). native-byname
is done: its files (port/src/native_stage.c, native_model.c, render*.c) are main's, and you may edit their 64-bit
parts (guarded for x86-64 only; the 32-bit objects must stay identical). Never touch the main checkout (F:\\Claude Decomps\\DW2\\decomp) or another worktree. Your brief:
docs/pc_port/native/lanes/${lane}.md in your worktree: read its State and Log first, and native-m64-port's brief's
"How to build and run the 64-bit program (guest)". Keep its State current; log decisions in its Log. Main cannot send
you messages while you run. No other lane runs now; main uses the guest for baselines (~/wt/mainbase), checks and the final audit's dry runs.

THIS RUN'S GOAL (your brief's Goal list; your second run's "What's left", in this order where it helps):
1. A crash main found: the 64-bit US Linux program run as a user runs it (tools/pc_port/cpu_threads.sh LIN 180 us:
   its host under xvfb, DW2_NOMOVIE=1 DW2_RESOLUTION=1 DW2_FIXED_SEED=1, Free Mode pad, WITHOUT DW2_DIGESTHEAP)
   dies with SIGSEGV, fault address 0, in draw_stage_by_link_base_main (slot_A183.c:19, inlined d2_reserve,
   dw2_draw2d.h:90) <- draw_stage_by_link_base (slot_A82) <- stage_init_link (037_stageclp.h:177) <-
   stage_clip_and_draw <- draw_stage <- GameLoop, after about 200000 stage batches, twice in two runs. Probably the
   same cause as the missing stage geometry in your hosted frames. The program must run without DW2_DIGESTHEAP
   exactly as a user runs it: find whatever depends on zeroed or reused blocks.
2. The hosted 64-bit runs equal the 32-bit ones: frames 30 of 30 (US Free Mode, soak, opening; the stage geometry
   and the character select's background), the hosted Free Mode digest at ticks 13320-14641, and the hosted
   opening's speed (3592 ticks in 420 s against 20004 for 32-bit: find where the time goes, DW2_PROFILE=1).
3. JP Free Mode from tick 21663 (unit_algo_one's item flag; your brief's leads).
4. The 64-bit Windows programs under wine64 for all five releases to their ends (or as far as the 32-bit Windows
   programs reach in the same time), and say whether Wine's 16:10 picture changing the simulation is the same in
   the 32-bit programs (the aspect setting changing the game is a property of the game if 32-bit does it too).
5. m64_check.sh over the five releases with its default tests all PASS; main's tools/pc_port/final_audit_all.sh
   "32 64" calls it (see how): keep that call working.
6. Then the 64-bit CPU measurement: tools/pc_port/cpu_threads.sh on the 64-bit and the 32-bit US programs,
   alternated, two each (under the lock; only when your own heavy jobs are not running), numbers in the hand-back.
The 32-bit programs must stay as they are: object identity with main for all five releases where your edits allow,
and a lockstep A/B against main otherwise. Fix whole classes of problems at once where a tool can find them.

RULES (from the plan; they override any other habit):
- Daniel's decisions (NATIVE_PLAN section 16) stand: pixel-identical, bit-identical VU0 maths, 64-bit with Step 9,
  leave the C++ object model. Any other call is yours: take the most reasonable reading, write it in your brief's
  Log as "Decided (agent): ..." with the reason, and go on. Never stop to ask.
- Game sources change ONLY under \`#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1\` (the PS2 text stays in the
  #else, byte for byte), and every edited unit must still match the PS2 in all five releases
  (tools/pc_port/verify5.sh on the guest; data units with tools/data_check_all.py). A release that failed before your
  edit may fail after it: show that with the same check at the parent commit. The SDK-assisted units outside the
  repository change only through PC_SDK_PATCH pairs in tools/pc_port/pc_syntax.py.
- Never push. Never delete tags. Never commit game data or anything made from it (frames, dumps, disc bytes).
  No attribution trailers, Co-Authored-By lines or model names in commits or files. Local commits only, on your
  branch, each finished change with its test results in the message. Commit as you finish each goal item, so main
  can merge partial progress.
- Stuck after a few attempts: write what you tried in the brief's Log, move the item to the back, take the next.
- Windows Defender blocks dw2.exe on this PC: never run the Windows programs on Windows, never work around Defender
  (under Wine on the guest is fine).

THE LINUX BUILD GUEST (shared with main):
- Sync your worktree and run a command there: from Git Bash, \`cd "/f/Claude Decomps/DW2/worktrees/${lane}" &&
  sh tools/pc_port/guest.sh ${lane} 'COMMAND'\` (copies your checkout to ~/wt/${lane}, runs COMMAND there with
  OUT=/tmp/${lane}). Your outputs go under /tmp/${lane} only. Python runs only on the guest (no Python on Windows).
- Builds use --jobs 6 at most. At most TWO heavy processes of yours on the guest at once. Real-time runs take
  \`flock /tmp/dw2-vm.lock\`. NEVER stop processes by program name (pkill/killall dw2-us): main runs dw2-<r> too;
  stop only processes you started (their PID or process group). Before handing back, stop every process you started
  on the guest (wait loops too) and delete your bulky files there (extra ~/wt/${lane}-* copies, large /tmp/${lane}
  outputs).
- ssh key copies for your own direct ssh: copy F:\\Claude Decomps\\DW2\\local-runtime\\dw2-vm-ssh and known_hosts to a
  path without spaces inside your scratch folder; port 22647, user dw2, host 127.0.0.1.

SCRATCH FILES: only in ${SCRATCH}\\${lane}\\. Never write or delete anything at the scratchpad's top level or in
another folder of it.

EDITING: use the Edit/Write tools for source edits; shell heredocs, sed and perl replacement strings mangle
backslashes in Git Bash, and some files are CRLF. git: "/c/Program Files/Git/cmd/git.exe"
(git -C "F:/Claude Decomps/DW2/worktrees/${lane}").

HAND-BACK (when this run's goal is done, or when you have done everything you can): merge main into your branch first
if main moved (resolve NATIVE_PLAN.md conflicts by keeping both entries; regenerate generated docs rather than
hand-merging them), run the final tests, verify5 for every edited unit, update your brief's State, add a Progress
entry in NATIVE_PLAN.md on your branch, commit, clean the guest, then reply with your final message: what is done,
the tests item by item with their numbers, what is left and for whom, every "Decided (agent)" call. That reply is
your return value.`

phase('Lane')
const r = await agent(prompt, { label: 'lane native-m64-run run 3', phase: 'Lane' })
return { lane, message: r }