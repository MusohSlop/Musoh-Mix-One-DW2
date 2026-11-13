#ifndef DW2_003_SYSTEM_H
#define DW2_003_SYSTEM_H
/* 003_system.c shared declarations (layouts from the exact units SetFeedBack / SetDisplayPosition) */
typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct Config {
    unsigned enabled:1;
    unsigned pad:4;
    unsigned mode:2;
    unsigned flag7:1;
    unsigned alpha:8;
    unsigned rest:16;
    u32 prefix[3];
    u32 dispfb;                                     /* DISPFB low word */
    unsigned dbx:11, dby:11, dispfb_pad:10;         /* DISPFB high word */
    unsigned dx:12, dy:11, magh:4, magv:2, spare:3; /* DISPLAY low word */
    unsigned dw:12, dh:11, spare2:9;                /* DISPLAY high word */
    u32 tail[2];
} Config;

/* The same 40-byte record seen as GS register images (DISPFB at 0x10, DISPLAY at 0x18). */
typedef struct ConfigRegs { u32 head[4]; u64 dispfb, display; u32 tail[2]; } ConfigRegs;
typedef struct GsDispFb { u64 fbp:9, fbw:6, psm:5, pad0:12, dbx:11, dby:11, pad1:10; } GsDispFb;
typedef struct DispEnv { GsDispFb dispfb; u64 display; } DispEnv;
extern Config *gpDBuffPtr;

/* Shared with the VBlank interrupt handler main_callback (0x200c40, registered by
   set_main_callback through AddIntcHandler(INTC_VBLANK_S)): the handler writes giVSyncCnt,
   giFrameCnt and gbMainRun and reads gbDrawFlag. Audit: wave/w2-n4/003_system_volatile_audit.md.
   The legacy exact units SyncVSync, SetDraw, SetSwap, wait_vsync declare the same objects volatile. */
extern volatile int gbMainRun, gbDrawFlag, giFrameCnt, giVSyncCnt;
/* Proven volatile by tools/volatile_test.py (route B, docs/PROCESS.md); defined in 003_system.c. */
extern volatile int gScreenX, gScreenY, gResH, gResV, gResV_div;
/* Route B: set_main_graph stores gInterraceMode (0x2014a0) and reloads it (0x2014b0) with no store
   between; read by the VBlank handler main_callback. volatile_test.py gInterraceMode: no exact unit
   touched, no failures. */
extern volatile int gInterraceMode;
/* Route A2 (async reader, docs/PROCESS.md): read by the VBlank handler main_callback. */
extern volatile u64 gClearColor;
extern volatile int gbCrtOnFlag;
/* Written by the VBlank interrupt handler main_callback (0x200c40, sd at 0x2013f0..0x201404):
   asynchronous writer, as in 004_view.h / 081_title.h. The original keeps the giFrameCnt
   load after these stores, which only volatile stores force. */
extern volatile u64 pad_data, pad_tr, pad_rp;
#endif
