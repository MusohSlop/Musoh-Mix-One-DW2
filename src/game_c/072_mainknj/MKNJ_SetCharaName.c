#include "069_setprim.h"

typedef struct MknjTex {
    unsigned char flag, width;
    unsigned short code;
} MknjTex;

extern MknjTex MKNJ_Tex[256];
extern GsprmTexInfo MKNJ_NameTexInfo;
extern int MKNJ_NameColor[3][4][4];
typedef struct {
    u_long64 address;
    int width, height, format;
    int reserved[3];
} TextureBuffer;

typedef struct {
    u_long64 address;
    u_long64 reserved[3];
} PaletteBuffer;

extern TextureBuffer *gulTexData;
extern PaletteBuffer *gulClutData;
extern void GSPRM_InitGourTexPacket(GsprmGourTexPacket *, u_long64,
                                   GsprmTexInfo *, int, int (*)[4]);

#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long64)(tbp) | ((u_long64)(tbw) << 14) | \
     ((u_long64)(psm) << 20) | ((u_long64)(tw) << 26) | \
     ((u_long64)(th) << 30) | ((u_long64)(tcc) << 34) | \
     ((u_long64)(tfx) << 35) | ((u_long64)(cbp) << 37) | \
     ((u_long64)(cpsm) << 51) | ((u_long64)(csm) << 55) | \
     ((u_long64)(csa) << 56) | ((u_long64)(cld) << 61))

enum {
    NAME_ATLAS_BUFFER = 2,
    NAME_ATLAS_PALETTE = 295,
    NAME_ATLAS_COLUMNS = 42,
    NAME_CELL_SIZE = 24
};

void MKNJ_SetCharaName(void *packet, int index, int color, int x, int y, int z, int size)
{
    const MknjTex *tex = &MKNJ_Tex[index];
    unsigned int code;

    MKNJ_NameTexInfo.x = x;
    MKNJ_NameTexInfo.y = y;
    MKNJ_NameTexInfo.h = size;
    MKNJ_NameTexInfo.w = tex->width * size;
    code = tex->code;
    MKNJ_NameTexInfo.u = code % NAME_ATLAS_COLUMNS * NAME_CELL_SIZE;
    MKNJ_NameTexInfo.v = code / NAME_ATLAS_COLUMNS * NAME_CELL_SIZE;
    GSPRM_InitGourTexPacket(packet,
                            SCE_GS_SET_TEX0(gulTexData[NAME_ATLAS_BUFFER].address >> 6,
                                            16, 20, 10, 10, 1, 0,
                                            gulClutData[NAME_ATLAS_PALETTE].address >> 6,
                                            2, 0, 0, 4),
                            &MKNJ_NameTexInfo, z, MKNJ_NameColor[color]);
}
