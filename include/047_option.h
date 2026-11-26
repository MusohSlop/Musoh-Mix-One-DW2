#ifndef DW2_047_OPTION_REGION
#define DW2_047_OPTION_REGION
/* Region layout of the option work area. The US build (SLUS_200.79) grows the KPuts handle array at
   0x38dcc from 11 to 41 entries, so every field from 0x38df8 on moves by OC_GROW; KPuts handles
   are "free" at 128 instead of 256. Units that keep their own ocp struct include this part alone
   with OC_REGION_ONLY defined. */
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define OC_TEXT_COUNT 41
#define OC_GROW       0x78
#define OC_NO_TEXT    128
#define OC_ALLOC_SIZE 0x4aff0
#define OC_RECORD_PARAMS int, int, int   /* category, row, column: the records page is 10 x 4 */
#define OC_ADVICE_X   16        /* OptionAdviceStandard window x */
#define OC_SECTOR     0xec7d    /* disc sector base of the option files (OptionGrpRead, Optionsec_read) */
#define OC_BGM_TITLE  39        /* bgmtest_title row length */
#define OC_BGM_TEXT   64        /* OBGMTestPlayingKPuts line buffer */
#define OC_MOJI_PARAMS int, int /* KWindowMojiSize takes a second argument */
#define OC_MOJI_SIZE(us, size) KWindowMojiSize(us, size)
#define OC_MC_STATE_END 105     /* = MC2_STATE_END (050_memcard.h) */
#define OC_MC_ERIA_PARAMS int, int, int, int, int, int, int, int, int, int
#define OC_MC_ERIA_ARGS 0, 0, 16, 20, 200, 64, 420, 64, 196, 236   /* MC2_MOJI_PITCH, MC2_WIN_X, MC2_WIN_W */
#else
#define OC_TEXT_COUNT 11
#define OC_GROW       0
#define OC_NO_TEXT    256
#define OC_ALLOC_SIZE 0x4af80
#define OC_RECORD_PARAMS int, int        /* category, row */
#define OC_ADVICE_X   0
#define OC_SECTOR     0xed5f
#define OC_BGM_TITLE  23
#define OC_BGM_TEXT   48
#define OC_MOJI_PARAMS int
#define OC_MOJI_SIZE(us, size) KWindowMojiSize(size)
#define OC_MC_STATE_END 81
#define OC_MC_ERIA_PARAMS int, int, int, int, int, int, int, int, int
#define OC_MC_ERIA_ARGS 0, 0, 16, 300, 64, 320, 64, 196, 236
#endif
#define OC_TEXT_STAGE (OC_TEXT_COUNT - 1)   /* last handle: the stage name on the records page */
#endif

#ifndef OC_REGION_ONLY
#ifndef DW2_047_OPTION_H
#define DW2_047_OPTION_H
/* Shared declarations for /home/asuzuki/act3/sc/option.c (TU 047). Names are reconstructions;
   offsets are evidenced by the original code.

   ocp points to the option-screen work area (0x4af80 bytes, memalign'ed by OptionOcInit). Its
   layout is only partly known, so fields are reached by offset through OC(type, offset). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

extern u8 *ocp;
#define OC(type, offset) (*(type *)(ocp + (offset)))

#define OC_TICKS      0x38d74   /* int: frame counter, incremented by every loop */
#define OC_ENDED      0x38d70   /* int */
#define OC_PAGE       0x38d7c   /* int: menu page */
#define OC_TIP        0x38d84   /* int: menu row */
#define OC_DIRTY      0x38dc4   /* u32: redraw state, kept to 4 bits */
#define OC_TEXT       0x38dcc   /* int[OC_TEXT_COUNT]: KPuts handles */
#define OC_ABORT      (0x38ee8 + OC_GROW)   /* int: soft-reset abort flag */
typedef struct { u8 pad[OC_TEXT]; int text[OC_TEXT_COUNT]; } OcTextArea;
#define OC_TEXTS(i)   (((OcTextArea *)ocp)->text[i])

typedef struct {
    u8 header[0x80];
    u32 record[3];              /* 0x80 */
    u8 pad[0x15e0 - 0x8c];
    int x, y;                   /* 0x15e0 display position */
} GStatus;
extern GStatus gstatus, gstatus_init;
extern char *ostage_name[11];

extern int g_bSoftReset;

extern int wait_vsync(void);
extern void kSndWrapFlush(int);
extern void KPutsVifTrans(void);
extern void *memalign(unsigned int, unsigned int);
extern void *memset(void *, int, unsigned int);

extern void OptionAdviceOnOff(int, int, u32);
extern void OCommandMsgOnOff(int, int, int, int, int);
extern void OptionCsr1Put(int, int);
extern void OptionCsr23Put(int, int);
extern void fade_start(int, int, int);
extern int fade_proc(void *, int);
extern u8 gVif1Packet[2][32];
extern void OptionRecordsInit(int, int);
extern void OptionRecordEnd(int, int);
extern void OptionRecordCommonPut(int, int);
extern int OptionRecordInput(int, int);
extern void ORecordKPutsEria(OC_RECORD_PARAMS);
extern void ORecordKPuts(OC_RECORD_PARAMS);
extern void KPutsPlconClear(int);
extern void KPutsPlMozaikuOnOff(int, int);
extern int KPuts(const char *);
extern void KWindowSetMozaiku(int);
extern void OptionAnimeBackElastic(int);
extern void OptionAnimeCommandMsg(int);
extern void OptionVifTrans(int);
extern void OptionScreenAdjustInit(void);
extern void OptionScreenAdjustCommonPut(int);
extern int OptionScreenAdjustInput(int);
extern void OptionScreenAdjustEnd(int);

/* Soft reset check shared by the option loops. The goto form keeps jump.c from turning the 0/1 result
   into 'r=0; if (abort) r=1' before sched1 (which then hoists r=0 and costs the original v0/v1 choice). */
static __inline__ int OptionAbort(void)
{
    if (g_bSoftReset)
        OC(int, OC_ABORT) = 1;
    else if (!OC(int, OC_ABORT))
        goto z;
    return 1;
z:
    return 0;
}

#endif
#endif /* OC_REGION_ONLY */
