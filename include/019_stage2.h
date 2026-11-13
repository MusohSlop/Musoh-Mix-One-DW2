#ifndef DW2_019_STAGE2_H
#define DW2_019_STAGE2_H
/* Shared declarations for /home/asuzuki/act3/sc/stage2.c (TU 019). Names are reconstructions;
   offsets are evidenced by the original code. */

typedef struct {
    unsigned short flags;       /* 0x00 */
    char pad02[6];
    float **list;               /* 0x08: vertex pointer list */
    char pad0c[4];
    unsigned short count;       /* 0x10 */
    unsigned short last;        /* 0x12: vertices per entry - 1 */
    char pad14[8];
    float rot;                  /* 0x1c */
    float phase;                /* 0x20 */
    float speed;                /* 0x24 */
    float amp;                  /* 0x28 */
    float step;                 /* 0x2c */
    float base;                 /* 0x30 */
} VertexAnim;

extern int giFrameCnt;

#endif
