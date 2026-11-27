# DW2 workflow v2 (2026-11-19, layout changed 2026-11-25)

This is the working sheet for every DW2 session (main, s2, s3; s4 and s5 are retired). It applies the HW:DE workflow v2 to the PS2
target. Read this, `AGENTS.md` and your handoff note (`docs/local/handoff_<session>.md`) at the start of a
session; open other docs or disassembly only for the function in hand. Where an older note disagrees, this
page wins; `AGENTS.md` still holds the project's standing rules.

## Decisions in force (Daniel, 2026-11-19)

1. (Changed 11-25, Daniel: "Yes please proceed" to the seven recommendations.) Three sessions: main plus two
   row-owning lanes, s2 and s3. See "Layout of 11-25" below; where it differs from older text, it wins.
2. main refreshes `status/ledger.json` and `status/progress.json` after each full proof (the ledger is no
   longer frozen); matching sessions never edit `status/`.
3. A new match may use only a compile profile (compiler, assembler, `-G`, language, `--flag`s) that an exact
   unit in the same TU already uses on main. No new `--flag=-fno-...`. Mixed TUs stay as they are and get
   audited in the closing round. `gate.py` enforces it. Re-profiling an already exact unit is allowed
   when it stays MATCH and that makes its TU uniform (Daniel, 11-19 10:46Z): land the sibling's
   re-profile first (through the gate), then the new match uses that profile.
4. The tool lane (s2) may build and pin a new opt-in patched cc1 (short-loop patch 06), regression-tested on
   every exact function in the affected TUs. No maspsx-style `.s` rewrite step for now.
5. Two helper subagents per lane, none on main (11-25). Their limits are unchanged: tie-break and climb analysis on the session's own claimed rows, permuters at
   `-j1`, no installs (the session reviews and gates every result).
6. No ChatGPT/Codex slots.
7. Unchanged from 11-18: any change that yields a whole-function byte MATCH is allowed (volatile, unused
   locals, dead code, prototype or type changes in your unit) when tagged `FAKEMATCH:` with what the original
   does. Inline asm (except the zero-byte `__asm__("" : ...)` and the local `register T v asm("$N")` of decision 10), `.word`/byte emission, copied bytes and guessed bindings stay banned. Shared-header
   changes go through main.
8. Local commits only. Nothing is pushed. No Drive uploads.
9. Standing approval (Daniel, 11-19 16:53Z, in main's thread): "take the recommended option on compiler
   patches, profile changes, shared header or macro changes, and helpers, as long as every existing match
   stays exact and the change is re-proved." Main and the lanes apply it themselves (full proof for header
   and tool changes; helpers within guest capacity). Ask Daniel only when there is no clear recommendation,
   when a choice changes the goal, or when a step cannot be undone (pushes, deletions, anything off this PC).
