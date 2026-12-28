#ifndef DW2_047_OPTION_REGION
#define DW2_047_OPTION_REGION
/* Region layout of the option work area. The US build (SLUS_200.79) grows the KPuts handle array at
   0x38dcc from 11 to 41 entries, so every field from 0x38df8 on moves by OC_GROW; KPuts handles
   are "free" at 128 instead of 256. Units that keep their own ocp struct include this part alone
   with OC_REGION_ONLY defined. */
#include "region.h"
#include "platform.h"
/* Europe (SLES_500.57, made from the US build): the two KPuts packet frames at 0x140 hold 1150 packets of 0x90
   bytes instead of 754, and so does the message pool at 0x394cc (US offset), so every field after frame 0 moves:
   OC_OFS maps a US offset to this region's (frame 1 by 0xdec0, the rest by 0x1bd80, after the pool by 0x25200). */
#if DW2_REGION >= DW2_REGION_EU
#define OC_PACKETS    1150
#define OC_POOL_SPLIT 126       /* OMsg2Vifgt: first message of the general pool range */
#define OC_OFS(o) ((o) >= 0x4af8c ? (o) + 0x25200 : (o) >= 0x35180 ? (o) + 0x1bd80 : (o) >= 0x1a960 ? (o) + 0xdec0 : (o))
#define OC_SECTOR     0xe4e6    /* disc sector base of the option files (OptionGrpRead, Optionsec_read) */
#define OC_ADVICE_Y6  384       /* OptionAdviceStandard window y on page 6 */
#define OC_ADVICE_Y   458       /* OptionAdviceStandard window y on the other pages */
#define OC_MC_ERIA_ARGS 0, 0, 16, 20, 200, 84, 420, 64, 196, 236
#define OC_BGM_Y      176       /* OBGMTestKPutsEria window y (PAL screen) */
#if DW2_PAL
#define OC_FR(n)      ((n) * 5 / 6)   /* a 60 Hz frame count at 50 Hz */
#else
#define OC_FR(n)      (n)
#endif
#elif DW2_REGION >= DW2_REGION_US
#define OC_PACKETS    754
#define OC_POOL_SPLIT 114
#define OC_OFS(o)     (o)
#define OC_SECTOR     0xec7d
#define OC_ADVICE_Y6  336
#define OC_ADVICE_Y   400
#define OC_MC_ERIA_ARGS 0, 0, 16, 20, 200, 64, 420, 64, 196, 236   /* MC2_MOJI_PITCH, MC2_WIN_X, MC2_WIN_W */
#define OC_BGM_Y      164
#define OC_FR(n)      (n)
#else
#define OC_PACKETS    754
#define OC_POOL_SPLIT 114
#define OC_OFS(o)     (o)
#define OC_SECTOR     0xed5f
#define OC_ADVICE_Y6  336
#define OC_ADVICE_Y   400
#define OC_MC_ERIA_ARGS 0, 0, 16, 300, 64, 320, 64, 196, 236
#define OC_BGM_Y      164
#define OC_FR(n)      (n)
#endif
/* France (SLES_500.58) and Germany (SLES_500.59), made from the European build: other option-file sectors and the
   memory-card window of OptionMCardInit. */
#if DW2_REGION >= DW2_REGION_FR
#undef OC_SECTOR
#undef OC_MC_ERIA_ARGS
#define OC_MC_ERIA_ARGS 0, 0, 12, 18, 232, 80, 388, 108, 196, 320
#define OC_GW(w)      ((w) * 24 >> 5)   /* FR/DE: a glyph is 24/32 of the font size wide */
#if DW2_REGION == DW2_REGION_FR
#define OC_SECTOR     0xf412
#else
#define OC_SECTOR     0xf32a
#endif
#endif
#ifndef OC_GW
#define OC_GW(w)      (w)
#endif
#define OC_FRAME_SIZE (OC_PACKETS * 0x90)   /* one KPuts packet frame: 0x1a820 in Japan and the US */
/* The option table has eight pages of eight rows, and the main menu (page 0) uses all eight. The PC build's main
   menu has a ninth, MODIFICATIONS (port/include/pc_mods_menu.h), so its page 0 is a copy with nine rows that
   the port keeps (pc_ost0, pc_option_rows.h): the units that walk a page's rows take the page through
   OC_PAGE_PTR, with a nine-row view of their own page type on the PC, and its row count from OC_PAGE_ROWS. */
