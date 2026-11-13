# 003_system.c: volatile audit (wave 2, n4)

Objects: `gbMainRun`, `gbDrawFlag`, `giFrameCnt`, `giVSyncCnt` (declared once, volatile, in include/003_system.h).

Asynchronous accessor: `main_callback` (0x200c40). `set_main_callback` (0x2010a0) registers it with
`AddIntcHandler(2, main_callback, 0)` (INTC 2 = VBLANK_S) and enables that interrupt.
In the original main_callback:
- giVSyncCnt: lw 0x200c70, sw 0x200c80 (increment), lw 0x200c8c
- gbDrawFlag: lw (read by the handler)
- gbMainRun: lw 0x200e04, sw 0x201070
- giFrameCnt: lw 0x201048, sw 0x201050 (increment)
(addresses from tools/export_asm.py main_callback.)

Code evidence: set_main_callback keeps all four stores in source order around the uncached
`ld` of GS CSR (0x12001000); with plain `int` the scheduler sinks them past the load (score 88),
with the volatile declaration it is byte-identical. The legacy exact units SyncVSync (spin on
giVSyncCnt), SetDraw, SetSwap and wait_vsync already use these objects as volatile.
