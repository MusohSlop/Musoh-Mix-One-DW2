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
    int first[5];         /* 0x30 */
    int second[5];        /* 0x44 */
    int free_true;        /* 0x58 */
    void *work;           /* 0x5c */
    int msg_prev;         /* 0x60  message shown in window 1 */
    int message;          /* 0x64  message requested for window 1 (26 = none) */
    int msg_text;         /* 0x68  KPuts handle of window 1 (256 = none) */
    int msg_prev2;        /* 0x6c */
    int message2;         /* 0x70 */
    int msg_text2;        /* 0x74 */
    int language;         /* 0x78 */
    int moji_size;        /* 0x7c */
    int win_x;            /* 0x80 */
    int win_y;            /* 0x84 */
    int win_w;            /* 0x88 */
    int win_h;            /* 0x8c */
    int inputx;           /* 0x90 */
    int inputy;           /* 0x94 */
} MC2DATA;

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
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void *memset(void *dst, int c, unsigned int n);
extern char *strcpy(char *dst, const char *src);
extern int sprintf(char *buf, const char *fmt, ...);

/* sceMcGetDir table entries (mc_file) and the save file names checked against it */
typedef struct {
    unsigned char prefix[16];
    int size;
    unsigned char pad[12];
    char name[32];
} MC_FILE;
extern MC_FILE mc_file[5];
extern char *fchkname[5];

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
extern void KWindowMojiSize(int size);
extern int KPuts(const char *text);
extern MUSOU_SAVE gstatus;
extern int (*mmc_func00[27])(int);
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
