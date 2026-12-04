/* 050_memcard.c (/home/asuzuki/act3/sc/memcard.c) shared declarations.
 *
 * Mc2Data (0x371328, 152 bytes, .data) is declared volatile as one object, once, here, and
 * every function of this file uses this declaration (docs/PROCESS.md volatile rule).  Its
 * asynchronous writer: Mc2GetInfo passes &Mc2Data.type/free/formatted to sceMcGetInfo, which
 * registers mceGetInfoApdx (0x304388) as the SIF RPC end function; that runs from the SIF DMA
 * interrupt (_sceSifCmdIntrHdlr -> _request_end) and stores the three fields.
 * See wave/mc2data_volatile_audit.md.
 */
#ifndef MEMCARD_050_H
#define MEMCARD_050_H

#include "region.h"

/* SLUS_200.79 keeps one more save file per card (first/second gain an entry), marks an empty
   KPuts window handle with 128 instead of 256, passes a character pitch to KWindowMojiSize and
   opens the message window at x 200, 420 wide (JP: x 300, 320 wide). */
#if DW2_REGION >= DW2_REGION_US
#define MC2_FILES 6
#define MC2_TEXT_NONE 128
#define MC2_WIN_X 200
#define MC2_WIN_W 420
#define MC2_MOJI_PITCH 20
#define MC2_STATE_END 105      /* 35 mmc_func00 steps of 3 states (8 new: MMcLoad2Game*, MMcSave2Game*) */
#define MC2_OPEN_STEPS 24      /* MMcOpenSub steps */
#define MC2_OPEN_LOAD_STEPS 8  /* MMcOpenSub steps that report the load-side message */
#define MC2_WORK_BYTES 0x2c800 /* Mc2Data.work buffer of the game load/make wrappers */
#define MC2_SAVE_CLUSTERS 288  /* free 1 KB clusters a new save needs */
#else
#define MC2_FILES 5
#define MC2_TEXT_NONE 256
#define MC2_WIN_X 300
#define MC2_WIN_W 320
#define MC2_STATE_END 81
#define MC2_OPEN_STEPS 16
#define MC2_OPEN_LOAD_STEPS 4
#define MC2_WORK_BYTES 26624
#define MC2_SAVE_CLUSTERS 128
#endif

/* France and Germany print 12x18 text (pitch 18) in a wider, taller message window. */
#if DW2_REGION >= DW2_REGION_FR
#undef MC2_WIN_X
#undef MC2_WIN_W
#undef MC2_MOJI_PITCH
#define MC2_WIN_X 232
#define MC2_WIN_W 388
#define MC2_MOJI_PITCH 18
#define MC2_MOJI_SIZE 12
#define MC2_WIN_H 108
#define MC2_INPUT_Y 320
#else
#define MC2_MOJI_SIZE 16
#define MC2_WIN_H 64
#define MC2_INPUT_Y 236
#endif

/* Default message window y (Mc2Data.win_y): the European executable opens it 20 lines lower. */
#if DW2_REGION >= DW2_REGION_FR
#define MC2_WIN_Y 80
#elif DW2_REGION >= DW2_REGION_EU
#define MC2_WIN_Y 84
#else
#define MC2_WIN_Y 64
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the work pointer past the PS2 object (at 0xb0; the data unit gives Mc2Data 368 bytes), its 4-byte
   word left in place, so that the memory card units' own views of Mc2Data (gaps sized by the PS2 offsets) keep
   every other member where this declaration has it (tools/pc_port/m64_globals.py) */
