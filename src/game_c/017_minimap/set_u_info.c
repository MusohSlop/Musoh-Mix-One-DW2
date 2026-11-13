#include "017_minimap.h"

/* unit_group as seen from minimap.c: 144 groups of 9 units (0x250 bytes each). */
typedef struct MiniGroupUnit {unsigned char pad[28];unsigned char dead;unsigned char pad2[563];} MiniGroupUnit;
typedef struct MiniGroup {MiniGroupUnit unit[9];short pad;short status;unsigned char pad2[12];} MiniGroup;
extern MiniGroup *unit_group;

void set_u_info(void)
{
    int count = 0;
    int g, u, i;
    MiniGroupUnit *unit;

    for (g = 0; g < 144; g++) {
        if (unit_group[g].status != 255) {
            for (u = 0; u < 9; u++) {
                unit = &unit_group[g].unit[u];
                if (!unit->dead) {
                    if (count >= 324)
                        return;
                    unit_buff[count].unit = (MiniUnit *)unit;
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
