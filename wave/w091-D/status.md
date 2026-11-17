Wave 091 D: assigned game-C TUs 003/004/005/006/009/010/013/024/025/042/054/056/067.

Exact: interpolate_motion (0x2130a0, 224 B, exact-macro), fresh check.py MATCH, commit 0cfe3f4c. Explicit next-bone local restores scheduler order. Shared helper/header unchanged.

Retained nonmatching improvements: calc_army_morale_for_dead_unit 8→4; GetRootTrans 62→19; init_army_data 42→24; RunFaceMotion 59→48; get_rand_army 86→53. Complete InitSelectCharaModels draft (0x22ef18, 532 B target) score100; first difference0x134. All checked as MISMATCH, never counted exact.

Parked without improvement: bInitPad31, StartActuator41, CheckPadDataSub59, run_motion81. Sidecars record tested alternatives. Shared helper next-bone change improves one caller but regresses another, so it was not retained. No macro requests or shared-header changes.

Further retained: SetViewOneShot34→31 and set_draw_model37→31 (both still MISMATCH). set_pc_pos repaired actual duplicate-type compile failure, corrected0x250 character stride/header-vs-model fields, and native division: valid MISMATCH508 (prior stored952). .lit4 and .rodata both check MATCH; no exact count increase from this repair.

Latest: InitDispData26→2 after correcting init_stage_model to its two actual arguments (exact callee and caller evidence); only short-loop NOP placement remains. PadFlush164→107 by preserving the outer next-index and pressure-base lifetimes. Both fresh check.py MISMATCH. load_stage_texture remains13 after grounded record/accessor experiments.

New exact texture wrappers: load_color_to_adr (0x20cac0,112 B) and load_color (0x20cb30,100 B), both fresh check.py MATCH under991111-01/as991111a. u64 format, explicit PSMT4 branch, header advance before extraction. Total this branch:3 new exact functions,436 B. load_tim_clut_to_adr274→87 retained with correct64-bit return/masks and owned-rodata binding; six-argument call retained, unproven seventh-argument experiment rejected.

get_can_use_demo126→41: corrected an actual eligibility-count off-by-one from the draft, restored shared random-count lifetime, direct final-loop bound. Timer1 COUNT read marked volatile as hardware MMIO; fresh check MISMATCH664/664 B. Eight trials completed; final choice loop/tail byte-identical. draw_charsel12 reconfirmed; loop-local index18, source unchanged.

Parked at eight trials each: pad_stagesel89 and SetDispHorse84 (sources unchanged). Explicit slot-loop gotos fix the latter's loop shape but swap s0/s1 and worsen the total; notes retain the evidence.

CheckPadData144→4 retained: shared loop counters, separate pressure iterator and neutral-value locals restore all except one three-instruction setup order at0x88–0x90. Fresh check MISMATCH672/672 B. Eight trials; no macros or volatile added.

init_motion_table105→13 retained: exact initialization prefix and corrected remap branch shape, simpler direct copies restore FP allocation. Remaining11 register swaps in search plus one height-store ordering. Fresh check MISMATCH744/744 B; eight trials done.

change_motion_type29→6: same remap pattern plus key initialization outside the condition removes the branch/alignment gap; frames-first source ordering restores registers. Three tail scheduling differences remain, fresh check MISMATCH376/376 B. Eight trials done.

No retained source changes after further grounded trials: InitFeedBack278 (8 trials; explicit iterator scratch173 still far), load_start_player_data295 (4 trials, candidates348–369), init_pad20 (3 trials, no unproven volatile). Sidecars record limits and results.

init_texture_buffer273 unchanged after eight trials (height aliases, counter scopes/order, dimensions, optimizer switches). check_chara_coregion117→66 retained: delayed base initialization and clearer work/own motion pointer lifetimes; target1304/candidate1300 B, fresh check MISMATCH with owned .lit4 MATCH. Eight trials; remaining branches/registers and angle-wrap copy.

CheckDispUnit165→60 retained: inline view helper returns int with explicit zero fallback, and no-strict-aliasing restores fade-field reload after packet write. Fresh check MISMATCH848/840 B; eight trials. Extra hoisted matrix address/callee-save register remains.

CheckInvolve178 unchanged after eight trials. ShiftOfView99→66 retained: local angle/distance lifetimes and no-thread-jumps; fresh check MISMATCH3512/3504 B, .lit4/.data MATCH. Repaired stale zd/yd local-symbol binding with the original .data section base; no exact gain from repair. Eight trials completed.

