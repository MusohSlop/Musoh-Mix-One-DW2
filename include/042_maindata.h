/* maindata.c (042_maindata.c): battle-wide army/morale bookkeeping. Layout from the original accesses. */
#ifndef DW2_042_MAINDATA_H
#define DW2_042_MAINDATA_H
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"                /* DW2_MAIN_UNIT: maindata's word at 0x3e30 */
#endif

typedef struct GroupData {
    unsigned char pad0[0xa];
    unsigned char name;             /* 0x0a */
    unsigned char padb[5];
    unsigned char side;             /* 0x10 */
    unsigned char pad11[2];
    unsigned char appear;           /* 0x13 */
} GroupData;

typedef struct GroupInfo {
    float x, z;                     /* 0x00 */
    unsigned char pad8[0x16];
    unsigned char rank, force;      /* 0x1e */
    unsigned char pad20[6];
    unsigned char level;            /* 0x26 */
    unsigned char pad27[5];
    short power;                    /* 0x2c */
    unsigned char pad2e[3];
    unsigned char type;             /* 0x31 */
    unsigned char pad32[7];
    unsigned char dead;             /* 0x39 */
    unsigned char army;             /* 0x3a */
    unsigned char pad3b[0x11];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GroupData) data;                /* 0x4c */
#else
    GroupData *data;                /* 0x4c */
#endif
} GroupInfo;
extern GroupInfo group_info[2][255];

typedef struct Army {
    short soldier[200];             /* 0x000 */
    unsigned char state[200];       /* 0x190 */
    int leader;                     /* 0x258 */
    int w25c;                       /* 0x25c */
    int appeared;                   /* 0x260 */
    int deadtime;                   /* 0x264 */
    int w268;                       /* 0x268 */
    int w26c;                       /* 0x26c */
    short morale;                   /* 0x270 */
    unsigned char inactive;         /* 0x272 */
    unsigned char kind;             /* 0x273 */
    int contact;                    /* 0x274 */
    int engaged;                    /* 0x278 */
    int w27c;                       /* 0x27c */
    int w280;                       /* 0x280 */
    unsigned short bonus;           /* 0x284 */
    unsigned char pad286[10];
} Army;

typedef struct { unsigned long long q[4]; } Block32;

typedef struct MainData {
    Army army[2][12];               /* 0x0000 */
    int rate[19];                   /* 0x3d80 */
    int w3dcc, w3dd0;               /* 0x3dcc */
    int w3dd4, w3dd8, w3ddc;        /* 0x3dd4 */
    int w3de0, w3de4, w3de8;        /* 0x3de0 */
    int w3dec, w3df0, w3df4, w3df8; /* 0x3dec */
    int w3dfc, w3e00, w3e04, w3e08; /* 0x3dfc */
    int w3e0c;                      /* 0x3e0c */
    Block32 extra;                  /* 0x3e10 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int dw2_player_off, w3e34;      /* 0x3e30: the player's unit, its offset from unit_group (DW2_MAIN_UNIT) */
#else
    int w3e30, w3e34;               /* 0x3e30 */
#endif
    unsigned char leader;           /* 0x3e38 */
    unsigned char pad3e39;
    unsigned short isolation_timer; /* 0x3e3a */
    int w3e3c;                      /* 0x3e3c */
    int total[2];                   /* 0x3e40 */
    unsigned char pad3e48[0x18];
    unsigned char alive[2];         /* 0x3e60 */
    unsigned char rivals[2];        /* 0x3e62 */
    int time;                       /* 0x3e64 */
    int w3e68, w3e6c;               /* 0x3e68 */
    unsigned char pad3e70[0x20];
    unsigned char map;              /* 0x3e90 */
    unsigned char scenario;         /* 0x3e91 */
    unsigned char level;            /* 0x3e92 */
    unsigned char b3e93;            /* 0x3e93 */
    int stage;                      /* 0x3e94 */
    int swap;                       /* 0x3e98 */
} MainData;
extern MainData maindata;

/* scenario_data[scenario] (0x110 bytes): per side (0x18) army morale table at +0x52. */
extern struct {
    unsigned char pad0[0x52];
    unsigned short morale[2][12];
    unsigned char pad[0x110 - 0x52 - 48];
} scenario_data[];

extern void set_situation_data(int id, int kind, int timer, float x, float z);
extern int rand(void);




/* gstatus: persistent game status (save data). */
typedef struct StageRecord {
    short kills;                    /* 0x00 */
    unsigned char level, b3;        /* 0x02 */
    int score;                      /* 0x04 */
    int w8;                         /* 0x08 */
    int wc;                         /* 0x0c */
    Block32 extra;                  /* 0x10 */
} StageRecord;

typedef struct GameStatus {
    unsigned char pad0[0x15f0];
    unsigned char map;              /* 0x15f0 */
    unsigned char count;            /* 0x15f1 */
    unsigned char player;           /* 0x15f2 */
    unsigned char pad15f3;
    int w15f4;                      /* 0x15f4 */
    int score[5];                   /* 0x15f8 */
    int time[24];                   /* 0x160c */
    struct { int w0; unsigned char pad[0x4c]; } kill[1]; /* 0x166c, stride 0x50 */
    unsigned char pad16bc[0x17b0 - 0x166c - 0x50];
    StageRecord record[16];         /* 0x17b0 */
} GameStatus;
extern GameStatus gstatus;

#endif
