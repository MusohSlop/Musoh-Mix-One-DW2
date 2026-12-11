# Wave 091 B — library

- exact 0x3023b8 sceCdReadIOPm (328 bytes): unsigned RPC address fields in CdReadData. Fresh check.py MATCH plus owned .rodata (12 bytes). All 42 affected CD units MATCH.
- nonmatching 0x327318 _request_end: 5 -> 3; explicit callback local, remaining client v1 vs a0 allocation. Bounded 8 builds.
- parked sceGsSetHalfOffset/2 at 2: seven additional type/control-flow forms on first twin did not improve the scheduler tie.
- nonmatching 0x307ae8 kpmViBufAddDMA: 81 -> 54; loop-local DMA tag ID improves argument evaluation. Remaining arithmetic grouping and saved-register allocation. Bounded 8 builds.
- parked sceSifExecRequest at 14 (four new count forms) and _decodeOrSkipField at 64 (seven profile/boolean forms); no improvement.
- exact 0x327780 _request_call (140 bytes): typed call/raw 64-byte packet union and paired packet/client loads. All 17 preexisting exact 370 units MATCH; new _request_call MATCH.
- nonmatching 0x327810 sceSifCallRpc: 90 -> 52 with the shared packet representation and zero-callback arm first.
- parked _initRefImages140, sceSifRebootIop29, sceGsSetDefDispEnv299 and sceSifCheckStatRpc24 after bounded pointer/loop/union/branch trials; details in sidecars.
- nonmatching _updateRefImage:108 ->106 with a cached initial picture type; final metadata store still reloads. _getAllRefs14 and decBs014 stay parked after bounded table/profile checks.
- nonmatching _sceSifCmdIntrHdlr:56 ->40 with advancing source/destination pointers; existing qualifier issue remains unruled and no exact claim.
- nonmatching _printf:251 ->200 with a local second width digit and inverted hex digit choice. sceMpegDemuxPssRing remains84 after seven bounded forms.
- nonmatching _getRef0:861 ->842 with early luma buffer pointer; vfprintf stays10 after seven scratch-only forms/profiles.
- nonmatching kpmDispCreate:316 ->309 by ordering the horizontal offset product; kpmDispSetTags remains240 after seven variants.
- powf remains8 after optimization/profile checks; reload CSE has no independent disable option in the original GPL frontend. sceIoctl remains parked at8: only known close requires unsupported dead RPC code/extra frame space, so no such code added.

## Follow-on game C scope

Assigned 034_horse,063_evefcty,077_stgtitle,079_crystal,081_title; renew_frame_horse excluded (root-owned037).
- nonmatching TITLE_ModeManage:34 ->10; recovered Continue/options exit block layout. Seven builds including baseline/one unsupported flag failure.
- nonmatching g_InitStageEffectWeather:98 ->18; explicit A+D cursor and packet field store order. Original376-byte text size restored. Eight builds; residual scheduling only.
- exact set_motion_effect_horse (0x24b038):1312 text bytes plus552 owned .rodata MATCH. Bone offset before model address and recovered interleaved effect scale argument; eight source trials.
- nonmatching CRYSTAL_SetPlatePacket:69 ->58; direct vertex input and typed byte-offset manager access recover first0x16c bytes. Eight builds.
- parked STGTL_MoveDraw36 after eight alpha allocation/source trials.
- nonmatching _SetAllStgEfctObjPos:92 ->73; paired dimensions in mode arms recover separate literals and original text size. Eight builds.
- parked _SetDispPosAll90 after seven aggregate/counter trials and _InitThunder93 after eight branch/FP trials.
- nonmatching STGTL_Main:151 ->113; advancing sprite cursor and64-bit framebuffer input. Eight builds; outer induction/source allocation remains.
- parked TITLE_Init124 after four new source trials; prior GCSe-PRE blocker still applies.
- nonmatching _SetDispPosAll2:333 ->99; indexed corners, fixed integer array, component reads and loop/declaration order. Eight builds.
- nonmatching CRYSTAL_MakeCubePacket:1103 ->579; A+D register cursors, early face cursor, cached work page and native divnop division restore592-byte frame. Eight builds.

## Second game C scope