LevelContOfView INVALID44→valid MISMATCH29 by correcting two draft literals to the original .lit4 values; owned data now MATCH, code1140/1140 B. Five trials, no further retained changes. This is a literal/verification repair, not a new exact function.

LoadClut0ToAdr INVALID586→valid MISMATCH391: corrected64-bit format storage/return and shifts, native dimension divisions, explicit format narrowing and owned jump-table binding. Fresh check860/868 B, .rodata remains MISMATCH due label offsets. Eight trials; retained no-gcse/no-strength-reduce/no-strict-aliasing profile. This is still a draft and adds no exact function.

SetView262 and ChaseOfView527: repaired stale zd/yd local-symbol bindings using original .data section bases. Both now valid MISMATCH under accepted profiles; all owned data MATCH. Source/profile unchanged; no exact gain.

LoadClut0493→332 retained: full64-bit result/high-bit literal, correct allocator/free call arity, byte-pointer palette base, native width division and mode/size lifetimes. Eight trials; accepted990721/no-gcse, fresh check MISMATCH584/604 B. LevelContOfView final three allocation flags each29; ColliSetTransparent no-thread-jumps29 vs baseline28, unchanged.

LoadTim2Clt410→75: fixed missing fifth force-argument slot (original reads t0, exact callers pass five),64-bit result/high-bit literal and per-iteration palette-base reload; explicit environment pointer, mode switch and width division. Eight trials, fresh check MISMATCH476/480 B. Remaining mode/count registers, narrowing and scheduling.

LoadTim2ImgToAdr INVALID331→valid MISMATCH262:64-bit result/TCC bit, owned jump-table binding, explicit environment pointer and capped short-return exponent helper. Eight trials; fresh check492/512 B, .rodata MISMATCH from label offsets. Remaining frame/register and range-folding differences.

LoadPixelToAdr472→229 and LoadPixel432→333 retained after correcting64-bit descriptor/TCC handling, allocator pointer results and call arity, capped exponent helpers and header/mode lifetimes. Each completed eight trials. Fresh checks MISMATCH564/604 B and648/664 B respectively; accepted990721/no-gcse profiles unchanged.

SetGraphicMode312→234: cached display offsets before the two-record update and partial GS frame/display register views. Fresh check MISMATCH636/652 B; eight trials. Remaining stack/register, reload and scheduling differences; no volatile/header/padding changes.

pad_charsel384→89 retained: VBlank-written pad_data/pad_tr qualifiers, search updates at loop heads, candidate lifetimes and shared return join. Eight trials, fresh check MISMATCH852/852 B; remaining loop allocation/wrap scheduling and initial reset branch. No exact gain.

set_stagesel INVALID238→valid MISMATCH186: bound blink to original counter.213, shared shade/offset lifetime, RGBA ordering and explicit triangle reset stores. Eight trials; fresh check1620/1604 B. Remaining pointer allocation/hoisting and color-loop branch/scheduling; no exact gain.

New exact: ReadSelectCharaModels (0x22edf0,296 B), fresh check.py MATCH under990721-shortloop/as991111a. Explicit table/model/motion iterators, local first-loop counter and table advance in for header restore allocation and early-loop padding. Five trials. Branch total:4 new exact functions,732 B.

New exact: init_motion_data2 (0x22e878,300 B), fresh check.py MATCH under990721-shortloop/as991111a. Counted size loop plus one frame pointer shared by initial/common/base selection restores all allocation and loop shape. Three trials. Branch total:5 new exact functions,1032 B.

init_event_motion64→14 retained: shared initial/frame pointer fixes every register difference. Fresh check MISMATCH180/188 B; only two missing loop NOPs and their scheduler/branch effects remain. Original profile retained. FreeSelectCharaModels remains12 under shortloop and countdown trials; source unchanged.

InitSelectCharaModels100→28: direct shared frame/count/sizes and indexed size loop restore motion allocation. Eight trials completed, fresh check MISMATCH524/532 B. Remaining hoisted84, base-rounding register pair and two inner-loop NOPs.

check_can_use_charactor638→8: typed unlock-status view and inline eligibility helper restore original address construction and every byte from0x34 onward. Fresh check MISMATCH904/904 B, owned .rodata MATCH; only first eligibility-arm order remains. Eight trials completed. bInitPad31 unchanged after final four trials (8 total).

