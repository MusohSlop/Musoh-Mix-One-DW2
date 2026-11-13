#include "072_mainknj.h"

typedef struct MknjPad {
    unsigned char pad0[0x194];
    unsigned int trigger;           /* 0x194 */
} MknjPad;
extern struct { unsigned char pad0[0x24]; MknjPad *pad; } gPlayerData;
extern int MKNJ_NameDisp;

void MKNJ_MoveName(void)
{
    if (gPlayerData.pad->trigger & 0x200)
        MKNJ_NameDisp = !MKNJ_NameDisp;
}