Assigned011_light,033_locus,037_stageclp,039_shadow. Skip main-exact make_approx_func/DispShadow2; root-owned prior trial notes read.
- parked InitTraceData67 after four direct-field/source-index forms.
- exact set_stage_effect_light_for_stage (0x214008):300 text bytes,14 relocations whole MATCH. Separate next-entry and selected-light pointers recover addressing; three builds.
- exact DispShadow (0x253b10):588 text bytes,12 relocations whole MATCH. Signed counter plus no-rerun-loop-opt recovers forward signed comparison. Four builds. Targeted same-pass check on InitTraceData227 rejected.
- nonmatching set_stage_light:184 ->79; one-past light pointer, component snapshots and block-local output pair recover prefix/frame. Eight builds. Targeted no-rerun SetLightWithLocal41 rejected; retain20.
- nonmatching SetWeaponLocus:307 ->223; recovered float ABI, symbol addresses, history strides and integer address association. Eight builds.
- exact InitLocusData (0x249cc0):1036 text bytes,11 relocations whole MATCH. Typed coefficient tables, 64-bit packet constants, native divnop division and sequential qword cursor. Seven builds.
- nonmatching InitTraceData:67 ->45 with coefficient/packet cursors rooted at the trace base; final three trials include neutral float-type header probe. Eight builds total, shared header unchanged.
- parked InitFaceAnim11 after targeted no-rerun125; existing loop-nop blocker remains. Two builds.
- engi_mode_flow remains8 after no-rerun113 and neutral guarded-do/common-goto forms. Four builds; source unchanged and four attempts left for bounded source search.

## Arrow source recovery

- exact DrawArrow (0x2555b0):592 text bytes,23 relocations whole MATCH. Recovered arrow stride, VIF packet tag stores and index-before-bank address helper; eight builds.
- nonmatching MoveArrow:396 ->6; native arrow/vector layout, collision pointers, reviewed in-place VU add/wait and no-rerun-loop-opt recover368-byte body. Eight exploratory builds plus one root-authorized closing check (xyz22 rejected); only cyclic translation component register allocation remains. Requires shared helper from root53a58cef.
- engi_mode_flow combined !next condition24 rejected; five local builds total, no source change.

## Native C++ follow-on

Assigned095_plane/096_locus/098_feffect. AddPlane earlier A probes excluded; exact142 untouched.
- nonmatching MakeLocusPacket:247 ->4; subdivision/endpoint counter roles, unsigned clipping declared before count, U64 tag cursor, integer matrix address and native divnop profile recover1332-byte body/1584-byte frame. Eight builds; only output pointer and remaining-count spill slots are exchanged.
- CheckLenzFlareDisp retained13 with native CEffect3D/CMatrix/CCamera methods and casts. Eight trials; loop-return block placement remains. Private header method declaration added; all six preexisting exact header users MATCH.
- UpdatePlane was already exact in main c1e3e210; its stale B source/sidecar were reconciled from main and frozen. Two scratch-only checks had used the stale source, with no retained source edit.
- parked _SetDazzleSprPacket212 after packet union259 and neutral helper/integer-address/no-gcse forms; five builds.
- parked AddStripSpr285 after six bounded division, vertex-helper, qword-cursor and alpha-selection forms; no retained source/header change.

## Core shader source recovery

Transferred164_effctlow/166_CoreShader plus private headers from A; main sources reconciled first.164 FeedBackPCRTC53 stays capped and frozen.
- nonmatching AddChunkFixObj (0x2f0a10):1260 ->2, equal968-byte body/240-byte frame. Native classes, sixteen-byte primitive records, camera/light layouts,128-byte micro-matrix memcpy, inverse translation clears and packet helpers replace malformed C draft. Eight builds; only count reload scheduling remains. No preexisting exact unit depends on private166 header.
- parked ScissorTriangle224 after six bounded profile/swap-helper/second-array/index-local forms; no source/profile retained.
- nonmatching RenderTriangleScissor:851 ->400. Native SNodeArray local accounts for original13056-byte frame, vector setters, scoped initialization counter, repeated node fields and color cursors recover source structure. Eight builds; remaining outer-loop allocation and constant hoists.
- nonmatching RenderTriangle3:2086 ->769. Replaced placeholder/static-stack draft with native vector/matrix/camera layouts, correct reflected/diffuse lighting, complete GIF output, basis helpers and owned12-byte specular RGB initializer. Eight builds; pinned divnop plus no-rerun profile. Remaining allocation/spills and clipping schedule;2116B versus2120B.

## Texture manager and plane transfer

Reconciled main exact159 SetRowColumn and182 AddChunk, fresh whole MATCH; retained main WriteFrameBuffer213 (already capped by A).
- nonmatching AddTextureFromDIB:813 ->777. Native CTextureManager/CPtrArray/CTexture declarations, unsigned address-word header fields and grouped TEX0 expression;11 grounded relocations and owned61-byte error string MATCH. A used four getter/union/noalias probes; B native conversion813, address words942, TEX0 grouping777, targeted no-rerun777. Eight total, parked; original1624B versus1608B.
- parked159 AddChunkNormalPacket251: targeted no-rerun-loop-opt311 rejected after A four qwc/helper/no-GCSE trials (five total);182 Create101 retained after read-only audit, no distinct lever beyond A six trials.