10. Rules are guidelines (Daniel, 11-26 00:17Z): "If rules need to be modified or changed for a byte match function to happen,
   you a free to do so. Rules are moreso guidelines for this and the objective is just to have a byte matching decomp." Any rule
   on this page or in `AGENTS.md` (profile limits, shared headers, macros, FAKEMATCH devices) may be changed when that is what a
   byte MATCH needs. Earlier blocking rulings can be reopened under it. What stays: every proof keeps every existing match exact,
   only `tools/check.py` byte comparison counts, the device is tagged (`FAKEMATCH:` or tier `exact-macro`) so the source says
   what it is, and steps that cannot be undone (pushes, deletions, anything off this PC) still go to Daniel. Main records each
   rule change here with the row it served. Changes so far:
   - 11-26 00:45Z: `EE_VU0_COLLISION_PROJECT_FLAGS` in `include/ee_macros.h` (CollideWithParticle; the 11-25 "lead only" NO
     is withdrawn). Its devices are named in the header comment.
   - 11-26 01:15Z (s3's request): `gate.py` accepts a zero-byte asm statement, `__asm__("" : ...)` with the empty template on
     the same line as the keyword, when it carries a `FAKEMATCH:` tag (line or comment above). It is a scheduling or register
     barrier and emits nothing. A non-empty template, `.word`/byte emission and register-asm variables stay blocked.
     For SetGraphicMode (best draft 52) and OptionAnimeCommandMove (40).
   - 11-26 02:48Z (s3's request, patch 16): two opt-in compilers for that device, `2.9-ee-990721-divnop-1104-easm` (an
     empty-template asm takes no sched2 issue slot) and `-easmdel` (it is deleted at the start of sched2, so it orders only
     sched1 and register allocation). Both are -divnop-1104 for every function without such an asm (457 of 457 exact 1104
     units MATCH on each), and `gate.py` counts them as their -divnop-1104 sibling profile. Reconstructions, not historical
     (status/toolchain_b.md). For SetGraphicMode (asm52 draft 52 -> 46 on -easmdel), OMakeMsgVifgt, Ls5Make.
   - 11-26 04:58Z (s3's request r48, patch 17): `2.9-ee-990721-divnop-1104-eglue` and `-eglue-easm` (17 on -divnop-1104, or on
     -easm): before reload a non-volatile empty-template asm on pseudo operands (outputs also inputs) takes no part in sched1 except
     that it stays after its operands' setters; it stays right after the insn before it and readers of its operands move across it.
     After reload it keeps its dependences (and on -eglue-easm takes no issue slot). Both are -divnop-1104 for every function without
     such an asm (457 of 457 exact 1104 units MATCH on each); `gate.py` counts them as that sibling. Reconstructions, not historical
     (status/toolchain_b.md, section 17). For SetGraphicMode (bf42 draft 42 -> 36 with `__asm__("" : "+r"(frame))` after line 47).
   - 11-26 05:40Z (s3's request r50, patch 17b, same two profile names): flow never deletes such a glued asm as dead, even when its
     outputs are unused afterwards. 457 of 457 exact 1104 units MATCH on both. For SetGraphicMode (eg36 plus an asm after the
     disp[1] DH store: kept, but 133).
   - 11-26 06:07Z (s3's request r52, patch 17c): `2.9-ee-990721-divnop-1104-edetach` and `-edetach-easm` (17 and 17b plus 17c, the second
     also 16): before reload such an asm is taken out of the insn chain for sched1 (its deaths go to the latest earlier reader; the insn
     before it only stays after the asm operands' setters) and put back right after that insn once sched1 is done; if a death cannot move
     it is glued as on -eglue. 457 of 457 exact 1104 units MATCH on both; `gate.py` counts them as -divnop-1104. For SetGraphicMode
     (eg34 plus a second `"+r"(frame)` asm after the disp[1] DH store: 76 on -eglue, 11 on -edetach).
   - 11-26 06:35Z (s3's request r53, patch 17d, folded into both -edetach profiles): an output-less empty asm with register inputs,
     `__asm__("" :: "r"(v))` (volatile by definition), is no scheduling barrier in either pass and is taken out of sched1 like the
     others, so it only adds one reference to each input. A barrier is still `__asm__ __volatile__("")`. For OMakeMsgVifgt.
   - 11-26 07:44Z (s3's request r55): `2.9-ee-990721-divnop-1104-edetach-easmdel` (-edetach-easm plus 16b): before reload it is
     -edetach; every empty-template asm, 17c's reattached ones included, is deleted at the start of sched2. 458 of 458 exact 1104
     units MATCH on it; `gate.py` counts it as -divnop-1104. For OMakeMsgVifgt (ed6 6 -> 4, bh137 137 -> 130).
   - 11-26 07:5xZ (s3's request r55): `gate.py` accepts a one-line local register-asm declaration, `register <type> <name>
     asm("$N")` or `__asm__("$N")` with N 0-31 and an optional initializer, inside a function body and tagged `FAKEMATCH:` (line or
     comment block above, as for the empty asm). It pins one variable to a hard register and emits nothing. File-scope register
     variables, named registers, two declarators or code on the same line, and any other asm string stay blocked. For OMakeMsgVifgt
     (MATCH on s3 1228a9f5, -edetach-easm: the right edge held in `$2` so `li v0,1` waits for its stores in sched1).

## Layout of 11-25

State at the reset: 3,638/3,704 functions, 1,066,696/1,183,728 B (90.11%), 66 rows and 117,032 B left. The 11-20
stop was the account's weekly usage limit, hit by five sessions plus up to about ten helpers.

| Session | Owns (`docs/census/owners.tsv`) | Rows | Bytes |
| --- | --- | ---: | ---: |
| s2 | score 5 to 60 (`_SetEvScheduler`, `ChaseOfView`, `OCommandMsgOnOff` ...), plus the tool lane | 19 | 33,644 |
| s3 | score over 60: `Bri_*`, `SetupObjects`, `init_minimap` and the other rewrites | 34 | 72,000 |
| parked | none since 11-25 18:47Z: the 12 rows left (score 1 to 4 compiler ties and the three `docs/census/residue.md` rows) are s2's; the counts in this table are the reset's | 0 | 0 |
| main | no matching rows: headers, tools, profiles, full proofs, the two profile blockers below | | |

- **Owned rows.** `claim.py` hands out and takes only your own rows; nobody else can take them. A claim lives 24 hours
  without an event. Stay on a row while its score is still falling; move on at the cap and say so in the sidecar. An
  owner gives a row away only through main (edit `owners.tsv`, commit, then tell the other lane).
- **Parked rows (reopened 11-25 18:47Z with Daniel's yes).** The 12 rows parked at the reset are s2's. Retry each with a fresh
  helper: read the sidecar history first, do not repeat a recorded hypothesis, keep the context cap below (225k, helpers 25 calls), and
  record any new finding in the sidecar. A row that stays unmatched after the retry keeps its source as labelled
  non-matching C (see Leftovers); a new parked row needs main to change its owner.
- **Tool-lane attempt (s2, two working days at most).** Four parked rows need a different sched2 issue order
  (`draw_event_flag`, `msSePointEnv`, `g_EventSetCinemaScope`, `g_SetEventNameDynamic`): the original issues an insn
  our haifa ready list ranks one slot off. Look for one sched2 ranking rule that fixes them and changes no exact function in the 1,414
  990721-family units. Already rejected, do not repeat: keep no-op moves until jump2, interblock and region limits,
  `%` on mulsi3_mult3, the short-loop pad rule, cse path-follow rules (memory `dw2-reload-patches`). Stop after two
  days and log the result in `docs/census/residue.md`.
- **Profile blockers (main): done 11-25.** 141_ClothObj is uniform on 990721-divnop/991111a (vu0LoadMatrix passes element
  addresses) and 135_OpeningManager on 990721-divnop/991111-01-swap, so divnop matches there are legal. 008_mdlview
  (990721/991111-01-swap) and 072_mainknj (990721-divnop/991111a) are uniform too. One profile, 990721-divnop-olddor with
  991111-01-swap, matches 1,427 of 1,482 exact units: try it first on any row (docs/census/matrix_1125.tsv). Re-profiled
  11-25 (16:05Z, 333 sidecars, 350 of 350 functions MATCH): the 27 uniform TUs with open rows now use that profile, so a
  new match there may use it. 010_motion stays on 990721-shortloop/991111-01-swap (all 6 exact units already use it, and
  set_interpolate_motion scores 17 there against 31 under the common profile). The same-file profile rule itself stays.
- **Single-function TUs (Daniel's yes, 11-25 20:17Z).** With no sibling to anchor the same-file rule, a row may use any
  compiler/assembler pair that is already uniform in another TU with at least two exact functions, with the flags that TU
  uses and no extra flags of its own. The full object must be a byte MATCH; a score alone is not a reason to move. If
  several pairs match, take the one with the most exact units. Record the choice in `docs/census/profile_exceptions.md`.
- **Common profile since 11-25 21:57Z: `2.9-ee-990721-divnop-1104`** (990721 + patch 02 + Sony's historical 4 Nov 1999 reload fix,
  patch 15) with `991111-01-swap`. It replaces the reconstructed reload rules 07, 08 and 11 to 14; every sidecar that used -olddor or
  -divnop-olddor was moved to it with its own assembler and flags (full proof: 3,691 exact, none lost). Where this page or a sidecar
  history names -olddor or -divnop-olddor, use -divnop-1104. Details: `status/toolchain_b.md`, last section.
- **Guest scratch on disk.** `/dev/shm` in the guest is wiped when the last SSH session of the user closes. Keep anything that must
  live past one command in `/home/dw2/dw2-cache/<session>/`.
- **Scores.** The queue and `owners.tsv` use the second 11-25 rescore (after the re-profile): `RenderTriangleScissor` 36 -> 28,
  `check_near_unit` 53 -> 47, `draw_model_vu1` 109 -> 91, `MKNJ_DrawName` 141 -> 133, `CreateFlagData` 220 -> 174,
  `KCNT_DrawCombo` 389 -> 373; 060_briefing (re-profiled 16:12Z, 27 exact units, `g_get_heiryoku` keeps -fno-gcse): `Bri_main` 916 -> 882,
  `Bri_init` 1217 -> 1183. No row got worse. Only `SetLightWithLocal` is still profile-blocked (14 on its own profile, 18 legal);
  `SetAutomaticLightInfo` 359 and `CollideWithParticle` 50 are now legal.
- **Context cap.** Check `mcp__ccd_session_mgmt__get_usage` (context, `self`) after every finished row. At about 225k
  tokens total (about 74k of that is fixed prompt and tool overhead, so 150k of work; set by the coordinator 11-25 under
  decision 9): update the handoff, commit, gate, record, then ask the coordinator to start a fresh thread from the
  handoff and end. The 11-19 lead sessions averaged 420k to 555k per call. Helpers: one row each, fresh for each row, told to
  stop and report after about 25 tool calls (coordinator, 11-25 21:11Z; it replaces 150k tokens or 120 calls). A helper cannot
  check its own tokens (its estimate runs about 40% low; 28 calls measured 196k and 52 calls 285k), so cap calls, and ask for
  fewer, larger batches. Do not resume a finished helper.
- **Weekly cap.** Read the weekly percent before every helper launch. At 80% launch no new helper. At 90% wrap up:
  park or release claims, commit, gate, record, write the handoff, tell the coordinator, stop.
- **Rewrites (s3).** For a row over about 400, spend a first pass on a plain rewrite from the listing instead of
  climbing the old draft, and bank the size and block structure before registers.
- **Leftovers.** A row that never matches stays as labelled non-matching C (`"state": "nonmatching"`, best
  full-object score), and the link stage keeps the original bytes there (docs/LINKING.md). The lanes finish when a full
  week yields under 1 KB.
- **Merging.** `docs/wf/cycle.py` runs without a Claude session (see main's merge cycle). Read
  `.git/dw2-ledger/ALERT.txt` at every start; it exists only while something is wrong.

## Region work: the US build (Daniel 11-26 15:33Z: US matching runs now, beside the last JP row)

One source tree builds every region. `include/region.h` defines `DW2_REGION` (Japan 0, the default; US 1);
`tools/verify_all.py --region us` passes `-D DW2_REGION=1` (config/regions/us/region.json) and checks each unit at
its US address in SLUS_200.79 (`inputs/extracted/`, ignored by Git) with bindings re-based from the JP ones
(`tools/region.py`). Results stay keyed by the JP address; `status/us/{ledger,progress}.json` lists US addresses.

- **Rows.** `docs/census/us_queue.tsv` (424 open US rows from the 11-26 proof) with owners in
  `docs/census/us_owners.tsv` (whole TUs: s4 and s5, KMakeSp s2). Easiest first: `operand` (constants, struct
  offsets, strings), then `small_edit`, `reloc_anon`, `moderate`, `structural`. `new` rows (44 US-only functions)
  are region-only units (below).
- **The edit.** Keep the Japanese code byte-identical. Put the US difference under a guard:
  `#include "region.h"` then `#if DW2_REGION >= DW2_REGION_US ... #else ... #endif` (a later region extends the chain).
  A struct-offset change is a guarded member; a changed constant or string is a guarded value. No other device is new.
- **Legacy units** (`jp_unit_kind` legacy in us_owners.tsv; sources in `src/legacy/`, pinned by hash) cannot be
  edited: `python -B docs/wf/migrate.py SYMBOL` copies the unit to `src/<group>/<tu>/<symbol>.c` with its own
  profile and bindings; edit the copy. The gate accepts its already-exact functions as a region migration when the
  JP proof keeps them MATCH.
- **Region-only units** (`new` rows: no `jp_address`). Write the function as plain C in its own unit next to the
  TU's units, the whole source under `#include "region.h"` / `#if DW2_REGION >= DW2_REGION_US` ... `#endif`, with a
  sidecar `"functions": []` and `"functions_us": ["0x29e578", ...]` (US addresses; `python3 -B tools/region.py
  only --tu 058_mobcon` lists the rows and prints the key). Reuse a sibling profile; any bindings go in
  `"bindings_us"` (US addresses). Japan never builds such a unit (verify_all, check_changed and link_build skip it),
  so the JP proof, JP ledger and JP link stay as they are. rtry prints its rows with jp `-`; gate step 8 needs them
  MATCH and checks us_owners.tsv; the cycle's US proof makes the rows exact in status/us. Example:
  `src/game_c/058_mobcon/GetEventTable.c`.
- **Trials.** `python -B docs/wf/rtry.py SRC [--diff SYMBOL]` copies the edited source, sidecar and bindings into
  your guest checkout, checks JP and US with `verify_all.py --only-source` and restores the checkout. Both columns
  must say MATCH (JP must stay MATCH for an exact unit). A unit whose US bindings cannot be derived takes a sidecar
  `"bindings_us"` file (same format as `bindings`, US addresses) only for the entries rtry reports as not derived.
- **Gate.** Unchanged commands. Step 8 checks the changed src/ units against the US executable: a US-exact function
  that stops matching blocks, and a newly US-exact function must be yours in us_owners.tsv. `--record` banks the
  US gains in tips.jsonl (`region_new_exact`).
- **Cycle.** After merges that changed src/, include/, tools/ or config/, cycle.py runs the full US proof
  (`docs/wf/region_proof.py`, about 7 min) and fast-forwards main to a `status/us` refresh commit when the US-exact
  set grew. A lost US-exact function is an ALERT.

## Region work: Europe (SLES_500.57, made from the US build)

`include/region.h` `DW2_REGION_EU` 2; `config/regions/eu/region.json` (`"parent": "us"`; functions.csv also gives each
row its `us_address`). Every existing guard is `>= DW2_REGION_US` / `< DW2_REGION_US`, so Europe builds the US side of
each one with no edit, and Japan and the US preprocess as before. Inputs: `inputs/extracted/SLES_500.57`.

- **Rows.** `docs/census/eu_queue.tsv` (the open EU rows of the first EU proof; `diff_class` is US to EU, since the
  source builds the US code) with owners in `docs/census/eu_owners.tsv` (whole TUs over s2, s3, s6, s7, s8).
- **The edit.** Keep the Japanese and US code byte-identical. A European difference goes inside the US side:
  `#if DW2_REGION >= DW2_REGION_EU ... (Europe) #elif DW2_REGION >= DW2_REGION_US ... (US) #else ... (Japan) #endif`.
- **`us-only` rows** are the US-only units: their sidecars now list `"functions_eu"`; the ones with `"bindings_us"`
  need a `"bindings_eu"` (EU addresses). **`new` rows** (no US counterpart) are region-only units under
  `#if DW2_REGION >= DW2_REGION_EU` with `"functions_eu"`.
- **Library.** The EU SDK libcdvd/libkernl are release 1530 (JP and US: 1510); the EU .mdebug has one more file
  (`../Math3D.h`, two C++ inline functions with no TU of their own; eu_queue gives the neighbouring TU).
- **Lane loop (EU).** Take your rows from eu_owners.tsv (whole TUs; no claim.py). Edit under the EU guard, then
  `python -B docs/wf/rtry.py SRC` (checks JP, US and EU: every region with a status/<r>; `--region eu` for EU only).
  JP and US must stay MATCH where they were. Commit, `python -B docs/wf/gate.py` (step 8 checks US and EU: no
  region-exact function lost, a newly EU-exact row must be yours in eu_owners.tsv), then `gate.py --record`.
  main merges; the cycle's EU proof (region_proof.py, guest wt/maineu) refreshes status/eu.
- **US-only units in Europe.** A sidecar that lists `"functions_eu"` claims the unit exact in Europe too (step 8
  requires MATCH there), so add `functions_eu` (and `bindings_eu`) only when rtry shows EU MATCH.

## Region work: France and Germany (SLES_500.58, SLES_500.59, both made from the European build)

`include/region.h` `DW2_REGION_FR` 3 and `DW2_REGION_DE` 4; `config/regions/fr` and `config/regions/de` (`"parent": "eu"`;
functions.csv gives each row its `eu_address`; all 3,737 rows have one). Every guard is `>=`/`<` US or EU, so both build
the European side of each one with no edit. Inputs: `inputs/extracted/SLES_500.58` and `SLES_500.59`.

- **The edit.** France and Germany are siblings, so a French or German difference tests `==` inside the EU side and
  keeps the European code last: `#if DW2_REGION == DW2_REGION_FR ... #elif DW2_REGION == DW2_REGION_DE ... #elif
  DW2_REGION >= DW2_REGION_EU ... (Europe) #elif DW2_REGION >= DW2_REGION_US ... (US) #else ... (Japan) #endif`. A change
  both made the same way may use `>= DW2_REGION_FR`. Japan, the US and Europe stay byte-identical.
- **Rows and owners.** `docs/census/fr_queue.tsv` / `de_queue.tsv` with `fr_owners.tsv` / `de_owners.tsv`. A TU's FR and
  DE rows belong to the same lane (one guarded edit usually serves both).
- **Region-only units** (`"functions": []`) list `"functions_fr"` / `"functions_de"` only where France / Germany MATCH;
  a `"bindings_eu"` override needs its own `"bindings_fr"` / `"bindings_de"` (French and German text moves the data).
- **Lane loop** as for Europe: rtry checks every region with a status ledger (JP, US, EU, FR, DE), gate step 8 the same.

## Layout

| Thing | Where |
| --- | --- |
| Root checkout (main session, branch `main`) | `F:\Claude Decomps\DW2\decomp` |
| Session worktrees (branch `matching-sN`; s4, s5 idle) | `F:\Claude Decomps\DW2\worktrees\sN` |
| Shared ledger (claims, gates, tips, merges, scoreboard, proof base) | `decomp\.git\dw2-ledger\` |
| Ranked queue | `docs/census/queue_MMDD.tsv` (rebuilt by main with `docs/wf/queue.py`) |
| Guest VM (14 vCPU, 16 GB) | `local-runtime\Start-Dw2BuildGuest.ps1`; SSH 127.0.0.1:22647 |
| Guest proof checkout with runtime | `/home/dw2/dw2-cache/full158/checkout` (do not edit) |
| Your guest checkout | `/home/dw2/wt/<session>` (`docs/wf/vm.py setup` / `sync`) |
| Your guest scratch | `/home/dw2/dw2-cache/<session>/` |

All `docs/wf/*.py` run with the Windows Python from your checkout: `python -B docs/wf/<tool>.py`.

## The loop for a session

1. **Get functions.** `python -B docs/wf/claim.py next --lane LANE --n 3` hands out the top free rows of your
   lane and claims them in the same call. `--dry` only lists. `--parks` also lists parks idle for 2 hours or
   more (read the note; take them with `claim.py take`). For one you picked yourself:
   `claim.py take SYMBOL --note "..."`; it is refused while another session's claim is live.
   `claim.py who SYMBOL` shows the owner. Claims go stale after 24 hours with no event: `claim.py renew`.
2. **Read the sidecar history first.** Every `.unit.json` keeps the trial history. Do not repeat a recorded
   hypothesis. Then compile trials in your guest scratch folder (pattern:
   `local-runtime/lane-kanji-register-packet.py`; `tools/diff.py` scores, `tools/check.py --relocate` decides).
3. **Caps.** Score 10 or less: 20 minutes. Score 11-50: 30 minutes. Larger: 45 minutes, unless the score is
   still falling fast. When the cap runs out: write one short history key in the sidecar, install the source
   only if the full object scores lower, then `claim.py park ADDR --note "what is left"` and move on. A
   fresh far draft rewritten plainly from the listing often beats polishing an old one.
4. **Three times makes a rule.** When a lever closes three functions, tell main in your round report (or
   sooner): main turns it into a sweep script or climber transform over every remaining unit.
5. **Install a MATCH.** Write the source and sidecar on Windows (`"state": "exact"`, drop `"score"`, keep the
   right `"tier"`, add one short key naming the decisive change, tag any device `FAKEMATCH:`). Commit on your
   branch. Then `python -B docs/wf/gate.py`. Only on `GATE OK` run `python -B docs/wf/gate.py --record`.
   main merges recorded tips; never merge into main yourself.
6. **Fresh starts.** Update `docs/local/handoff_<session>.md` (lane, claims in hand, what you tried, levers
   that worked) every round, and restart from it at about 225k tokens total (Layout of 11-25). The ledger carries the state.

## What the gate checks

`docs/wf/gate.py` proves the committed HEAD in your guest checkout with `docs/local/local_verify.py`
against the proof base, and blocks on: uncommitted changes; matching sessions touching anything outside
`src/`, `docs/census/notes_*` and `docs/local/handoff_<session>.md`; added inline asm or byte emission; an added
`volatile` without a `FAKEMATCH:` tag on its line or in the comment block directly above; a newly exact
function you have not claimed or that main already has; a profile no exact same-TU unit uses; and any
regression, invalid result or non-MATCH among the newly exact functions. A header change needs a full proof:
the gate says so, and main runs it.

## Lanes (queue of 11-19: 253 functions, 320,340 B; kept as history, ownership is now `owners.tsv`)

| Lane | Rows | Bytes | Who | What |
| --- | ---: | ---: | --- | --- |
| `tool` | 7 | 2,884 | s2 | short-loop patch 06 (`InitDispList`, `InitDispData`, `init_event_motion`, `InitSelectCharaModels`); tail-call condition probe (`kpmDispSetTags`, `kpmDispCreate`); `InitFaceAnim` NOP |
| `near` | 48 | 32,676 | s2 after tool work, s5 later | score 10 or less; compiler-dump tie-breaks (`status/nearmiss_analysis.md`), climber, permuter |
| `donor` | 43 | 68,668 | s5 | 3+ exact siblings of the same name family in the TU (`scenario_*`, `GDISP_*`, `OptionOp*` ...): copy the closest exact sibling, rewrite where the listings differ |
| `mid` | 55 | 50,216 | s3 | score 11-50, fresh rows first |
| `far` | 60 | 63,340 | s4 | score 51-200, most bytes per point first |
| `deep` | 36 | 73,944 | s4 after far, s3 after mid | score over 200 |
| `giant` | 4 | 28,612 | anyone | only when every lane runs under about 1 KB/h |

Giant notes (s4, 11-19, two xhigh rounds without a bank): `Bri_main` and `Bri_init` carry 990721-divnop, which
no exact `060_briefing` unit uses, so a match must come under the sibling profile (990721, no divnop).
`ChaseOfView`'s last blocker is the MOVE_REAR frame-address pseudo held in s0 across `sceVu0ScaleVector`
(6 sites) where the original rematerializes it; exact `MoveRearOfTarget` keeps it in s0 too, so the cause is
the surrounding source shape, not the compiler.

(11-19 rule, superseded by ownership.) A session under 2 KB/h for a full round moves to the best-yield lane on the scoreboard. When your lane
has no free rows, run `claim.py next --lane any --n 3` (all lanes in order) and `--parks` for parks idle 2 h+
(read the note, bring a new lever); never sit idle and never take a live claim.

Profile-blocked rows: a recorded score that needs a profile no exact same-TU unit uses is not a real
distance. `docs/wf/rescore.py` rescores those rows under the allowed profiles (`docs/census/rescore_*.tsv`);
use that score. Guest CPU is shared: one compile stream per session and permuters at `-j2` at most.

## main's merge cycle (hourly, scripted since 11-25)

`python -B docs/wf/cycle.py` starts the guest if needed, runs the merge below, commits a rebuilt queue, prunes old
`~/wt-runs` directories above 80% inodes, and writes `cycle.log` and (on trouble) `ALERT.txt` in the ledger. It skips the
merge while main has uncommitted work. A Windows scheduled task runs it every hour once registered (handoff_main.md).
main reads `cycle.log` at each start, runs the full proof when the log asks for it, and handles every ROLLED BACK
line. By hand, in the root checkout on `main`: `python -B docs/wf/merge_all.py`. It merges each session's newest recorded
tip one at a time, re-proves main in `/home/dw2/wt/main`, rolls back any tip whose proof fails, and writes a
scoreboard line (functions, bytes, % of 1,183,728, KB/h per session). After shared-header or tool changes,
and at least once a day, main runs the full proof in the guest (`rebuild_sdk_assisted.py`, then
`verify_all.py --status DIR`), copies the new `status/ledger.json` and `status/progress.json` in, commits
them, records that commit with `merge_all.py --set-base COMMIT`, and rebuilds the queue.

Every report carries the status line from `python -B docs/wf/status.py`, for example:
`3,451/3,704 functions (93.2%) | 863,388/1,183,728 B (72.94%) | plain C 56.77% | 253 left`.

## Levers that matched before (try these before inventing new ones)

Workflow v2 round 1 (11-19, each closed or narrowed rows in two or more lanes):
- Function-scope shared temporaries, now 6+ wins: declare the value once at function scope and reuse it
  (also a float reused as an argument, e.g. the fmodf argument reused for the distance, gives the right FPR).
- Move the stores of a freshly computed value to right after its definition, ahead of unrelated store runs
  (the climber only permutes within a run, so this is a hand move).
- When a constant or address in a packed value lands one register off, put the pointer/address statement
  ahead of the value computation (`_EventMeteorAnim`).
- One flag assignment after a block instead of one per arm reproduces the original's duplicated stores
  (reorg fills the delay slot from the target) and lowers the flag's global-alloc priority (`GameLoop`).
  `--flag=-dg --flag=-dl` dumps (trial only) show pseudo priorities.
- Read through `(base + i)->field` instead of a local pointer in a snapshot loop (`army_data_calc`).
- One load into X then `addu Y,giv,X; move X,Y; addiu Y,Y,k`: the original formed the same address twice and
  reload_cse_regs merged the second sum into a move. Compute it twice through a helper that advances the
  register holding the first sum (`address += which*size`) before the second is formed (3 wins: the
  `Update__9CHorseObj` / `CHumanObj` / `CBaseModelObj` trio; `result_refrection` is the same class).
- Separate goto tests for bit checks stop fold_truthop merging them into one mask (`calc_block_cnt`).
- An explicit `else flag = base;` in a nested if lets reorg fill the delay slot from the fallthrough; fields
  read relative to an earlier constant pointer restore cse's related-value base folding (s5).
- Rotated loop exit: when the original's loop exit sits outside the block window ours rotates, move the `break`
  (or exit test) out of that window so loop.c keeps the original rotation (s4).
- Reaching-register copies: read the global again at the use instead of reusing a local copy; the second read
  becomes the copy the original keeps (s4; BowAiming's read-twice is the same lever).
- A missing co-issue partner in the original usually means a scheduling barrier or a zero-byte no-op move
  (a same-register extendsidi2): look for that before re-ordering statements (s2). An empty
  `do { } while (0)` loop note acts as such a barrier (tag FAKEMATCH; KPutsR2L/KPutsClearL2L).
- Climbs: 400-600 s per run pays off on far rows (OptionAnimeCommandTSMove 97 -> 43); 60 s runs only suit near rows.
- Counter reuse: when a later loop reuses an outer counter, gcse PRE can hoist `i+1` above an inner loop and
  loop.c then never records `i` as a biv, so `i*K` stays unreduced while LICM still hoists invariants. When the
  original keeps a multiply in the loop but hoists constants, reuse or swap counters between loops
  (`InpYNPutFadeOut`: the later quad loop on `j`).
- Inlined division: an inlined helper doing `x / g` folds one divide trap away in gcc 2.9; write the body out
  at the call site (`GDISP_DrawPlayer` 298 -> 2; same cause as `OCommandMsgSetPos`).
- Table indexing stops loop.c hoisting a `lo_sum` out of the loop (`CRYSTAL_MakeCubePacket` 303 -> 206).
- This cc1's fold() calls Cygnus reduce_expression_tree_depth, which rebalances `+` chains: assignment
  subexpressions (`t = a + b; t += c;`) are the plain-C way to keep the original's tree (s4).
- A hoisted, spilled constant is rematerialized at each use, and the register its reload lands in shifts
  reload's spill set for the rest of the block: put one dependent read first as its own statement
  (`level*10+150` before the `hp*30` sum, `set_to_unit_group`). An `int` quotient with `rest -= (short)q`
  keeps the raw quotient where a `short` local sign-extends in place.
- Counter priority: update_equiv_regs doubles a pseudo's live length at each REG_EQUAL constant set until a
  non-constant set, so `if (x != key) { key = x; n = 0; } else n++;` halves the counter's global-alloc priority
  against `n++; if (...) n = 0;` and moves it out of a callee-saved register (`CLightModelObj::AddChunk`).
- decomp-permuter cannot parse C++ (`extern "C"`): C++ rows need hand work, blk.py or stm.py.
- The last use of a value (REG_DEAD) sets sched1 order and local-alloc priority; separate statements also hide
  pairs from reduce_expression_tree_depth (`ExecEvFireSmokeShipOne`).
- Steer gcse by reading a field through `*(p = &f->x)`, directly, or via a cached local per test arm
  (`set_motion_effect`).
- An insn with no in-block dependencies fills the earliest sched2 ALU slot: give that slot to the statement the
  original puts there by placing it at the head of the block (`SetULine`).
- A function-level pointer still live after a loop makes cse2 build the loop bound from it (`draw_minimap`).
- Global-alloc priority is floor_log2(refs)*refs/live: reading a value earlier lengthens its life and flips the
  allocation order (`SetULine`, `check_near_group_detour`).
- Loop-invariant order: a dead store of a constant reorders the hoist slots, and dead stores that enlarge a
  loop let a borderline constant hoist in loop.c's second pass after IV setup (`CModelObj::AddChunk`,
  `GDISP_DrawPlayer`). Dead stores are a device: tag FAKEMATCH. No help on scheduling or allocation ties.
- Alias-set retyping (3 wins: `AddChunkNormalPacket`, `CScene10::Init`, `CScene04::Init`): a one-word wrapper
  struct (`struct XData { XHeader *data; };`) declared as a `union` gets alias set 0, so loads depend on int stores
  as in the original; an int member stored next to int loads retyped as a local enum gets its own alias set and
  drops a false dependency (fixes sched2 ties). Try both on every C++ scene/object row.
- Split a two-set variable (`x = load; x -= 12;`) into single sets (`raw = load; x = raw - 12;`) when sched1
  issues its load too late: plain C, no device (`LoadClut0`). Empirical; sched1 here is haifa, the cause is
  not established.
- Guarded do/while (`i = 0; if (n != 0) do { ... } while (++i < n);`) keeps combine from merging `i = 0` into
  the copied exit test of a for loop (`CalcPolyCamera`).
- `x = 0` gets REG_EQUAL and update_equiv_regs doubles its live length for global-alloc priority; an init that
  only combine folds (`(u32)(u8)row >> 8`) gets none. Use it to diagnose "priority one notch off" swaps.
- Parallel helpers: use per-call temp files in trial drivers; a shared temp file races (s4, s3's t.py).
- Rows on a disallowed `-fno-strength-reduce` profile: loop.c keeps a constant multiplier in a register only when the
  loop body exceeds about 66 insns; extra `item++; continue;` arms (crossjump removes them later) push the loop
  past it, so `mult i, reg` is no longer a giv and nothing is reduced, under the allowed profile
  (`OptionSetAnimeCommandFade`). Splitting `if (a || b) return 0;` into two early returns fixes a REG_EQUAL swap.
- Local-alloc simulator (s3, `docs/local/s3_tools/lalloc_sim.py` and `lalloc_reord.py`, see `lalloc_README.txt`):
  re-runs GCC 2.95 local-alloc for one block of a `-dl` dump, printing each qty's priority and hard register;
  `lalloc_reord.py` moves insn A before B to find the sched1 order that gives the original's allocation; then
  find the source change that makes sched1 issue that order (tied priorities issue in source order). Closed
  `OBackMake`. Use it on any block-local register swap before trying statement orders blind.
  s5's fixed version `docs/local/s5_tools/ls2.py` models DImode qtys, s-register assignment, call crossing,
  hard-register lifetimes and copy suggestions (it reproduces `kpmDispCreate`); `srch.py` anneals over legal
  sched1 orders. Prefer ls2.py.
- PRE drops a global reload across stores to a different symbol; assigning a pointer twice (per-entry address in
  the loop, then the global) hides the store base and keeps the reload (s4).
- Dual-issue filler order: named function-scope constants (`int last = 15;`) declared before a countdown counter
  take the free call-delay slots so the counter init pairs as in the original (s4).
- Consecutive loops: reuse one counter `i`, otherwise PRE hoists the `i+1` latches (s4; see counter reuse above).
- Every `-fno-*` crutch row so far has matched or narrowed on its allowed TU profile once rewritten
  (DMES_InitFont, MKNJ_InitTex, AddPlanePacket, InitFeedBack, OptionSetAnimeCommandFade): never keep a crutch.
- Short-loop padding count (`InitDispList`, `InitDispData`, under 990721-shortloop): the reconstructed pad pass runs
  after regmove and before sched1, so an insn that survives cse/gcse/flow1/combine/regmove counts toward the
  six even if later passes delete it. A loop-copy transient (`for (...; entry = e + 1) { e = entry; e->... }`,
  with dead `e = 0;` before and after the loop) adds one counted insn and the original's NOP count. FAKEMATCH.
  Re-check every row parked for "short-loop NOP count" (init_event_motion, InitSelectCharaModels, InitFaceAnim).
- Zero-byte sched2 filler (`draw_charsel`): pass a value as `long` through a local prototype (FAKEMATCH) so a
  same-register extendsidi2 survives; it prints nothing but takes a sched2 slot. Keep combine from folding it by
  keeping the value live past it (`int never = v != 0;` used later, e.g. `10 + (never & 2)` in a following call's
  argument; combine folds that to 0). Try it on any row whose original lacks a co-issue partner.
- cse path-following merges values across a join the original kept apart: `nb = 0;` placed close before the
  label (not at the function top: cse2's extended block must reach it), a never-taken `goto L`, and
  `L: if (nb) return;` at the join. The label's real use makes cse1 start a fresh block, the boundary survives gcse
  PRE, then cse2 folds `nb == 0` and jump deletes the test: no trace. gcse cprop never folds it (FAKEMATCH, whole
  MATCH only; `get_next_field`). With `nb = 0` too far away a daddu/bne stays in the output. Second form (`CheckInFobj`): label at the join, and `do { nb = 0; } while (0); if (nb) goto L;`
  inside the preceding branch body; the loop notes stop cse1 folding `nb`, cse2 folds the goto later.
- sched1-only barrier (`g_SetEventSpecial`): `{ int never = v != 0; if (never & 2) x.field = 0; }` (the dead arm must
  hold a store). combine folds the test but leaves a jump around the dead store, which ends the block in sched1;
  jump2 deletes jump and store after reload, so sched2 sees one block and no code remains (FAKEMATCH). For rows
  whose sched1 order is wrong but sched2 is fine. Caveat (s5): the jump-around is also a local-alloc block
  boundary, so values live across it become global pseudos; it only works when those values are already global
  (on init_stage_fog and KPutsStandard it fixes the order but breaks the registers).
- Zero-byte filler from combine's block-head USE (`g_SetEventName`): `never = length & 1; memcpy(buf, text, length +
  ((never << 1) & 1));` combine folds the zero and deletes the setter, and distribute_notes leaves `(use never)` at
  the block head, which takes a sched2 slot and prints nothing. `never` needs a real life in another block where its
  natural hard reg is call-clobbered and free, or regclass gives it a stack slot. Works in any block (FAKEMATCH).
- Plain-C alternative for cse merges (`WriteFrameBuffer` 206 -> 86): build an address in an integer reassigned
  step by step (`unsigned a = ctx * sizeof(T); a += (unsigned)this; a += 16; T *p = (T *)a;`) instead of one
  expression; the reassignment makes cse1 drop the product's class entry but keep the constants, so the multiply is
  redone as in the original. No device.
- Negative constant offsets through a cast or macro can reach our 64-bit-host cc1 as unsigned (0xFFFFFFB8), and MIPS
  LEGITIMIZE_ADDRESS splits them into a hi/lo anchor (`addiu a3,t3,-30336; ld 32728(a3)`). Write the subtraction
  directly (`*(s64 *)((char *)p - 0x48)`) to get the original's `ld a0,-72(t0)`. Look for +-0x7fxx anchors where the
  original has small negative offsets (`Bri_main`).
- Block-move climb: s5's `/home/dw2/dw2-cache/s5/blk.py` (now also the central climber, auto3) first moves
  every user of a fresh value right after its definition, then random 1-3 line block moves.
- In sched2 only alias sets separate a load from a later store: a unit carrying `-fno-strict-aliasing` may
  match under the TU default profile with a FAKEMATCH union on the one aliased field (`CheckAttack`).
- The SDK `SCE_GS_SET_*` macro form beats a typed helper for OR-constant grouping.
- Parameter copies into locals can fix callee-saved register order (`general_object_clip2`).
- 990721's sibcall pass refuses a tail call whenever the frame has a stack slot: a function that must end in
  `j callee` keeps its locals in registers (scalars, not a local struct) (`kpmDispSetTags` 218 -> 104).
- Goto loops help some loops and hurt others (goto loses loop notes): try both, keep the better.
- A function that ends in a leaf block (for example a final counted loop that loop.c reverses) makes haifa `find_rgns` drop
  every region, so sched gets no interblock motion in that function. Check this on rows that improve under
  `-fno-sched-interblock` (s3, 11-25).
- `docs/local/s3_tools/vclimb.py` (11-25): random climb over statement order plus per-statement alternative forms in a source
  template (regions `//@{` .. `//@}`, alternatives separated by ` ||| `). It calls `tb.py` next to it, which assumes s3 guest paths; adjust
  those for another session. Closed `MKNJ_SetCharaName` (128 -> 0). Review every winner by eye.
- Once a row is under about 25, the central permuter queue (`docs/wf/permq.py`) takes it when the guest
  has spare cores; do not start your own permuters above `-j2`.

Round 4 (carry widely):
- Declare a temporary once at function scope when the same calculation appears twice (4 of lane V1's 5).
- Write the loop as a goto loop instead of while/for to change register priority (`sceSifExecRequest`).

Rounds 1-3:
- u8/char stores are alias set 0 and block later loads: put a field load before the next byte store. A read
  through a union, char or bitfield pins stores after loads.
- Reusing one function-scope variable across two arms makes it a global pseudo; an in-place `x |= y;`
  removes a temporary that stole an argument register.
- `T *p = &global;` at the top of a loop body changes loop.c hoisting; a typed struct-field view of a big
  global keeps `%lo(sym)` in the base.
- Down-counting loops written up-counting let loop reversal emit the original counter order.
- Caller-side guard plus an inline setter taking the stored values as arguments sinks constant loads.
- A repeated store of the same pointer keeps it alive; gcc deletes the duplicate store.
- `ret = cond ? 1 : 0; ret = ret && a && f()` forms recover movn sequences.
- Implicit `this` instead of a local copy; an enum type for a flag field (separate alias set).
- Write a divide or constant at the call site, not inside an inline helper (integrate.c folds constants).
- `nop; nop; div.s` can be native `/` under `2.9-ee-990721-divnop` when a same-TU exact unit uses it.
- In sched1 the last statement of a store block issues first: put the field the original stores first last.
- Spill-slot order follows gcse PRE hash-bucket order: change declaration order or reuse a sibling's body.
- Advance a cursor in its own statement (`p += 4;`); `for (i = K; ...)` from a constant start recreates
  `base + const` cursors.
- Statement-order climber: `python3 /home/dw2/dw2-cache/shared/hc3.py UNIT "FUNC(" SECONDS SEED - TAG`
  (cap 10 minutes, nice it); permuter: `tools/permute.sh` with `-j1`, 10 minutes. Read winners by eye.

## Toolchain facts (from `status/shortloop_study.md`, `status/toolchain_b.md`)

- R5900 short-loop erratum: loops of 6 or fewer instructions with one back branch get NOP padding.
  The binary shows three toolchain signatures by TU: A (990721 cc1 + as991111a padding, reproducible),
  B (cc1 pads before scheduling: `009 010 011 017 024 025 041 049 055 056`) and S (assembler branch swap:
  `004 021 028 029 048 098`). `990721-shortloop`/`-recount` and `991111-01-swap` reconstruct B and S
  partly.
- Tail calls (`j callee` with the stack pop in the delay slot) are emitted by the 990721 profile: 53 exact
  functions end that way. A function that should end in a tail call and does not has a source-shape cause.
