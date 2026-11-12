/* 050_memcard.c (/home/asuzuki/act3/sc/memcard.c) shared declarations.
 *
 * Mc2Data (0x371328, 152 bytes, .data).  Only type/free/formatted are volatile:
 * Mc2GetInfo passes &Mc2Data.type/free/formatted to sceMcGetInfo, which stores the
 * pointers and registers mceGetInfoApdx (0x304388) as the SIF RPC end function; it is
 * run from the SIF DMA interrupt (_sceSifCmdIntrHdlr -> _request_end) and stores all
 * three fields.  See wave/mc2data_volatile_audit.md.  Every other field is written
 * only synchronously (sceMcSync writes command/result inside the call).
 */
#ifndef MEMCARD_050_H
#define MEMCARD_050_H

typedef struct {
    int state;            /* 0x00 */
    int pending;          /* 0x04 */
    int retries;          /* 0x08 */
    int command;          /* 0x0c */
    int result;           /* 0x10 */
    int port;             /* 0x14 */
    int slot;             /* 0x18 */
    volatile int type;    /* 0x1c  async: mceGetInfoApdx */
    volatile int free;    /* 0x20  async: mceGetInfoApdx */
    volatile int formatted; /* 0x24 async: mceGetInfoApdx */
    int handle;           /* 0x28 */
    int add_directory;    /* 0x2c */
    int first[5];         /* 0x30 */
    int second[5];        /* 0x44 */
    int free_true;        /* 0x58 */
    void *work;           /* 0x5c */
    int message_count;    /* 0x60 */
    int message;          /* 0x64 */
    int first_slot;       /* 0x68 */
    int field6c;          /* 0x6c */
    int field70;          /* 0x70 */
    int second_slot;      /* 0x74 */
    int language;         /* 0x78 */
    int x;                /* 0x7c */
    int y;                /* 0x80 */
    int width;            /* 0x84 */
    int height;           /* 0x88 */
    int margin;           /* 0x8c */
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
extern void *musou_loadp;
extern void InpYNClose(void);

/* this file */
extern int Mc2Format(int phase);
extern int Mc2Open(int phase, const char *path, int mode);
extern int Mc2Close(int phase);
extern int Mc2Seek(int phase, int offset, int mode);
extern int Mc2ExtGameLoadOpen(int phase);
extern int Mc2ExtGameLoadRead(int phase);
extern int Mc2ExtGameLoadClose(int phase);
extern int MMcOpenSub(int which);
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

#endif