## Effect sheet source recovery

Transferred029 from C and synced exact Setsheet_objST with fresh MATCH.
- exact draw_sheet_light (1248B):620 ->0, native inline projection and vertex helpers, ushort depth/uchar fog arguments, all four XYZF calls before per-vertex alpha/STQ, packet/vif declaration and initialization order. Five builds; divnop frontend, no inline assembly used; owned32-byte clip vectors and4-byte fog constant MATCH.
- nonmatching draw_sheet:549 ->28. Native projection/vertex helpers and exact legacy SheetInfo ST[4][2] overlay recover loop cursors; explicit dither/texture switch cases and typed register packet restore control flow. Eight builds; final991111-01 frontend. All geometry/loop bytes recovered; packet-tail size3 rematerialization remains,1860B versus1864B. Original owned32B clip vectors/20B jump table/4B fog constant MATCH.
- nonmatching draw_sheet2D:215 ->40. Recovered explicit switch cases, typed GS register write, legacy ST[4][2] accessor and named RGB mask. Eight builds; equal1040B/frame288, remaining allocation between RGB mask and XYZ constant plus loop setup. Whole MISMATCH with39 grounded relocations, no owned data.
- nonmatching setup_set_REG:187 ->4. Native register helper and texture-on-before-off setup with copied register address restore all stores. Six builds; equal1000B/frame160; only REGSET_TAG high/base v0/v1 allocation differs at four instructions.
- exact-macro set_effect_rambu (908B):160 ->0. Scoped native smoke-loop and sheet-setup helpers recover vector/position lifetimes and192B frame; scale-before-UV setup restores store schedule. Six builds;32 grounded relocations,16B rotation initializer and32B literals MATCH.
- exact-macro effect_miyasp_02 (680B):51 ->0. Typed setup_miyasp_sheet(Vector *position, Vector *velocity) recovers native pointer lifetimes and loop-invariant allocation. C three prior local/counter trials plus B one helper build, four total; owned constants MATCH.
- parked set_rambuPIKA13: after C three u16/no-GCSE trials, typed-HI helper could not inline due sibling call; bool-return helper45 rejected. Original redundant HI truncations remain; five exploratory trials total.

## Particle handoff

Synced main set_vu1_part_data144 unchanged; already capped8.
- parked set_vu1_part_obj70 after root4 DMA/row/order probes and B4 fresh forms: complete rows after matrix169, typed GS environment201, SDK unsigned long70, whole-Part environment helper70; all restored, eight total.
- parked init_converge_vu1_part9: grouped whole-Part texture-coordinate helper neutral after root five successful scalar/row-helper probes and one syntax failure; baseline restored, six successful builds total. No header changes or exact-source edits.
- setup_set_REG closing native SDK sceGifTag/unsigned-long and cached tag pointer checks remain4; restored source, eight successful builds total plus one corrected declaration-edit syntax failure.

## Message scheduler diagnosis

- exact set_message (3148B): main score2 ->0, one new source trial following targeted990721 RTL diagnosis. Imported F typed history-save recovery unchanged, then read id, kind, timer. In `.regmove`, the final common-base load carries REG_DEAD; `find_pre_sched_live` makes its register weight0 versus1 for the other loads. `adjust_priority` raises all three birthing loads to equal priority, so sched1 selects the last read first, then uses stable source order. New RTL confirms timer owns REG_DEAD and the original timer/id/kind order is emitted. Whole MATCH with160 grounded relocations, no owned data, no046 header or profile changes. Diagnostic options `-da -fsched-verbose-5`; compiler scheduler source reviewed at GirianSeed/ee-gcc commit0c1831e7, gcc/haifa-sched.c.

- set_rambuPIKA:13 ->7 after RTL-guided unsigned/signed16-bit union snapshot. Period expand_decl promotes scalar short toSI but leaves this native aggregate snapshot inHI; restores original lhu and all repeated truncations. Remaining initial register copy is absent,228B versus232B. Assignment-in-first-comparison23 and native unsigned getter7 rejected, union snapshot retained. C3 + B5 =8 exploratory checks, capped; owned16B initializer and20B literals MATCH,9 relocations grounded.
- Read-only capped166 AddChunkFixObj audit: count reload is introduced by reload with alias set0; sched2 depends on all five earlier packet/index stores (alias61). This is a conservative memory dependency, not the set_message register-pressure tie. No new source variant attempted.

## Horse node allocation audit

