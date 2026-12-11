# Wave 114 collision audit

CalcPolyCamera retains its current score 35 draft. The original loads the vertex pointer once and carries it across two aligned local copies. A scratch copy primitive with explicit alias-set-zero 16-byte input and output operands recovered that single pointer load and scored 25 at 984/984 bytes. The first-copy-only form scored 113, the cached vertex form scored 43 and the returning-pointer form scored 69. The precise copy remains a partial candidate for a separate shared review.

SetCobjPoly improved from 23 to 11 by storing the plane distance in the two native vertical-test arms. It reproduces the original f21 zero save and hoist and the second normal.y read. The original shares the distance store in a branch delay slot. The draft still duplicates it and moves neg.s. Fresh pinned whole check reports valid MISMATCH, 800/792 bytes and no owned data.

CollisionDetectFobjCamera stays at score 61. The original sample integer at .sdata+712 is 7 and the loop uses a separate immediate bound. The local sample conversion and equivalent do-while loop leave code unchanged. Previous-cell operand ordering is also neutral. Reversing initial coordinate stores scores 68 and explicit char-based cell offsets score 161. Every probe retains the matching 8-byte owned literal range. The original split sample address formation and loop register scheduling remain unresolved.

Draw_vertex_anim_object_one matches 504 bytes with five grounded relocations. The full exact init_draw_env body, inlined as in draw_general_object_one, separates the matrix input and packet result lifetimes. It preserves the original matrix acquisition after MulMatrix and the reserve-result move in the init_env_packet delay slot. StageMatrix pointer, native reserve return and alpha field type views were code-neutral. A prebound matrix pointer still scored 4.

Init_converge_vu1_part retains score 7 at 356/356 bytes. The exact 20-slot table extent from init_converge_id and native quad-member or scoped origin-pointer views leave its table and origin register assignment unchanged. The original 4-byte literal matches.

Draw_event_flag improves 86 to 32 using the complete environment setup helper and the direct native model flags argument. The cached-flags helper reaches 76 and halfword object flags alone remain 86. Register assignment remains incomplete, but branch and delay-slot layout now agree. The tracked-source pinned check is a valid 692/692-byte mismatch with nine relocations. A native table slot selector and a separate inlined model-list traversal each stay at score 32 on the retained source.

Draw_model2 retains score 20 at 292/292 bytes. The original reuses the table slot address register for the loaded list. The exact environment helper with constant flags scores 29, a native slot selector 24 and the combination 43.

CollisionDetectCobj retains score 9 at 476/476 bytes. Explicit memory operands on the first, second or both aligned copies score 28, 32 and 53. The same three copy variants in CollisionDetectCobjUnit leave score 27 at 648/652 bytes and preserve the 4-byte literal match. Both copy audits used a scratch header.

Set_vu1_part_data retains score 144 at 1212/1228 bytes. The exact send_myself_vu1 packet transfer confirms the enclosing particle block stride. Native PVertex indexing, a typed cursor and a late scoped index score 226, 231 and 238. Each check preserves the 16-byte literal match. The original set_vu1_part_obj masks both incoming halfwords and uses an unsigned kind bound, confirming the current parameter widths without another compile.
