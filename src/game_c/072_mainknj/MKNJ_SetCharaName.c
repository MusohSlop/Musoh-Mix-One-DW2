#include "069_setprim.h"

typedef struct MknjTex {
    unsigned char flag, width;
    unsigned short code;
} MknjTex;

extern MknjTex MKNJ_Tex[256];
extern GsprmTexInfo MKNJ_NameTexInfo;
extern int MKNJ_NameColor[3][4][4];
extern u_long64 *gulTexData, *gulClutData;
extern void GSPRM_InitGourTexPacket(GsprmGourTexPacket *, u_long64,
                                   GsprmTexInfo *, int, int (*)[4]);

#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long64)(tbp) | ((u_long64)(tbw) << 14) | \
     ((u_long64)(psm) << 20) | ((u_long64)(tw) << 26) | \
     ((u_long64)(th) << 30) | ((u_long64)(tcc) << 34) | \
     ((u_long64)(tfx) << 35) | ((u_long64)(cbp) << 37) | \
     ((u_long64)(cpsm) << 51) | ((u_long64)(csm) << 55) | \
     ((u_long64)(csa) << 56) | ((u_long64)(cld) << 61))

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
                            &MKNJ_NameTexInfo, z, MKNJ_NameColor[color]);
}