army_data_calc552→90 retained: explicit army iterators, deferred signed morale narrowing, early group iterator and private aggregate field helpers. Eight trials; fresh check MISMATCH1248/1256 B. Remaining snapshot address/register association, enemy-base reuse and notification temporary.

calc_unit_matrix577→506 retained: scoped constants and direct to-vector restore240-byte frame; cached mounted flag, scaled wall-grid indices and no-expensive-optimizations improve scheduling. Eight trials, fresh check MISMATCH3320/3340 B; owned .lit4 MATCH. load_start_player_data295 unchanged after final four trials (8 total).

- `init_charsel` 582→573: corrected `init_gour` prototype/calls from three arguments to two, grounded in its a0/a1-only original body. Eight trials; scoped counters/indexed table forms and no-gcse did not improve it. Retain minimal repair under unchanged default profile. Authoritative MISMATCH; constant/string ownership verified by check. Remaining table GIV count, fog loop reversal and register allocation are parked.

- `init_stagesel` 685→673: the same grounded two-argument `init_gour` correction. Eight trials exhausted; separate sprite pointers, table bases, scoped vectors/helpers and alias/GCSE flags were worse. Minimal repair retained under unchanged default profile. Authoritative MISMATCH, owned strings MATCH; pointer spills, loop-counter allocation and fog-loop reversal remain.

- `set_charsel` INVALID605→valid591: recovered the original `VS\0` label at 0x3bc1c8 as a literal and bound its owned .sdata. This is a binding/data validity repair, not an exact gain. Eight trial variants of shared counters/angle, explicit table/object/model iterators and loop/alias flags did not improve the valid baseline. Authoritative MISMATCH 2508/2552; owned .lit4 and .sdata MATCH. Default divnop profile retained.

- `SetView` 262→26: private clip/camera-depth setters recover matrix-base addressing; named position/world/inverse pointers and a scoped cross-product helper recover the original 496-byte frame. Sun vectors now occupy their own scope, and explicit ratio calculation restores division/store order. Eight total trials; accepted v6, unchanged 991111-01/no-gcse profile. Authoritative MISMATCH1468/1468, all owned sections MATCH. Only 19 forward/world s1/s2 register swaps and one camera-depth store base/order remain.
- `StartActuator` remains41 after its final trials: baseline41, private helper46, no-alias41, no-expensive41. Eight iterations total including earlier work; original source/profile retained.

- Transferred `048_event` from F at its clean boundary; `_SetEvScheduler` was fresh. Recovered INVALID3909→valid1351: all omitted VU matrix/rotation/trig/atan2/sqrt/abs operations use existing shared macros; camera is the established 0xc0 `View` plus aligned vectors; dead flags, actor pointers and 7-byte unit records have their real strides. Grounded prototypes restore FP arguments/results and remove stale-register pseudo-arguments. Typed event/manager records, direct command switch/loop and private actor-finalization helper replace malformed draft control/data paths. Corrected the command-3 signed halfword horse blend and full-width negation of signed arrow-target halfwords (the1340 trial incorrectly narrowed -32768; final1351 retained). Eight compiler invocations including syntax/unchanged rebuilds. Authoritative MISMATCH5164/5180; .lit4(64B) MATCH; bound switch table(1024B,256 relocations) remains MISMATCH with code destinations. No exact gain. Shared headers/tools/macros unchanged.

- `ChaseOfView` 527→226: private clamp helper restores vector stack reuse; corrected both clamp displacements and the near-distance test to current camera position (the draft used prior target v70). Direct wrapping in the private angle helper removes a nested helper copy. Eight trials; original divnop/swap profile retained. Authoritative MISMATCH7928/7980, frame512 and owned .lit4/.data MATCH. Matrix/basis address lifetimes, FP allocation and scheduling remain.

- `set_interpolate_motion` INVALID974→valid88: reconstructed typed curve/model access, repaired double-scaled float pointers, retained the decoded channel for its mask, and replaced numeric bitcasts with shared absolute-value macros. Native shortloop division, polynomial scheduling and counter lifetimes restore the original272-byte frame and exact first0x40c bytes. Eight compiler invocations including one syntax failure. Authoritative MISMATCH1612/1612; .lit4(40 B) and .rodata(24 B,6 relocations) MATCH. Remaining direct-distance FP allocation and final-loop pointer/update scheduling; no exact gain.

