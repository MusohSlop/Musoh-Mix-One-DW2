#include "017_minimap.h"

/* In the battle unit array, each minimap view starts a 0x250-byte record. */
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
                unit = &((MiniGroup *)(g * sizeof(MiniGroup) + (int)unit_group))->units[u].unit;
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
    count = (int)buff;
}