- parked155 CHorseObj::Update2 after four fresh checks: typed void ComposeNode helper refused inlining (62/INVALID local call), pointer-return helper2, direct call address expressions2, valid pointer base-load/advance2. Baseline restored. RTL lreg confirms dying base and node sum share a0; the original base briefly usesa2 before node sum entersa0. Native pointer reuse preserves two user-register definitions but does not separate allocation. Header read-only, no exact dependents edited; four of eight available trials used, no further concrete source lead.

## Ship angle lifetime recovery

- exact-macro g_EventShowShip:10 ->0, whole772B +12B literals MATCH,10 relocations. Prior helper forwarded a block-local division result (r125, tied to numerator f0 by local-alloc) into a cross-block mutable value (r131,f1), leaving an extra mov.s and alignmentNOP. Declare value before generation and use it through normalization; declare the destination pointer in a scope after the initial store. Division now directly sets the cross-block pseudo while original pointer setup remains. Three fresh checks: generation/normalization helper33 proves FP fix but changes pointer setup; addressed local-value helper44 adds stack traffic; scoped native value+pointer0. Header/profile unchanged.

## Sheet packet RTL pass

- draw_sheet remains28 after four fresh checks: SDK unsigned-long size55, unsigned16 size28, signed16 plus unsigned argument conversion43, shared size6/3 lifetime28. Baseline restored. CSE folds the first two TestReg constants; GCSE explicitly replaces size91 in all six later calls. Type-boundary forms block that propagation but add narrowing instructions; the no-longer-live count also frees the branch delay slot for TestReg lui. No supported natural propagation boundary recovered.

- draw_sheet2D remains40 after two fresh checks: native depth24/fog8 overlay60, typed projection helper74; restored baseline. Detailed loop dump shows first pass63 real insns rejects XYZF constant hoisting, second pass55 accepts it under threshold*savings*lifetime. This makes XYZF occupy s8 and spills RGB mask; old no-rerun292 was not repeated because required stride strength reduction also depends on second pass. No supported natural threshold/lifetime correction recovered.

## Fixed-object count lifetime pass

- AddChunkFixObj remains2 after two authorized fresh checks: native packet/primitive submission helper143; separate local countdown initialized before packet construction70. Both rejected, baseline restored. Helper captures count but promotes it to s8 and rotates other live values; countdown also changes the guard/loop allocation. No natural boundary preserving the original short reload lifetime was recovered. Original968B matrix/packet source remains intact; no alias fences, restrict, pinning or header changes.

## Arrow translation last-use recovery

- exact-macro MoveArrow:6 ->0 on one fresh RTL-guided check; whole368B MATCH,6 relocations, no owned data. Baseline source Z/X/Y stores gave Y both REG_DEAD(value) and REG_DEAD(destination); sched1 weight-2 scheduled it first, shortening its FP lifetime so it gotf0. Natural XYZ loads and XYZ stores place destination last-use on Z: sched1 emits Z/X/Y stores and local-alloc assigns Z=f0, X=f1, Y=f2, matching original. Prior closing XYZ check changed declarations only and was not repeated. Reviewed VU helper/profile unchanged; no shared-header edits.

## Converge initialization last-use recovery

- init_converge_vu1_part:9 ->7, whole356B MISMATCH with4B literal MATCH,10 relocations. Two fresh checks: whole-record helper9 (CSE merges pointer, flags still has no death); flags/speed initialized before reciprocal life7. Division now owns duration REG_DEAD instead of speed store, removing that store priority and allowing earlier flags source order to reproduce every original store. Remaining seven differences are only table-base/index-result and origin v0/v1 allocation: local-alloc gives short index/slot quantity first free v0 ahead of longer table-base quantity. No additional supported native lifetime/type lever; header/profile unchanged.

- Resume HI-copy pass: set_rambuPIKA remains7. Input-age scalar snapshot20 changes promotion/truncations; two-union snapshot/copy7 collapses to baseline. Two hypotheses plus one corrected C89 declaration failure. No source retained, no further concrete copy boundary.

## PCRTC register-field expression recovery

- exact g_FeedBackPCRTC (264B):53 ->0 after four fresh RTL-guided checks. Initial RTL already reassociated the source OR tree from DX|height|widthconstant|DY into DX|height|DY|widthconstant. Incremental EXTDATA construction prevents that reassociation; declare native width_field after height insertion to preserve its grouped constant and give the width load the g_pDisplayInfo last use. Width-field-only47, early-width incremental68, direct incremental122, scoped late-width incremental0. Fresh whole MATCH with8 grounded relocations, no owned data; profile/header unchanged.