typedef volatile union {
    struct {
        int state;            /* 0x00 */
        int pending;          /* 0x04 */
        int retries;          /* 0x08 */
        int command;          /* 0x0c */
        int result;           /* 0x10 */
        int port;             /* 0x14 */
        int slot;             /* 0x18 */
        int type;             /* 0x1c  async: mceGetInfoApdx */
        int free;             /* 0x20  async: mceGetInfoApdx */
        int formatted;        /* 0x24  async: mceGetInfoApdx */
        int handle;           /* 0x28 */
        int add_directory;    /* 0x2c */
        int first[MC2_FILES];  /* 0x30 */
        int second[MC2_FILES]; /* 0x44 (US 0x48) */
        int free_true;        /* 0x58 (US 0x60) */
        unsigned int dw2_work32;   /* 0x5c (US 0x64): the PS2 object's work pointer, unused on x86-64 */
        int msg_prev;         /* 0x60  message shown in window 1 */
        int message;          /* 0x64  message requested for window 1 (26 = none) */
        int msg_text;         /* 0x68  KPuts handle of window 1 (MC2_TEXT_NONE = none) */
        int msg_prev2;        /* 0x6c */
        int message2;         /* 0x70 */
        int msg_text2;        /* 0x74 */
        int language;         /* 0x78 (US 0x80) */
        int moji_size;        /* 0x7c (US 0x84) */
#if DW2_REGION >= DW2_REGION_US
        int moji_pitch;       /* US 0x88  second KWindowMojiSize argument */
#endif
        int win_x;            /* 0x80 (US 0x8c) */
        int win_y;            /* 0x84 */
        int win_w;            /* 0x88 */
        int win_h;            /* 0x8c */
        int inputx;           /* 0x90 */
        int inputy;           /* 0x94 (US 0xa0) */
#if DW2_REGION >= DW2_REGION_US
        int us_extra[2];      /* US 0xa4, 0xa8  cleared by Mc2InitData */
#endif
    };
    struct { unsigned char dw2_at_b0[0xb0]; void *work; };
} MC2DATA;
#else
typedef volatile struct {
    int state;            /* 0x00 */
    int pending;          /* 0x04 */
    int retries;          /* 0x08 */
    int command;          /* 0x0c */
    int result;           /* 0x10 */
    int port;             /* 0x14 */
    int slot;             /* 0x18 */
    int type;             /* 0x1c  async: mceGetInfoApdx */
    int free;             /* 0x20  async: mceGetInfoApdx */
    int formatted;        /* 0x24  async: mceGetInfoApdx */
    int handle;           /* 0x28 */
    int add_directory;    /* 0x2c */
    int first[MC2_FILES];  /* 0x30 */
    int second[MC2_FILES]; /* 0x44 (US 0x48) */
    int free_true;        /* 0x58 (US 0x60) */
    void *work;           /* 0x5c (US 0x64) */
    int msg_prev;         /* 0x60  message shown in window 1 */
    int message;          /* 0x64  message requested for window 1 (26 = none) */
    int msg_text;         /* 0x68  KPuts handle of window 1 (MC2_TEXT_NONE = none) */
    int msg_prev2;        /* 0x6c */
    int message2;         /* 0x70 */
    int msg_text2;        /* 0x74 */
    int language;         /* 0x78 (US 0x80) */
    int moji_size;        /* 0x7c (US 0x84) */
#if DW2_REGION >= DW2_REGION_US
    int moji_pitch;       /* US 0x88  second KWindowMojiSize argument */
#endif
    int win_x;            /* 0x80 (US 0x8c) */
    int win_y;            /* 0x84 */
    int win_w;            /* 0x88 */
    int win_h;            /* 0x8c */
    int inputx;           /* 0x90 */
    int inputy;           /* 0x94 (US 0xa0) */
#if DW2_REGION >= DW2_REGION_US
    int us_extra[2];      /* US 0xa4, 0xa8  cleared by Mc2InitData */
#endif
} MC2DATA;
#endif

extern MC2DATA Mc2Data;

/* Sony libmc */
extern int sceMcInit(void);
extern int sceMcEnd(void);
extern int sceMcOpen(int port, int slot, const char *name, int mode);
extern int sceMcClose(int fd);
extern int sceMcSeek(int fd, int offset, int mode);
extern int sceMcRead(int fd, void *buf, int size);
extern int sceMcWrite(int fd, const void *buf, int size);
extern int sceMcSync(int mode, int *cmd, int *result);
extern int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
extern int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, void *table);
extern int sceMcChdir(int port, int slot, const char *newDir, char *currentDir);
extern int sceMcMkdir(int port, int slot, const char *name);
extern int sceMcFormat(int port, int slot);
extern int sceMcDelete(int port, int slot, const char *name);

/* libc / other files */
extern void free(void *ptr);
extern void *memalign(unsigned int align, unsigned int size);
/* 8096-byte game save image (musou_loadp); flags at 0x1e94. */
typedef struct {
    unsigned char header[0x1e94];
    unsigned int flags;
    unsigned char tail[8096 - 0x1e98];
} MUSOU_SAVE;
extern MUSOU_SAVE *musou_loadp;
extern char *filename;
extern char *iconname;
extern char *sysname;
extern char *iconname_cr;
extern int lkpos[4][2];
extern void *sec_read(int pos, int size);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void *dst, const void *src, __SIZE_TYPE__ n);
#else
extern void *memcpy(void *dst, const void *src, unsigned int n);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *dst, int c, __SIZE_TYPE__ n);
#else
extern void *memset(void *dst, int c, unsigned int n);
#endif
extern char *strcpy(char *dst, const char *src);
extern int sprintf(char *buf, const char *fmt, ...);

