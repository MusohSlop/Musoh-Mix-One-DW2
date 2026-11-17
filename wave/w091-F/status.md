SMES_DrawStage: MATCH, 176 bytes; branch-local doubled alpha closes scheduling tie.
Bri_draw: nonmatching 12 -> 4; separate final packet-loop counter; remaining address-expression allocation.
Parked after 8 iterations each: init_situation (5), playback_camera (9), Mc2ExtGameLoadRead (12), get_jh_id (11).
KPutsStrLen: nonmatching 146 -> 53; signed terminator/unsigned character loads and escape switch now follow binary.
Parked after 8 iterations: OCommandKageMake (15), KPutsStandard (27).
KPutsSeatColor: MATCH, 312 bytes; inline RGB-packing helper fixes setup scheduling/register allocation.
set_BriLoopMoji: nonmatching 24 -> 13; separate stage indices restore branch-local shifts; setup scheduling remains.
Parked unchanged after 8 iterations: MusouMCardGameStartKakunin (18).
OptionEditAnimeSub: MATCH, 356 bytes; RGBAQ helper and vertex-order stores fix packing/scheduling.
KPutsSPControlExtFade: nonmatching 42 -> 2; direct vertex-order color updates; only first-call delay-slot scheduling remains.
Parked SMES_DrawMess (58) after 8 iterations; RGBAQ helpers and separate counters do not improve it.
KPutsSPControlLeftFade: nonmatching 79 -> 39; counter reuse fixes vertex base/color allocation; initial half/rest/alpha allocation remains.
Parked SMES_ActInMess (46) after 8 iterations.
set_complement_pos: nonmatching 189 -> 122; divnop/swap profile and statement-form world-position calculation restore destination reload.
Parked unchanged: g_SelLR_init (73), stgclear2_set_go_param (127), OptionEditInputSub1 (38), set_complement_rot (151), each after 8 search iterations.
OptionOpEdExtKaoFade: nonmatching 165 -> 119; PRIM helper, direct color updates, and fade boolean ordering.
Parked MKNJ_SetCharaName (184) and Ls5MakeRGB (341) after 8 iterations; latter retains unexplained fivefold RGB packing in original.
OptionGcXYGet: nonmatching 335 -> 70; typed packet addressing and first/subgroup control flow.
OCommandMsgSetPos: nonmatching 336 -> 137; Mcps2 sibling 325 -> 134; established volatile globals, typed lists, rectangle helper; duplicate companion definitions removed.
MKNJ_ChgCharaName: nonmatching 240 -> 165; position expression grouping and direct tile reload; packing/division scheduling remains.
Volatile declaration basis: screen globals follow preexisting include/003_system.h:33 and include/044_kanji.h:114-115 declarations; no new volatile objects.
Parked OptionAnimeCommandMove (152) after 8 search iterations; helper and vertex-order variants did not improve the existing draft.
Parked scenario_apear_army (19) after 8 search iterations; mask/group pointer expressions did not close register swaps.
set_j_gun: MATCH, 444 bytes plus 10 owned .rodata bytes; inline army-name selection at the font call restores register lifetimes.
OptionOpEdSelKaoPut: nonmatching 237 -> 2; typed layouts, UV getters, and bounded for-loop search. Remaining branch equality operands reversed at 0xb4/0xd8; row parked at 8-iteration limit.
Parked OptionCsr1Put (186) after 8 search iterations; established volatile/global getter variants did not improve scheduling.
KPutsClearL2L: nonmatching 268 -> 68; removes unbound legacy data aliases and byte/word access errors via established kc layouts, with natural handle decomposition.
MKNJ_InitName: nonmatching 242 -> 47; correct packet/texture-info arrays, 64-bit signatures/constants, and shared TEX0 field packing remove malformed m2c arithmetic and invalid GP relocations.
KanjiLoadUV: nonmatching 329 -> 32; recovered full-width binary-search bounds/table, 96-byte GS load-image command, and pre-flush glyph pointer; register allocation remains.
set_leader_index: nonmatching 165 -> 10; direct index writes and index increment before cap check restore setup/loop allocation; tail scheduling remains.
KPutsR2L: nonmatching 278 -> 51; 990721 profile, handle decomposition, seat result reuse and inline seat-dimension calculation; initial rescale/final animation stores remain.
Next bounded pass authorized after checkpoint092: OptionOpEdSelKaoPut MATCH, 388 bytes; previously untried selected-first equality closes both branch differences on first new attempt.
Next-pass Bri_draw: MATCH, 704 bytes; typed 256-byte frame view closes third packet address and unsigned frame-base arithmetic closes final addition order (4 attempts).
Next pass: ExtFade remains 2 after 8 fresh hypotheses; set_leader_index remains 10 after 6 fresh counter/guard hypotheses, parked without more concrete leads.
MKNJ_InitTex: nonmatching 434 -> 143; corrected arrays, 7-byte unit records, name pointer strides, and signed integer glyph cursor; invalid GP relocations removed.
CalcMcSize: nonmatching 97 -> 93; equality-helper result initialization order restores loop-entry scheduling; outer-loop register pressure remains.
g_init_briefing_stagename_back: nonmatching 585 -> 31; scalar coordinate calculation before vector stores restores parallel divisions; halfword coordinate capture and packet increment fix packet allocation/stores.
OptionCsr23FreePut: nonmatching 640 -> 163; established volatile screen globals and ascending list activation; Y expression scheduling remains.
OMakeMsgVifgt: nonmatching 510 -> 230; cached glyph-search limit/pointer, known volatile screen globals, 990721 profile.
g_kPutNum: nonmatching 292 -> 262; owned blank/minus strings bound separately, explicit magnitude selection and padding counter; code still MISMATCH.
SMES_ReadMessData: nonmatching 232 -> 126; cached character, direct texture-result stores, and grouped CLUT offsets restore original loop structure; register allocation remains.
SMES_StartMess: nonmatching 477 -> 239; vector-based CLAMP, indexed font packet selection, and grouped initializations recover UV operations and initialization order; allocation remains.
KPutsLoop: nonmatching 461 -> 202; shared kc layouts correct seat/entry/animation strides and remove an unresolved alias; cached previous id and conditional animation lookup recover loads. Scan retains the original 257 entries, including its sentinel.
KPutsLoopPlConvert: nonmatching 206 -> 141; cached loop id and reuse of accumulated width/remaining travel restore setup and final-loop lifetimes; original first-loop pointer/cursor copies remain unexplained.
Parked MMcOpenSub (93) after 8 search iterations; phase-expression, helper, and profile hypotheses did not improve it.
MMcMkDirSub: nonmatching 145 -> 36; distinct plain-result conditions and renewed card pointer scopes match complete control flow; only saved-register allocation remains.
set_leader_name: bound its 24-byte switch table at original .rodata+0xc920; owned data MATCH and code MISMATCH (106 -> 92). Eight bounded trials found no source gain.
OptionSetAnimeCommandFade: nonmatching 115 -> 84; corrected list-clear order and non-strength-reduced loop profile restore entry argument lifetimes; remaining loop allocation differs.
Parked OptionCsr23Put (283) after 8 search iterations; known volatile declaration, coordinate helper, and profile variants did not improve the existing draft.
KPutsSeatSub: nonmatching 555 -> 247; recovered seat count/animation layout, typed packet vertices, and shared lower-band rectangle code remove invalid aliases and byte/word access errors; packet-base scheduling remains.
Ls5Make: nonmatching 776 -> 558; established volatile screen declarations restore screen reads/divisions. Parked after 2 attempts because the remaining fivefold RGB packing is the already-investigated Ls5MakeRGB blocker.
SMES_ActOutMess: nonmatching 172 -> 49; reused timer/size scalars and explicit line displacement restore division/lifetime behavior; corrected equal-value store ordering across later timer blocks.
KPutsVifcodeSort: MATCH, 748 bytes; recovered shared kc layouts and tmpno array fix malformed strides/aliases. Natural selection sort and sprite/animation compaction match on the first typed reconstruction (2 attempts including baseline).
MMcLoadGame2: nonmatching 271 -> 24; card-local result checks, established save checksum helper, and explicit no-op case returns recover full control flow. Two checksum pointer/boolean setup ties remain.
OptionAnimeCommandTSMove: nonmatching 268 -> 107; known screen declarations, direct coordinate setup, cached lower edge, and explicit depth stores restore interpolation lifetimes; packet store scheduling remains.
Parked KMakeSp (639) after 8 search iterations; corrected coordinate/packet types and established TEX0 constants did not improve the retained draft.
OptionOpEdKaoChg: nonmatching 131 -> 36; deferred duplicate-swap context and inline selection helper recover conditional address/character lifetimes; final scene loop and temporary allocation remain.
army_leader_dead_check_and_mes: nonmatching 155 -> 104; scalar float view of queued positions restores final message addressing and saved-register assignment; inner coordinate-base hoisting and morale-loop scheduling remain.
player_isolation_check_and_mes: nonmatching 201 -> 186; separate neighborhood offsets improve grid arithmetic. Parked at 8 attempts with merged queue tails and coordinate copies unresolved.
set_j_bu: nonmatching 185 -> 177; signed group-index products and sibling font-helper signature improve address allocation. Counter spill placement remains after 8 attempts.
OptionAnimeBackElastic: nonmatching 304 -> 278; separate frame/list access and reuse of the 600-tick phase remainder improve setup. Palette stores and RGBA scheduling remain after 8 attempts.
OptionRecordCommonPut: MATCH, 1,196 code bytes plus 144 owned .data bytes; exact sibling packet getter and integer primitive argument recover pointer lifetimes; vertex-order alpha writes close scheduling. Reconstructed record coordinate table matches at .data+0x43490 (6 search attempts).
Parked MMcSizeChkSub (54) after 7 fresh attempts; context scopes, phase helper, and compiler variants leave the three saved-register rotation unresolved.
ORecordKPuts: nonmatching 1168 -> 974; known static data bindings remove unresolved aliases; fixed selector/category distinction and rank-string/variadic declarations. Eight attempts leave substantial tail-merging/allocation differences; owned format data remains unreconstructed.
Parked OptionMainInput (99) after 8 attempts; sequential/nested switch and explicit zero-input cases do not reproduce the original decision tree.
g_set_smallmap_kyoten: MATCH, 1,264 code bytes plus 4 owned .lit4 bytes; reused exact g_set_objMatrix body, post-write list increment, and natural rotation-axis store order recover all matrix/loop scheduling (8 attempts). Existing shared EE matrix macro only.
MMcChDirSub: nonmatching 73 -> 31; clear-loop count initialization restores most pointer/counter allocation. Saved-register swap and two loop ties remain after 8 attempts.
KPutsMain: nonmatching 878 -> 288; shared context layout removes malformed pointers/unbound alias, and inline handle/cell searches recover allocation and occupancy addressing. Remaining span-loop and character-dispatch scheduling parked after 8 attempts.
MMcCardChkSub: MATCH, 1,532 code bytes plus all 120 owned .rodata bytes; explicit zero card-type case, clear-pointer declaration order, and scoped message/result helpers recover full control flow and allocation (5 attempts).
OptionOpEdCommonPut: nonmatching 934 -> 657; exact sibling packet getter/int primitive/alpha-write order fix final message updates; established screen declarations and typed line/info helpers improve rectangle setup. Position-block scheduling remains after 8 attempts.
stgclear0_init: nonmatching 508 -> 338; established volatile resolution declaration, direct sprite-coordinate setup, and shared row/panel counter improve inner loops. Frame-counter spill and panel-loop scheduling remain after 8 attempts. Parked OptionInit (20) after 8 attempts; fade/stage spill slots and inner branch delay remain.
set_menu_VS: nonmatching 480 -> 373; exact sibling army-name/colored-font helpers and separate current/next index restore text/coordinate lifetimes. Owned 10-byte string MATCH; loop strength reduction and register scheduling remain after 8 attempts.
KPrintf: nonmatching 1667 -> 19; native EE varargs, recovered 512-byte number buffer, exact decimal/hex emitter bodies, and structured width/precision/string handling replace malformed m2c frame accesses. Code has original 1,772-byte size; upper-case reload and two long-value register ties remain after 8 attempts.
KPutsVifTrans: nonmatching 1833 -> 740; shared context and typed packet views correct all strides/unbound aliases; native GIF bitfields restore register packets. Recovered 64-byte mosaic mask table at .data+0x3f590 MATCH. Frame lifetime and packet/tag scheduling remain after 8 attempts.
stgclear3_init: nonmatching 475 -> 437; coordinate records now include their three-word view and the table retains its proven eight-byte alignment at original 0x382c40, recovering aligned copies. Parked after 6 attempts; outer-counter coalescing and stable-sort allocation remain, and helper/no-GCSE variants did not improve them.
MKNJ_DrawName: nonmatching 835 -> 824; native FP division with pinned divnop/swap profile and natural position-axis order improve projection setup. Name-plate alias/reload and packet-store scheduling remain after 8 attempts; helper, raw-buffer, integer-address and no-strict-alias variants did not improve it. Parked get_replaydata (557) after 6 fresh result/record/group-helper hypotheses; exact latter half preserved.
StageClear: nonmatching 465 -> 37; corrected no-argument call signatures and mode 1/2 loop-exit clearing, separate fade result/final skip handoff, explicit card states and swap assembler restore state-machine control flow. All owned data MATCH: 12-byte slot table and 88-byte string/switch-table region. Parked after 8 attempts with pad/fade setup scheduling ties.
set_message: nonmatching 107 -> 2; inline history-save and typed point/pair copy helpers recover all copy-address hoisting, loop registers and original 3,148-byte size. Eight attempts leave only the initial kind-load order. Parked unchanged scenario_sekiheki_gi (17) after 3 name-helper/profile attempts, and scenario_gojougen_gi (463) after 6 pointer/helper/queue/no-GCSE attempts; no new concrete lead remains.
scenario_gojougen_shoku: nonmatching 619 -> 527; explicit message-group pointers, shared point cursor and delayed guarded lookups improve coordinate loads/lifetimes. Saved-register rotation and message scheduling remain after 8 attempts. Parked scenario_gappi_gi (126) unchanged after 6 pointer-scope/leader/helper attempts. Ownership transferred at clean boundaries: 047 to A, 048 to D, 060 to E; Bri_set baseline1644/scoped initial counter1638 was scratch-only after 2 attempts, leaving E six attempts.
scenario_koroukan_allies: nonmatching 176 -> 170; corrected enemy-selection comparison to preserve the original skip-on-equality behavior. Register/queue-address scheduling remains; pointer-scope, selector-helper, scalar queue and assembler variants did not improve it, parked after 6 attempts.
scenario_kanto_enemy: nonmatching 188 -> 129; shared function-scope leader/next pointer recovers leaf-block register lifetimes while retaining the original 4,516-byte size. Contact-scope and distance-loop sharing variants did not improve it; parked after 6 attempts with queue/group pointer rotations and late store scheduling unresolved.
scenario_gappi_go: nonmatching 488 -> 71; separate officer search/message emission restores nonrotated loop and removes invariant hoisting. Fixed-leader versus iterator roles, explicit position/name pointers and shared name scalar recover register lifetimes. Original 4,676-byte size; remaining queue/reinforcement scheduling parked at 8 attempts.
scenario_kanto_allies: nonmatching 306 -> 155; preserving the group-array base across leader checks restores the original extra saved register. Cached army value, fixed-target/iterator roles, guarded pointer setup, flag-store ordering and shared X scalar improve remaining loops. Parked after 8 attempts with register/FP scheduling differences.