- AddChunkNormalPacket remains251 after one fresh typed-subpacket check. Baseline initial RTL folds the packet total to9*n2+13 before loop motion. Native PlanePacketWords(texture,color,position) keeps separate expressions but GCC2.9 leaves the aggregate in memory: score691 and261 versus254 outer-loop RTL instructions, with additional invariant motion. Rejected; scalar locals/helper/no-GCSE/no-rerun probes already covered the remaining obvious boundaries. No source/profile retained and no further supported representation lead.

## Transferred032/040 native lifetime pass

Synced current103 assigned source/metadata before probes; shared headers identical and unchanged. Exact/Link rows excluded.
- SetFobject27 retained after baseline plus two source checks. Both bounds pointers have6refs but min107/max103 live lengths, so max wins s4. Native bounds initializer90 creates extra user-pointer copies; max-first initialization50 swaps pointer ranking but reverses original constant/store schedule. No source retained.
- OpenCobjectFile49 retained after baseline plus subtype-first snapshot49. Read prior C scratch: earlier order probe only exchanged kind/subtype. Sched1 restores subtype argument-load priority, leaving subtype6refs/35life versus kind4refs/25life unchanged; no further grounded lifetime lever.
- UpdateCobj4 retained after baseline plus native scoped edge pointers17. Correct stack declaration order with explicit user pointers still canonicalizes to first=s3/second=s4, same as prior aggregate; no further distinct supported boundary.
- SetULine184 retained after baseline plus two horizontal-normal lifetime checks. Full normal helper fails to inline (232/INVALID local relocation); smaller horizontal-cross helper inlines but worsens201 and still folds zero stores, no F21 hoist. Existing C parser helper already covers named x/z remainder inputs; not repeated.
- CalcLineMinMax baseline4 confirms documented representative-GIV increment ordering, prior scalar/pointer forms exhausted. SetLine unused16-byte region still lacks native layout evidence; SetCobjPoly predicate helpers already covered. No padding, volatile fences, profile/header changes or exact edits.

## Transferred046 scenario pass

Read current main sources/shared helpers, exact scenario siblings and F's retained gpg/ggj/skg scripts; headers identical.
- scenario_gappi_gi126 retained after fresh baseline plus indexed group traversal284. Global group pseudo has59refs/198life and outranks the situation/point bases, explaining the broad register rotation. Indexed native traversal changes induction/loop allocation rather than reproducing that original ranking; prior first-block pointer scopes/shared leader/opening helper already covered.
- scenario_gojougen_gi463 retained after fresh baseline plus typed SetGroupAction(order,appear,kind) helper463. First0x500 bytes match. Original second reinforcement loop has separate constant1 pseudos and duplicated state-store tails; helper canonicalizes to the same merged tail, so no additional forms attempted. Prior pointer-message/helper/no-GCSE probes excluded.
- scenario_sekiheki_gi17 fresh baseline confirms empty-switch dead compare setup and missing8-byte branch-delay/NOP residue plus one name/count allocation swap. Existing name-helper/profile attempts exhausted; no invented padding or dead-source changes added. scenario_apear_army19 remains capped under F's eight documented mask/group-pointer checks, no distinct supported lever. No source/header/profile changes retained.

## Transferred022/027 math and layout pass

Synced current main drafts;022 header identical.
- set_camera_player44 ->42: native signed/unsigned HI animation snapshot keeps the original second-test andi,848/860B,15 grounded relocations. Original snapshot result remainsv0 versus candidatev1; Actor pointer copies and target/state scheduling remain. Three source checks after baseline: HI42, native chase helper INVALID (not inlined), snapshot only for second test44. Fresh final whole MISMATCH, no owned data.
- battle_algo174 ->153: native army-first flattened typed lookup, already present in exact scenario source style, restores original index/base/side association;784/800B,4 grounded relocations. C's old helper did side-first base plus byte offset and was not repeated. Stats-before-pointer snapshot253 reproduces one pointer copy but disrupts scheduling, rejected. Baseline plus2source checks; fresh final whole MISMATCH, no owned data.
- BowAiming120 remains unchanged after baseline/RTL and prior bow1..4 source review. Native wrap helper and clean branches already tried; missing lower-wrap literal and yaw store-forwarding differences lack a new supported lever. No fake extra accesses or profile edits.

## Transferred018/019/020 geometry pass