- New exact `set_disp_model` (0x2304b0,1188 B), fresh authoritative MATCH under990721-divnop/as991111-01-swap. Recovered typed display/model access, model/motion searches, signed palette remapping, actual callee arities, scaling and VU sincos root translation. Private helpers preserve address lifetimes; equivalent reversed range condition restores the final face-kind cmov. Seven trials. Owned .rodata44 B/11 relocations and .lit4 4 B MATCH. Branch total:6 new exact functions,2220 B.

- `set_pc_pos` 508→408: scoped polygon/weapon buffers, independent first-table iterator, early camera radius and explicit character/motion iterators improve lifetime/scheduling. Buffer pointer remains live across shared sincos. Original304-byte frame and owned .lit4/.rodata MATCH; authoritative MISMATCH1380/1352. Final five invocations include one syntax failure, reaching eight total. Retained divnop/swap; remaining spill order, loop reversal and pointer/FP allocation are parked.

- `run_motion` 81→7 on its eighth/final trial: expand the shared interpolation C body locally and initialize the loop index before forming its bone address. Corrected counter lifetimes restore all first/last and interpolation-loop register choices. Shared header unchanged. Authoritative MISMATCH460/460, first0x64; only three scheduling groups remain. `RunFaceMotion` final pointer/index trial59 rejected (retain48); `set_draw_model` final next-coordinate trial53 rejected (retain31). Both now capped at eight.

- `set_motion_evrob_obj` 104→65: equivalent early null-object return naturally blocks the incorrect final tail call. Three invocations; unchanged990721/as991111a profile and signatures. Authoritative MISMATCH268/288. Original unused f20/f21 saves remain unexplained; no artificial reads/register constraints introduced. Object/model and narrow-argument allocation remain.

- New exact `run_motion` (0x212bc0, 460 B), fresh authoritative MATCH on unchanged990721/as991111a/G8. Root authorized a distinct targeted RTL phase after the broad81→7 recovery. Seven compiler invocations: diagnostic7, preload-after-data12, preload-before-data4, FP-first call2, indexed translation8, indexed/early increment19, explicit divisor0. The byte load originally sat in a later basic block; caching it before the motion-data pointer restores both load order and delay slot. FP-first `run_frame_motion` preserves identical EE argument banks and its call-site move order. RTL showed the loop pass appending a divisor copy after pointer setup; natural explicit `component=0; divisor=-frame; q=bone->trans;` restores the final two instructions. No new assembler, volatile, fences, pinning, or shared changes. Branch total:7 new exact functions,2680 B.

- New exact `RunFaceMotion` (0x2129b8,516 B), authoritative whole-function MATCH on unchanged990721/as991111a/G8/no-strict-aliasing profile. Root authorized a distinct sibling/RTL phase based on exact `run_motion`; six compiler invocations:48,10,2,6,4,0. Local interpolation-loop expansion restores index/address lifetimes; deferring the face-set pointer until after the early return fixes prologue/first-loop scheduling. Explicit next-bone after component initialization reproduces the exact interpolation sibling order. Equal-priority outer next-index/next-face values had reversed PRE pseudo order; a natural next_index local before the body restores s6/s7. No callee-signature/shared-header/tool/macro changes; no owned data. Corrected sidecar tier to exact-macro. Branch total:8 new exact functions,3196 B.

- `set_draw_model` targeted RTL phase parked unchanged31 after five compiler invocations (31,37,45,112,55); retained source restored and freshly checked MISMATCH452/444. Plain data++ gives the original444-byte control flow, but global-alloc ranks data11refs/34live ahead of shared counter14/44, reversing s2/s3. Retained next_data repairs part of allocation at the cost of8 B. Loop-hoisted -1/144 constants follow coordinate/counter copies in the equal-priority preheader. Explicit parent offset, separate second-loop helper and canonical first-loop forms did not solve it; no artificial references or further speculative trials. Exact siblings frozen.

- `CheckPadData` distinct RTL phase found scratch MATCH672 using a separate analog pointer, explicit neutral127 and proven volatile sampling counter. Five compiler invocations. Binary VBlank writer chain and the only two declaration/consumer sites are documented in `013_pad_counter_volatile_audit.md`; candidate patch retained. Root owns shared declaration consistency and frozen callback recheck. Accepted source restored to4 pending integration; no exact gain claimed yet. Read-only audit of InitDispData/init_stage_fog/set_main_graph found no fresh nonvolatile/prototype lever and spent zero checks.

