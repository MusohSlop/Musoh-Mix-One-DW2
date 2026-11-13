#ifndef DW2_003_SYSTEM_H
#define DW2_003_SYSTEM_H
/* 003_system.c shared declarations (layouts from the exact units SetFeedBack / SetDisplayPosition) */
typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct Config {
    unsigned enabled:1;
    unsigned pad:7;
    unsigned alpha:8;
    unsigned rest:16;
    u32 prefix[3];
    u32 dispfb;                                     /* DISPFB low word */
    unsigned dbx:11, dby:11, dispfb_pad:10;         /* DISPFB high word */
    unsigned dx:12, dy:11, magh:4, magv:2, spare:3; /* DISPLAY low word */
    unsigned dw:12, dh:11, spare2:9;                /* DISPLAY high word */
    u32 tail[2];
} Config;
extern Config *gpDBuffPtr;

/* Shared with the VBlank interrupt handler main_callback (0x200c40, registered by
   set_main_callback through AddIntcHandler(INTC_VBLANK_S)): the handler writes giVSyncCnt,
   giFrameCnt and gbMainRun and reads gbDrawFlag. Audit: wave/w2-n4/003_system_volatile_audit.md.
   The legacy exact units SyncVSync, SetDraw, SetSwap, wait_vsync declare the same objects volatile. */
extern volatile int gbMainRun, gbDrawFlag, giFrameCnt, giVSyncCnt;
#endif