Imported current main source/sidecars/bindings; headers unchanged. Read prior C height/animation and E vertex/event/briefing trials before fresh probes.
- get_height2 96 ->92: native terrain-base pointer snapshot followed by byte advance restores original saved-register base load. Exact SDK libvu0 bodies substantiate void prototypes (neutral96 alone). Baseline plus2 source checks; fresh final whole792B MISMATCH,12B literals MATCH,14 grounded relocations. Remaining FP allocation and vector-store scheduling lack a distinct supported phase.
- draw_vertex_anim_object_one 22 ->10: initialize existing world/env pointer at declaration, reuse it for returned packet, and preserve scoped buffer through init_env_packet. RTL global allocation now ranks its4refs/75life after model/packet, recovering every original register. Prior E late pointer initialization24 was not repeated. Baseline plus3 source checks: nested call assignment31 canonicalizes prior v3; early pointer10; captured matrix argument54 rejected. Fresh final whole504B MISMATCH,5 grounded relocations; only world-address prologue placement and returned-pointer scheduling remain.
- anim_move_vertex_main145 retained: native narrow flag overlay212 adds truncation; wide flag overlay145 canonicalizes after GCSE. Baseline plus2 checks; old short-flag/reload/helper/loop scopes excluded. No additional supported representation boundary.
- draw_event_flag86 and draw_briefing_object59 read-only triage: old light/list/counter and reserve/helper/slot/address phases exhausted; no fresh causal source hypothesis. No exact-source/shared-header/profile edits.

## Transferred horse literal and native vector pass

- renew_frame_horse INVALID251 -> valid50. Original thirteen literal references resolve contiguously to0x3baa54..0x3baa84; baseline emitted an extra case11 lower-wrap 2pi because helper-return lifetime prevented tail sharing. Exact sibling run_frame_horse WRAP_ANGLE shape with block-local raw and outer result recovers all52B .lit4 without remapping. Positive count/type branches178; late line pointer and direct native line fields83; named speeds75; final function-scope sine/cosine/speed and XYZ stores50. All movement/collision instructions now agree except rider-base register; remaining original s3 base copy/save/restore and rider-state two-branch predicate versus range fold. Eight checks including baseline: two intermediate shared-speed/state trials accidentally inserted fields into RHorse through an overly broad edit and were discarded after diff exposed the offset change; final structure verified unchanged. Fresh canonical whole1100/1104B MISMATCH,52B literals MATCH,19 grounded relocations. No exact/shared/profile/checker edits.

## Transferred003 display-height lifetime recovery

- exact SetDisplaySizeH172B:33 ->0 after baseline and one native source check. Snapshot dy/dby from rounded height, then reuse height for doubled display extent before the loop. This joins the native height lifetime across both phases, matching original a3 reuse and freeing a2 for the display pointer; prior declaration/order/separate-local probes did not model this phase reuse. Fresh whole MATCH with1 grounded relocation, no owned data. Source and shared header/profile unchanged except function-local representation.

- SetGraphicMode234 retained after baseline and two fresh native register boundaries: aggregate frame snapshot234 and by-value inline format helper234. Both canonicalize to the same byte-format access and80B frame; no evidence supports padding or new volatile qualifiers. Existing D rawmask/shift/no-GCSE/alias/scheduler phases excluded.
- InitFeedBack278 baseline/RTL reviewed only. Outer loop retains multiply and is not strength-reduced, while inner loop register construction already agrees. Prior D widened input/base, explicit/countdown/row loops, flattened frame arithmetic and compiler alternatives cover the supported source leads. No redundant source probes or changes retained.

## Transferred042 native type and helper pass

Imported current main drafts/sidecars and read all D army/rand/player-data trial sources; shared header identical.
- init_army_data24 ->22: native unsigned-short morale intermediate is incremented by100 before adding bonus, preserving original morale/bonus load association without changing the final narrow result. Baseline plus one fresh source check; fresh final whole432B MISMATCH. Remaining group multiplication allocation, appeared-branch layout and zero-store scheduling already covered by old structural variants.
- army_data_calc90 retained: typed strongest-engaged-army helper183 changes loop lifetimes; explicit notification/data snapshot94 changes select polarity, both rejected. Baseline plus2 checks. Existing snapshot pointer/flat-index and field-helper phases excluded.
- get_rand_army53 and load_start_player_data295 baseline/RTL triage only. D's pointer/flattened/helper variants already cover the former; cached map/count, record/block-copy and time-loop forms cover the latter. No fresh supported cause warrants repeating them. No exact/shared/profile changes.

## Transferred033 verified sibling and payload pass