#if DW2_PLATFORM == DW2_PLATFORM_PC
extern unsigned char pc_ost0[];
#define OC_PAGE_ROWS(m)        ((m) ? 8u : 9u)
#define OC_PAGE_PTR(type, m)   ((m) ? (type *)&ost[m] : (type *)pc_ost0)
#else
#define OC_PAGE_ROWS(m)        8
#define OC_PAGE_PTR(type, m)   (&ost[m])
#endif
/* The message lists at 0x38eec (+ OC_GROW): ids 0-95 are the images of oid, 96 the selected row's shadow, and
   97 + n the text omenu[n]. The PC build has more of them, for the rows it adds to the pages
   (port/include/pc_option_rows.h: texts 77 to 158), so there the message pool behind the lists and everything
   after it lie OC_LIST_GROW bytes further on: OC_OFS adds that from the pool's offset on. */
#if DW2_PLATFORM == DW2_PLATFORM_PC
#define OC_LISTS      256
#define OC_LIST_GROW  ((OC_LISTS - 173) * 8)
#undef OC_OFS
#if DW2_REGION >= DW2_REGION_EU
#define OC_OFS32(o) (((o) >= 0x4af8c ? (o) + 0x25200 : (o) >= 0x35180 ? (o) + 0x1bd80 : (o) >= 0x1a960 ? (o) + 0xdec0 : (o)) + \
                     ((o) >= 0x39454 + OC_GROW ? OC_LIST_GROW : 0))
#else
#define OC_OFS32(o) ((o) + ((o) >= 0x39454 + OC_GROW ? OC_LIST_GROW : 0))
#endif
#if __SIZEOF_POINTER__ == 8
/* The 64-bit program: a list entry ({int flags; message *head}) is 16 bytes, the lists start on an 8-byte
   boundary, and a pool message is 104 bytes (`next` at 96 instead of 92), so the work area grows from the lists on.
   OC_OFS maps an offset of the 32-bit layout (OC_OFS32) onto the 64-bit one: unchanged before the lists, entry by
   entry through the lists and the pool, by their whole growth after the pool. Every unit's view of the work area
   is checked against this map by tools/pc_port/ocp_views.py (Daniel's report of 2026-12-06: Options crashed). */
#define OC_L32        OC_OFS32(0x38eec + OC_GROW)
#define OC_P32        (OC_L32 + OC_LISTS * 8)
#define OC_E32        (OC_P32 + OC_PACKETS * 96)
#define OC_L64        ((OC_L32 + 7) / 8 * 8)
#define OC_P64        (OC_L64 + OC_LISTS * 16)
#define OC_E64        (OC_P64 + OC_PACKETS * 104)
#define OC_M64(f)     ((f) <= OC_L32 ? (f) : \
                       (f) < OC_P32 ? OC_L64 + ((f) - OC_L32) / 8 * 16 + (((f) - OC_L32) % 8 ? 8 : 0) : \
                       (f) < OC_E32 ? OC_P64 + ((f) - OC_P32) / 96 * 104 + \
                                      (((f) - OC_P32) % 96 < 92 ? ((f) - OC_P32) % 96 : ((f) - OC_P32) % 96 + 4) : \
                       OC_E64 + ((f) - OC_E32))
#define OC_OFS(o)     OC_M64(OC_OFS32(o))
/* The option model's block (OC_OFS(0x36980): its model, motion and drawing state, 0x23e8 bytes in the 32-bit
   layout) holds types with pointers that the rest of the game shares, larger in 64-bit than the block: the 64-bit
   program keeps them apart, in oc_model64 (OptionGrpRead.c), and the units that use them take them from there. */
extern unsigned char oc_model64[];
#define OC_MODEL64_BYTES 0x3400
#define OC_MODEL64    ((void *)oc_model64)                   /* the model (Model, 024_ddinit.h) */
#define OC_MOTION64   ((void *)(oc_model64 + 0x40))          /* its motion (GsMotion, 009_gsfunc.h) */
#define OC_DRAW64     ((void *)(oc_model64 + 0x400))         /* its drawing state (Draw, set_draw_model.c) */
#define OC_COORD64    0x60      /* GsMotion's coordinate (0x40 in 32-bit) */
#define OC_DIRTY64    0x98      /* GsCoord's dirty (0x8c in 32-bit) */
/* The drawing state's kind (calc_lwm, slot_E250.c: 0x21d8 in 32-bit, 0x223c in 64-bit). In the 32-bit block it is the
   option's mode word, OC_OFS(0x38d68), which OptionGrpRead sets to 2 (every bone in order); kept apart, it is set
   beside the mode, or calc_lwm reads kind 0 and walks a unit's bone numbers past this model's bones. */
