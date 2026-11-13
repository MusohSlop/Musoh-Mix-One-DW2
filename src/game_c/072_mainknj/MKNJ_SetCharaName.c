#include "072_mainknj.h"

void MKNJ_SetCharaName(void *packet, int index, int color, int x, int y, int z, int size)
{
    MknjTex *tex = &MKNJ_Tex[index];
    unsigned int code;

    MKNJ_NameTexInfo.x = x;
    MKNJ_NameTexInfo.y = y;
    MKNJ_NameTexInfo.h = size;
    MKNJ_NameTexInfo.w = tex->width * size;
    code = tex->code;
    MKNJ_NameTexInfo.u = code % 42 * 24;
    MKNJ_NameTexInfo.v = code / 42 * 24;
    GSPRM_InitGourTexPacket(packet,
                            SCE_GS_SET_TEX0(gulTexData[8] >> 6, 16, 20, 10, 10, 1, 0,
                                            gulClutData[1180] >> 6, 2, 0, 0, 4),
                            &MKNJ_NameTexInfo, z, &MKNJ_NameColor[color]);
}