- Root rejected the CheckPadData scratch gain after consistent volatile qualification regressed frozen `CheckPadVSyncCallBack`: score5,388/388 B, branch0x78 target/0x7c delay slot differ. No tracked qualifier edits; accepted CheckPadData remains4. Audit now records rejection; candidate patch is archival evidence only.

- `SetView` targeted RTL phase26→18: named camera pointer only at the private depth-helper call prevents early inline stack-address substitution; homogeneous cm[3][3] remains a direct stack store. All depth code now matches. Seven compiler invocations26,28,43,20,18,56,25; authoritative MISMATCH1468/1468 at0x24e, lit4(32 B), rodata(8 B), data(32 B) all MATCH. Remaining exactly18 forward/world s1/s2 swaps: local allocator world10refs/160live outranks forward4/52. Reusing a matrix pointer makes it global but breaks earlier matrix code; direct globals preserve priority. Parked with one trial unused pending fresh native evidence. No new exact gain or shared changes.

- New exact `change_motion_type` (0x22fa88,376 B), authoritative whole-function MATCH,15 relocations,no owned data. Distinct targeted RTL phase five invocations6,2,30,18,0. TU021 establishes MotionEntry pointers for both motion-base/current entry and Animation pointers for attack records; replacing draft char*/U* fields removes a false attacks-load→frames-store anti-dependency. The real RideInfo pointer replaces the integer revise_motion_pos argument. Tail source order frames,attacks,frame,frameCount gives the final count store REG_DEAD(unit), which restores original count→attacks→frame→frames scheduling. Existing990721/as991111a/G8 profile unchanged; no shared headers/macros/tools changed. Branch total:9 new exact functions,3572 B. Released003 init_system and006 WaitSectorReadList/header to A for its return-type phase.

- Resume init_motion_table13→11 retained: grounded MotionEntry/Animation types and height-chain before frame/scale. Six total phase checks13,13,11,34,11,20; post-outage iterator experiments did not recover original early address setup. Key8refs/31life versus table7/18 determines final eleven register swaps. Fresh retained whole check MISMATCH744/744, no owned data. No shared changes; exact025 siblings frozen.

- `SetDispHorse`84→43: native do-loop with top-test entry preserves loop allocation (unit precedes model); bare goto had swapped s0/s1. Exact sibling set_disp_model grounds FP-first GetRootTrans and divnop/swap profile, restoring root-load order and most rider-loop delay behavior. Eight fresh checks84,134,58,63,89,87,58,43. Authoritative MISMATCH572/564,9 relocations,no owned data. Remaining prologue ordering, limit temporary, slot-loop back edge and rider padding/compare order. No exact or shared changes.

- `CheckDispUnit` narrow prototype follow-up: actual SetDispHorse returns a display pointer, exact bInViewVolumeHorse returns int. Corrected both local declarations; one check remains60/MISMATCH848/840. Matrix high-half hoist remains unchanged; no new causal allocation lever, so stopped. No exact/shared changes.

- Transferred017: `set_u_info` one diagnostic33 confirms prior dead-GIV blocker; `move_minimap_group_focus`60,63 confirms high-half CSE blocker, no source changes. `draw_minimap`172→142 in8 checks incl2 non-inlined helper INVALIDs. Direct origin.x,step.x,origin.y,step.y assignments restore exact FP setup; one leader pointer reused for both sides improves group addressing. Whole MISMATCH1516/1540,lit4 MATCH. No shared/exact changes.

- `set_minimap_unit_map`106→22: inner-radius coordinate assignments precede outer-radius assignments; reverse zero-store source order for shared zeros. Original ring FP allocation and store schedule now match, first0x978 bytes exact. Six phase invocations incl1 missing-file preprocessing failure; named first pointer and copy-return helper unchanged22, existing split-copy482 rejected. Final UV first-vertex pointer remains reloaded after memory-clobbering primitives instead of original v1 reuse, shifting adjacent zero/one stores. Whole MISMATCH3156/3156,owned lit4 MATCH. Stopped with2 checks unused; no fake pointer references, header or exact edits.

- Unit-map follow-up: seventh check, existing split-copy only at final UV first vertex, regresses22→130 with spill-slot shifts/native sp store. Rejected. Retained22, one phase check unused.
