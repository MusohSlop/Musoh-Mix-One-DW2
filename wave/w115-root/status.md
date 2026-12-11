# Later bounded comparisons

- OpenCobjectFile stays at score 4 (560 B). Scoped native and read-only record snapshots preserve the number-spill/subtype-load timing. Early paired byte snapshots score 8.
- CheckLenzFlareDisp stays at 13 (724 B). Guard and positive-return forms leave the in-loop return block after the default path. Clamp and scoped return-variable forms introduce further scheduling changes.
- engi_mode_flow stays at 8 (768/776 B). A while guard is code-neutral. Separating completion outcomes or normalizing the load argument removed more of the original tail rather than restoring the copy.
- SetUseFog stays at 36 (208 B). Moving the cursor declaration into a native guarded do-loop still schedules the early prims load into the guard's delay slot. The scoped prim field snapshot is code-neutral.
- FreeSelectCharaModels stays at 12 (104/112 B). A read-only parts snapshot and null guard preserve the argument-copy short-loop count. Native array indexing produces 112 B with additional register differences. The call-loop padding and countdown placement need another compiler cause.
- check_can_use_charactor stays at 8 (904 B, 192 owned table bytes match). The inverted explicit result branch reproduces the baseline. Short-circuit and normalized result forms change code layout and the owned table, so the existing result form is retained.
- SetViewOneShot stays at 31 (800/796 B with 12 owned literals matching). The original uses one normal slot twice in the long-distance path. Sharing the source local or reusing an explicit position pointer regresses allocation, so these forms were discarded. The earlier exact-sidecar commit carried a complete draft with the same old discrepancy.
- CModelData::Create stays at 7 (744 B, all 294 owned diagnostic bytes match). The model buffer's existing quadword view, native byte cursor, footer update, guarded do-loop and const pointer all produce the same skeleton-loop register allocation.