Read current033 sources/header, frozen MakeLocusPacket and verified exact legacy MoveLocus; original oldB typed/field/loop probes excluded.
- InitTraceData45 ->20: native payload-base pointer snapshot recovers original second packet-loop arithmetic and scheduling. Reusing coefficient pointer for this base145 rejected; baseline plus2 source checks. Fresh whole340/332B MISMATCH,3 grounded relocations. Remaining early base materialization/copy and resulting NOP plus first-loop operand order.
- SetWeaponLocus223 ->145: private inline update helper follows verified exact MoveLocus float history/coefficient layout and counter scopes. The entire trace/history/coefficient suffix now matches apart from one alignment NOP; draft prefix remains. Shared axis-only213 and shared endpoint217 were diagnostic intermediate trials; exact sibling helper149 retained. Correct void make_approx_func/set_locus_tex_on prototypes grounded in exact implementations. Grounded void set_locus_tex_on declaration further improves149 ->145. Baseline plus4 source checks; fresh whole744/760B MISMATCH,8 grounded relocations. Remaining model/motion snapshot lifetimes, hand-stride recomputation and shape-table MADD association need a distinct causal phase. No shared/exact/profile edits.

## Transferred155-158 native sibling pass

Read current constructors, exact CLightModelObj and SMotionInfo implementations, local-allocation notes and earlier155 phase. Shared headers unchanged.
-156 CHorseObj constructor22 retained: native MotionInfo-style member constructor36; grounded motion-pointer field43; scoped frame-reset helper25, all rejected after baseline. Original secondary spilled mb reload and tail-store schedule still not recovered. Previous all-p/all-mb/vtable-first forms excluded.
-158 CHumanObj constructor33 baseline/RTL only: local lo_sum pseudo still takesv0 rather than originalv1, changing subsequent reload registers. Prior field3d0 type, weapon-pointer/Unit and cloth-loop forms exhausted; no fresh supported lifetime cause.
-157 CHumanObj::Update3 retained: propagate the155 sibling's integer address association globally24; first loop node only5; both loop node addresses4. These recover operand association but disturb parent-address or loop-constant setup; original local-alloc tie remains. Four checks includingbaseline, all source trials rejected.
-155 CHorseObj::Update2 remains capped under existing native pointer/helper/source-lifetime phase; no repeated probe. No exact/shared/profile changes and no source gain this phase.

## Transferred028 isolated angle lifetime pass

- check_uchiai153 ->146: native block-local sum feeds outer d directly through first normalization. Prior E macros changed both normalization sites; leave the second helper intact because its existing layout already fits. Removes first local-result to f20 copies and preserves all40B contiguous .lit4, unlike the old dual-macro attempt. Baseline plus one source check; fresh whole1116/1132B MISMATCH,17 grounded relocations. Remaining motion/position pointer allocation, failure-return CFG and angle-store scheduling have no fresh supported phase.
- chk_column_plane212 baseline/RTL and old E sources reviewed only. Lower bounds are CSE-retained versus original recomputation; minmax/inside-helper, common-exit, projection-order and copy forms already covered. No additional parameter/layout discrepancy found; no repeated probes or source retained. No exact/shared/profile changes.

### Continue B: 044 native handle/span/height phases

KPutsLoop202->104 (6 checks): native word/halfword loop-handle union, inlined free-seat search and final animation pointer. Getter canonical104 and nullable getter220 rejected. Fresh608/624B,20 relocations; remaining animation-state copies/CFG. KPutsMain288->271 (4 checks): explicit span first-run branch and unsigned termination byte; context helper canonical271 rejected. Fresh1404/1420B,36 relocations. KPutsSeatSub247->162 (2 checks): inner-height calculation after SeatspSelect recovers native160B frame/parameter preservation; fresh716/728B,16 relocations. All valid MISMATCH, no new exacts. KPutsVifTrans740 inspected against retained native tag/frame/helper probes; no supported new cause, no checks. Prior exacts/shared headers/tools untouched.

check_uchiai verified ABI correction: exact021 set_motion is (float,int,Frame*); updated private prototype and four calls, neutral146,40B literals MATCH,17 relocations. set_next_motion remains int/pointer/float; absent from this unit. One new isolated check.

### Continue B: 019/022 native representation phase

anim_move_vertex_main145: baseline plus explicit12B StreamVertex XYZ representation (12/24B pointer traversal grounded by original) canonical145. BowAiming120: baseline plus native player packed64/two32-bit input union and typed motion/rotation/aim arrays canonical120. Both rejected; sources remain current-main baseline. Reviewed previous C bow1..4/anim1..5 and B flag overlays; no repeat angle-wrap/helper/flag phases, no fresh exact ABI issue. Two checks each; stop early because native layout did not change output. No exact/shared/tool edits.

### Continue B: 182 native member boundary

