#include "020_stage.h"
extern StageQuad Brief_stgenv[];

void renew_zbuffer_mini(void *pk)
{
    StageQword *tag = sceVif1PkReserve(pk, 4);

    tag->q = 0;
    tag->w[0] = 0x30000006;
    tag->w[1] = (unsigned int)Brief_stgenv;
}
