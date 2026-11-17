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

    for (g = 0; g < 144; g++) {
        if (unit_group[g].index != 255) {
            for (u = 0; u < 9; u++) {
                unit = &unit_group[g].units[u].unit;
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
        UnitBuff *buff = &unit_buff[i];
        buff->unit = 0;
    }
}
