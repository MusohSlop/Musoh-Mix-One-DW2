/* charsel.c (054_charsel.c): stage/character select screens. Shared declarations. */
#ifndef DW2_054_CHARSEL_H
#define DW2_054_CHARSEL_H

/* gResV_div: volatile per route B (tools/volatile_test.py, 13 exact units; docs/PROCESS.md). */
extern volatile int gResV_div;

typedef struct SsBuffer {
    char pad[11896];
    int current;
} SsBuffer;

extern SsBuffer *ssel_buff;
extern short ss_init_data[];
extern short stage_point_data[][2];
extern void g_ivector_ADD_gScreen(int *vector);

#endif