Create101: baseline plus native CTexture::Create(UI80*,bool), preserving body/helper/layout/flags, canonical101. Existing extern-C surrogate therefore not the source of loop-top header reload differences. Two checks; rejected. AddTextureFromDIB777 read-only review of exact CWinDib Read/Write/destructor and manager AddChunk confirms bitmap40B header, palette1024B, pixel pointer+1064 and existing texture/environment layouts; no new supported cause beyond capped getter/union/word-address/TEX0/palette-lifetime phases. Zero DIB checks. No source/shared/exact changes.

### Continue B: bounded init_motion_table permuter phase

init_motion_table11->3. Existing decomp-permuter, pinned990721/991111a/G8,300s timeout,nice19,j1;409 iterations and13 generated compile failures. Native scenario pointer snapshot during setup (maindata+0x3e91, named field verified in042 header) fixes key/table allocation. Clean minimal source rebuild744/744B valid MISMATCH,20 relocations; only three scenario-load/constant register differences remain. Heuristic65 candidate64-bit boolean rejected. No exact claim. Baseline and parser-roundtrip11 confirmed before search; target export verified. Search setup/results private build/continue_b1/perm_initmotion11; no tools/shared/exact edits.

init_motion_table residual3 bounded comparison phase: constant-left equality3 and native unsigned-byte snapshot inside game-mode guard3 both canonicalize; two source checks, rejected. Retained e9a8b6e8 source unchanged. No further key/table/body variants or automated run.

### Continue B: checkpoint109 owner-scope queue triage

Read-only:003/019/022/025/028/033/042/044/046/182 remaining metadata and earlier phases. No new compile justified. KMakeSp639 raw argument/constants discrepancies already covered by F signatures/native packet8-check phase.025 display callee ABI corrections already retained; get_can_use_demo41 MMIO/store-order limits documented.182 Init22 exact sibling env/bank/start/end arrays clarify names only; original algebra end-(start+8) is already present and remaining issue is compiler CSE.095 AddPlane81 latest F five-check phase and178/177 typed-loop phases also already bounded. No repeated compiler variants, shared edits, or semantic rewrites.

### Continue B: bounded revise_angle permutation

No earlier same-draft search found. Existing permuter300s,nice19,j1 with fixed991111-01 compiler/assembler,-fno-gcse; shared VU code protected. Baseline and parser-roundtrip canonical6,356/360B,32B .lit4 MATCH8 relocations. Expression-temporary generation disabled after confirming implementation can emit volatile; type/ABI/mask/padding/fake-expression/literal mutations disabled. No improved candidate saved; retained current-main source unchanged. Search ended by normal timeout124; private setup/results build/continue_b1/perm_revise6.

### Continue B: bounded set_rambuPIKA permutation

No earlier same-draft search found. Existing permuter300s,nice19,j1 fixed990721/991111a/G8;566 iterations,36 rejected generated compiles,normal timeout124,no saved improvement. Canonical and parser-roundtrip7,228/232B,20B literals+16B initializer MATCH9 relocs. Original HI union,header/VU code and compiler profile fixed; expression-temporary/type/ABI/padding/mask/literal/fake-use generators disabled. Retained current-main source unchanged. Private setup/results build/continue_b1/perm_rambu7.

### Continue B: 053 still_load callee/layout audit

Read whole364B original and exact legacy slot_A385 sec_read: void*(int sector,int count), a0/a1 at all three read sites; current declaration matches. Exact ending_arg_init and original loads/stores agree with character0xe90,kingdom0xe98,still_data0xb0c..0xb28;32-bit tables and24B kingdom row stride correct. Source preserves required ecp reloads across calls. No new width/argument/control-flow discrepancy; retained44 without compiler probes. Earlier i0/temp-index/signed-index/size-local/pointer/signed-byte-offset variants not repeated. No shared/other053 edits.

### Continue B: mixed-width packet alias census,002-059 excluding052

Read-only screening of239 strict-alias-enabled nonmatching unit sources (5 no-strict-aliasing units excluded), macros and packet definitions. No second proven erased-overlap target. Saved verify108 objects plus original listings confirm128-bit clears precede dependent GIF bitfield loads/stores:015 init_fade clear+0x60 before tag loads+0x70/+0x7c;017 init_minimap clear+0x1d0 before loads+0x1e0/+0x1e8 and stores+0x218/+0x220;059 _EventSetMeteor clear+0x160 before loads+0x174/+0x17c. These bitfield accesses retain alias ordering.017 MM_HEADER narrow offsets0..15 and wide offsets16..31 are disjoint;008 draw_model_vu1 already uses MdlPacketWord union;044 KMakeSp/header writes and051 IYNMake use separate header/tag/vertex ranges. No casts flagged merely for style. No compiles,headers,config or exact changes. Saved read-only comparison listings private build/continue_b1/alias_*_{compiled,original}.s.