#define OC_KIND64     (*(int *)(oc_model64 + 0x400 + 0x223c))
#else
#define OC_OFS(o)     OC_OFS32(o)
#endif
#else
#define OC_LISTS      173
#endif
#if DW2_REGION >= DW2_REGION_US
#define OC_TEXT_COUNT 41
#define OC_GROW       0x78
#define OC_NO_TEXT    128
#define OC_ALLOC_SIZE OC_OFS(0x4aff0)
#define OC_RECORD_PARAMS int, int, int   /* category, row, column: the records page is 10 x 4 */
#define OC_ADVICE_X   16        /* OptionAdviceStandard window x */
#if DW2_REGION >= DW2_REGION_FR
#define OC_BGM_TITLE  45        /* FR/DE: longer BGM test titles */
#else
#define OC_BGM_TITLE  39        /* bgmtest_title row length */
#endif
#define OC_BGM_TEXT   64        /* OBGMTestPlayingKPuts line buffer */
#define OC_MOJI_PARAMS int, int /* KWindowMojiSize takes a second argument */
#define OC_MOJI_SIZE(us, size) KWindowMojiSize(us, size)
#define OC_MC_STATE_END 105     /* = MC2_STATE_END (050_memcard.h) */
#define OC_MC_ERIA_PARAMS int, int, int, int, int, int, int, int, int, int
#else
#define OC_TEXT_COUNT 11
#define OC_GROW       0
#define OC_NO_TEXT    256
#define OC_ALLOC_SIZE 0x4af80
#define OC_RECORD_PARAMS int, int        /* category, row */
#define OC_ADVICE_X   0
#define OC_BGM_TITLE  23
#define OC_BGM_TEXT   48
#define OC_MOJI_PARAMS int
#define OC_MOJI_SIZE(us, size) KWindowMojiSize(size)
#define OC_MC_STATE_END 81
#define OC_MC_ERIA_PARAMS int, int, int, int, int, int, int, int, int
#endif
#define OC_TEXT_STAGE (OC_TEXT_COUNT - 1)   /* last handle: the stage name on the records page */
#define OC_MSG_STRIDE (OC_OFS(0x39454 + OC_GROW + 96) - OC_OFS(0x39454 + OC_GROW))   /* a pool message: 96 bytes (104 in 64-bit) */
/* where the message lists start, for code that indexes them from a raw pointer (OMsgNode, PcoList). OC_OFS maps
   the lists' 32-bit offset as the end of what comes before them, which is what a view's gap up to them needs; the
   64-bit entries themselves start on the next 8-byte boundary, as a view's member of the entries' type does. */
#ifdef OC_L64
#define OC_LIST_AT    OC_L64
#else
#define OC_LIST_AT    OC_OFS(0x38eec + OC_GROW)
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
#undef OC_ALLOC_SIZE
#if DW2_REGION >= DW2_REGION_US
#define OC_ALLOC_SIZE OC_OFS(0x4aff0)
#elif __SIZEOF_POINTER__ == 8
#define OC_ALLOC_SIZE OC_OFS(0x4af80)     /* (after the pool: the 32-bit size and the lists' and pool's growth) */
#else
#define OC_ALLOC_SIZE (0x4af80 + OC_LIST_GROW)
#endif
#endif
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
#define OC(type, offset) (*(type *)(ocp + OC_OFS(offset)))

#define OC_TICKS      0x38d74   /* int: frame counter, incremented by every loop */
#define OC_ENDED      0x38d70   /* int */
#define OC_PAGE       0x38d7c   /* int: menu page */
#define OC_TIP        0x38d84   /* int: menu row */
#define OC_DIRTY      0x38dc4   /* u32: redraw state, kept to 4 bits */
#define OC_TEXT       0x38dcc   /* int[OC_TEXT_COUNT]: KPuts handles */
#define OC_ABORT      (0x38ee8 + OC_GROW)   /* int: soft-reset abort flag */
typedef struct { u8 pad[OC_OFS(OC_TEXT)]; int text[OC_TEXT_COUNT]; } OcTextArea;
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memset(void *, int, unsigned int);
#endif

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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void OptionScreenAdjustInit(int frame);   /* as defined */
#else
extern void OptionScreenAdjustInit(void);
#endif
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
