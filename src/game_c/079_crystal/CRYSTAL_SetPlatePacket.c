#include "frame_parity.h"
#include "ee_macros.h"
#include "region.h"
#include "247_libvu0.h"
#include "069_setprim.h"

typedef struct PlateSprite {
    GsprmSprtPacket registers;
    u_long64 padding;
} PlateSprite;

typedef struct PlatePacket {
    u_long64 vif[2];
    PlateSprite sprite[2];
} PlatePacket;

typedef struct CrystalManager {
    int active, mode;
    char rest[56];
} CrystalManager;

extern sceVu0FVECTOR CrystalPlateVert[2];
extern sceVu0FMATRIX CrystalLocalScrMatrixNoRot;
extern int CrystalPlateZ[3];
extern PlatePacket CrystalPlatePkt[2][3];
extern CrystalManager CrystalManage[3];
extern u_long64 TitleModeTex0, TitleContTex0;
#if DW2_REGION >= DW2_REGION_US
extern u_long64 TitleCont2Tex0;
#endif


static inline void Coordinates(GsprmSprtPacket *packet, int v[2][4])
{
    packet->xyz0.x = v[0][0];
    packet->xyz0.y = v[0][1];
    packet->xyz0.z = v[0][2];
    packet->xyz1.x = v[1][0];
    packet->xyz1.y = v[1][1];
    packet->xyz1.z = v[1][2];
}

void CRYSTAL_SetPlatePacket(int index)
{
    sceVu0FVECTOR transformed[2];
    sceVu0IVECTOR screen[2];
    float *dst = transformed[0];
    float *src = CrystalPlateVert[0];
    int *out = screen[0];
    int i, mode, row;
    GsprmSprtPacket *sprite;
    PlatePacket *packet;

    for (i = 1; i >= 0; i--, out += 4, dst += 4) {
        sceVu0ApplyMatrix(dst, CrystalLocalScrMatrixNoRot, src);
        src += 4;
        sceVu0ScaleVector(dst, dst, 1.0f / dst[3]);
        sceVu0FTOI4Vector(out, dst);
    }
    screen[0][2] >>= 4;
    screen[1][2] >>= 4;
    CrystalPlateZ[index] = (screen[0][2] + screen[1][2]) / 2;
    packet = &CrystalPlatePkt[*(unsigned *)DW2_FRAME_PARITY_ADDR][index];
    sprite = &packet->sprite[0].registers;
    Coordinates(sprite, screen);
    sprite = &packet->sprite[1].registers;
    Coordinates(sprite, screen);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    mode = ((CrystalManager *)(index * sizeof(CrystalManager) + (__UINTPTR_TYPE__)CrystalManage))->mode;
#else
    mode = ((CrystalManager *)(index * sizeof(CrystalManager) + (unsigned int)CrystalManage))->mode;
#endif
    if (mode < 3) {
        sprite->tex0 = TitleModeTex0;
        row = mode * 48;
#if DW2_REGION >= DW2_REGION_US
    } else if (mode < 5) {
        sprite->tex0 = TitleContTex0;
        row = (mode - 3) * 48;
    } else {
        sprite->tex0 = TitleCont2Tex0;
        row = (mode - 5) * 48;
    }
#else
    } else {
        sprite->tex0 = TitleContTex0;
        row = (mode - 3) * 48;
    }
#endif
    sprite->env.clamp.data = ((u_long64)row << 24) | 0x3fc00aULL | ((u_long64)(row + 47) << 34);
    sprite->uv0.v = row << 4;
    sprite->uv1.u = 0x1000;
    sprite->uv1.v = (row + 48) << 4;
    sprite->uv0.u = 0;
}
