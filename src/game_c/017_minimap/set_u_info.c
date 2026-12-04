#include "017_minimap.h"

/* In the battle unit array, each minimap view starts a 0x250-byte record. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the battle unit's pointers and 64-bit alignments, as every view of it has them (m64_views.py) */
#define DW2_A16 __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)))
typedef struct MiniGroupUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    MiniUnit unit;
    unsigned char tail[0x70 - sizeof(MiniUnit)];
    void *dw2_p70, *dw2_p74, *dw2_p78, *dw2_p7c, *dw2_p80, *dw2_p84, *dw2_p88;
    unsigned char dw2_tail_8c[4];
    char dw2_a90[0] DW2_A16;
    unsigned char dw2_tail_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_tail_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_90_120[128];
    char dw2_a1a0[0] DW2_A16;
    unsigned char dw2_tail_1a0[0x5c];
    void *dw2_p1fc;
    unsigned char dw2_tail_200[0x1c];
    void *dw2_p21c;
    unsigned char dw2_tail_220[0x30];
} MiniGroupUnit;

typedef struct MiniGroup { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    MiniGroupUnit units[9];
    unsigned char side, leader;
    short index;
    unsigned char tail[8];
    void *dw2_p14dc;
} MiniGroup;
#else
typedef struct MiniGroupUnit {
    MiniUnit unit;
    unsigned char tail[0x250 - sizeof(MiniUnit)];
} MiniGroupUnit;

typedef struct MiniGroup {
    MiniGroupUnit units[9];
    unsigned char side, leader;
    short index;
    unsigned char tail[12];
} MiniGroup;
#endif

extern MiniGroup *unit_group;

void set_u_info(void)
{
    int count = 0;
    int g, u, i;
    MiniUnit *unit;
    UnitBuff *buff;

    for (g = 0; g < 144; g++) {
        if (unit_group[g].index != 255) {
            for (u = 0; u < 9; u++) {
                /* FAKEMATCH: group address as integer offset + base: expands the add as (plus off base),
                   so the inner-loop giv init is addu a0,t1,t3 (offset first) as in the original. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                unit = &((MiniGroup *)(g * sizeof(MiniGroup) + (__INTPTR_TYPE__)unit_group))->units[u].unit;
#else
                unit = &((MiniGroup *)(g * sizeof(MiniGroup) + (int)unit_group))->units[u].unit;
#endif
                if (!unit->dead) {
                    if (count >= 324)
                        return;
                    unit_buff[count].unit = unit;
                    count++;
                }
            }
        }
    }
    for (i = count; i < 324; i++) {
        buff = &unit_buff[i];
        buff->unit = 0;
    }
    /* FAKEMATCH: dead use of buff after the loop (flow deletes it). It makes buff's last use
       fall outside the loop, so loop.c does not mark the &unit_buff[i] giv maybe_dead and
       eliminates the i biv with it (slt against unit_buff+0x10740), as in the original. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    count = (int)(__INTPTR_TYPE__)buff;   /* (the dead use as above; no pointer kept) */
#else
    count = (int)buff;
#endif
}