/* sceMcGetDir table entries (mc_file) and the save file names checked against it */
typedef struct {
    unsigned char prefix[16];
    int size;
    unsigned char pad[12];
    char name[32];
} MC_FILE;
extern MC_FILE mc_file[MC2_FILES];
extern char *fchkname[MC2_FILES];

/* icon.sys image */
typedef unsigned long long MC_Q;
typedef struct { MC_Q v[8]; } MC_BG;
typedef struct { MC_Q v[6]; } MC_LIGHT;
typedef struct { MC_Q v[2]; } MC_AMBIENT;
typedef struct {
    char head[4];
    unsigned short reserved, line;
    unsigned int reserve, transparent;
    MC_BG bgcolor;
    MC_LIGHT lightdir, lightcol;
    MC_AMBIENT ambient;
    char title[68], view[64], copy[64], remove[64];
    char tail[512];
} MC_ICONSYS;
extern MC_ICONSYS icon_sys;

extern void InpYNClose(void);
extern const char *mcmsg[2][26];
extern void KPutsFade(int handle, int mode, int frames);
extern void KPutsPlAnimeSet(unsigned int handle, int anime, int frames);
extern void KPutsStandard(void);
extern void KWindowSize(int w, int h);
extern void KWindowPos(int x, int y);
extern void KWindowSetCentering(int on);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int size, int pitch);
#else
extern void KWindowMojiSize(int size);
#endif
extern int KPuts(const char *text);
extern MUSOU_SAVE gstatus;
extern int (*mmc_func00[MC2_STATE_END / 3])(int);
extern void MusouMCardGameStartInit(void);
extern int MusouMCardGameStartKakunin(void);
extern void MusouLoadPLoad(int mode);
extern void OptionDataPreparation(void);

/* this file */
extern int Mc2Format(int phase);
extern int Mc2Open(int phase, const char *path, int mode);
extern int Mc2Close(int phase);
extern int Mc2Seek(int phase, int offset, int mode);
extern int Mc2ExtGameLoadOpen(int phase);
extern int Mc2ExtGameLoadRead(int phase);
extern int Mc2ExtGameLoadClose(int phase);
extern int MMcOpenSub(int which);
extern int Mc2GetInfo(int phase);
extern int MMcCardChkSub(int kind, int result);
extern int CalcMcSize(void);
extern void MusouLoadPMake(int mode);
extern int wait_vsync(void);
extern void KPutsClear(void);
extern void KWindowFCol(int col);
extern void KPutsVifTrans(void);
extern void KPutsCaution(int handle, int on);
extern int InpYNRet(void);
extern void InpYnReset(void);
extern void InpYN2Wait(const char *text, int x, int y, int mode);
extern void InpYNVifTrans(int frame);
extern int Mc2GetMcType(void);
extern int Mc2GetMcFreeTrue(void);
extern int Mc2Sync(void);
extern int Mc2GetMcResult(void);
extern void MusouMCardKPuts(void);
#if DW2_REGION >= DW2_REGION_US
extern int LocalMcGetInfo(void);
#endif

/* Non-blocking sceMcSync bookkeeping, as inlined by the Mc2* wrappers (Mc2Sync body). */
static __inline__ int SyncMemoryCard(void)
{
    int result = sceMcSync(1, &Mc2Data.command, &Mc2Data.result);
    if (!Mc2Data.pending) {
        if (result == 1) {
            Mc2Data.pending = result;
        }
    }
    return result;
}

/* Memory-card result of the last operation, as inlined throughout memcard.c. */
static __inline__ int GetMemoryCardResult(MC2DATA *card)
{
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        return -11;
    case 0:
    case 2:
        return card->result;
    }
    return Mc2Data.result;
}

/* Mc2GetMcResult body, inlined. */
static __inline__ int McResult(void)
{
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        return -11;
    case 0:
    case 2:
        return Mc2Data.result;
    }
    return Mc2Data.result;
}

/* Result helpers in assignment form, as expanded in the open/close wrappers. */
static __inline__ int PlainResult(void)
{
    int result;
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        result = -11;
        break;
    case 0:
    case 2:
        result = Mc2Data.result;
        break;
    default:
        result = Mc2Data.result;
        break;
    }
    return result;
}

static __inline__ int CardResult(MC2DATA *card)
{
    int result;
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        result = -11;
        break;
    case 0:
    case 2:
        result = card->result;
        break;
    default:
        result = Mc2Data.result;
        break;
    }
    return result;
}

/* Result helper with the default label shared by cases 0 and 2 (handle stores in the open wrappers). */
static __inline__ int HandleResult(void)
{
    int result;
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        result = -11;
        break;
    case 0:
    case 2:
    default:
        result = Mc2Data.result;
        break;
    }
    return result;
}

#endif
