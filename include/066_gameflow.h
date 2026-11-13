#ifndef DW2_066_GAMEFLOW_H
#define DW2_066_GAMEFLOW_H
/* Shared declarations for /home/asuzuki/act3/sc/gameflow.c (TU 066). */

/* Fields of maindata used by this TU. */
typedef struct GameFlowMainData {
    unsigned char pad0[0x3e64];
    int engi_frames;            /* 0x3e64 */
    unsigned char pad3e68[8];
    int total_min;              /* 0x3e70 */
    int total_sec;              /* 0x3e74 */
    int total_csec;             /* 0x3e78 */
    int min;                    /* 0x3e7c */
    int sec;                    /* 0x3e80 */
    int csec;                   /* 0x3e84 */
} GameFlowMainData;
extern GameFlowMainData maindata;

#endif
