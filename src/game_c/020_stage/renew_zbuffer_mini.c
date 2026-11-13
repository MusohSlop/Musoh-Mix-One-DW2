#include "020_stage.h"
extern StageQuad Brief_stgenv[];

typedef union StageDmaTag {
    StageQuad q;
    unsigned int w[4];
} StageDmaTag;

void renew_zbuffer_mini(void *pk)
{
    StageDmaTag *tag = sceVif1PkReserve(pk, 4);

    tag->q = 0;
    tag->w[0] = 0x30000006;
    tag->w[1] = (unsigned int)Brief_stgenv;
}
