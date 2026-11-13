#ifndef DW2_066_GAMEFLOW_H
#define DW2_066_GAMEFLOW_H
/* Shared declarations for /home/asuzuki/act3/sc/gameflow.c (TU 066). */

/* Fields of maindata used by this TU. */
typedef struct GameFlowMainData {
    unsigned char pad0[0x3de0];
    int score_add;              /* 0x3de0 */
    int score;                  /* 0x3de4 */
    unsigned char pad3de8[0x3e64 - 0x3de8];
    int engi_frames;            /* 0x3e64 */
    unsigned char pad3e68[8];
    int total_min;              /* 0x3e70 */
    int total_sec;              /* 0x3e74 */
    int total_csec;             /* 0x3e78 */
    int min;                    /* 0x3e7c */
    int sec;                    /* 0x3e80 */
    int csec;                   /* 0x3e84 */
    unsigned char pad3e88[8];
    unsigned char player;       /* 0x3e90 */
    unsigned char stage;        /* 0x3e91 */
    unsigned char difficulty;   /* 0x3e92 */
    unsigned char flag3e93;     /* 0x3e93 */
} GameFlowMainData;
extern GameFlowMainData maindata;

#endif
