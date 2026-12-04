#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
/* Draft imported from legacy dw2-worktrees/slot-E/src/slot_E249.c (wave 2, n5c). */
typedef unsigned int u32;

typedef struct {
    unsigned short held, pressed, repeated;
    unsigned char analogHeld, analogPressed, analogRepeated;
    unsigned char analog[8], sticks[4], pressure[12];
} Pad;

typedef struct {
    unsigned char error, mode;
    unsigned short buttons;
    unsigned char analog[4], pressure[12], reserved[12];
} PadSample;

typedef struct {
    unsigned int padArea[64];
    unsigned char digitalCount[16], digitalRepeat[16];
    unsigned char analogCount[8], analogRepeat[8];
    PadSample samples[3], latest;
} Work;

typedef struct {
    int state, oldstate, error, command, unknown, mode;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char tail[__SIZEOF_POINTER__ == 8 ? 64 : 52];   /* (64-bit: the two actuators' data pointers 8 bytes: 0x58 a port) */
#else
    char tail[52];
#endif
} Info;

extern Pad g_aPadData[2], *g_pPadData;
extern Work g_aPadWorkData[2];
extern Info g_aPadInfo[2];
extern u32 g_ui32PadVTimer, g_ui32Repeat1st, g_ui32Repeat2nd;
extern int g_bSoftReset;
extern int scePadInit(int);
extern int sceGsSyncV(int);
extern int scePadInfoMode(int, int, int, int);
extern int scePadPortOpen(int, int, void *);

static inline void InitSamples(Work *work)
{
    u32 j;

    for (j = 0; j < 3; j++)
        work->samples[j].error = 255;
}

static inline void ClearPad(Pad *pad)
{
    int j;

    pad->held = 0;
    pad->pressed = 0;
    pad->repeated = 0;
    pad->analogHeld = 0;
    pad->analogPressed = 0;
    pad->analogRepeated = 0;
    for (j = 0; j < 8; j++)
        pad->analog[j] = 0;
    for (j = 0; j < 4; j++)
        pad->sticks[j] = 127;
    for (j = 0; j < 12; j++)
        pad->pressure[j] = 0;
}

static inline void ResetWork(Work *work)
{
    int j;

    for (j = 0; j < 16; j++) {
        work->digitalCount[j] = 0;
        work->digitalRepeat[j] = 0;
    }
    for (j = 0; j < 8; j++) {
        work->analogCount[j] = 0;
        work->analogRepeat[j] = 0;
    }
}

static inline void ClearWork(void)
{
    int i;

    for (i = 0; i < 2; i++)
        ResetWork(&g_aPadWorkData[i]);
}

static inline void InitData(void)
{
    u32 i;

    for (i = 0; i < 2; i++)
        ClearPad(&g_aPadData[i]);
}

static inline void InitWorkData(void)
{
    u32 i, j;

    for (i = 0; i < 2; i++) {
        Work *work = &g_aPadWorkData[i];
        for (j = 0; j < 16; j++) {
            work->digitalCount[j] = 0;
            work->digitalRepeat[j] = 0;
        }
        for (j = 0; j < 8; j++) {
            work->analogCount[j] = 0;
            work->analogRepeat[j] = 0;
        }
        InitSamples(work);
        work->latest.error = 255;
    }
}

static inline void InitInfo(void)
{
    u32 i;
    Info *info;

    info = g_aPadInfo;
    for (i = 0; i < 2; i++, info++) {
        u32 mode;
        info->state = 1;
        info->oldstate = 1;
        info->error = 0;
        mode = scePadInfoMode(i, 0, 1, 0) << 16;
        mode |= scePadInfoMode(i, 0, 2, 0);
        info->mode = mode;
        info->command = 0;
    }
}

int bInitPad(u32 repeat1, u32 repeat2)
{
    u32 i, retry;

    g_pPadData = g_aPadData;
    g_ui32PadVTimer = 0;
    retry = 0;
    while (scePadInit(0) != 1 && retry < 60) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_vsync();
#else
        sceGsSyncV(0);
#endif
        retry++;
    }
    if (retry >= 60)
        return 0;
    InitData();
    g_bSoftReset = 0;
    InitWorkData();
    InitInfo();
    g_ui32Repeat1st = repeat1;
    g_ui32Repeat2nd = repeat2;
    ClearWork();
    for (i = 0; i < 2; i++) {
        retry = 0;
        while (scePadPortOpen(i, 0, g_aPadWorkData[i].padArea) != 1 && retry < 60) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            r_vsync();
#else
            sceGsSyncV(0);
#endif
            retry++;
        }
        if (retry >= 60)
            return 0;
    }
    return 1;
}
