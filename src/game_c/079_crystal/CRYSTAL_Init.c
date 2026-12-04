#include "ee_macros.h"
#include "079_crystal.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): mode is the title font's texture info (TITLE_Init passes &TitleFontTexInfo; GSPRM_InitSprtPacket) */
void CRYSTAL_Init(void *work, void *mode)
#else
void CRYSTAL_Init(void *work, int mode)
#endif
{
    CrystalVector interest, position;
    int i, j, k;
    CrystalPacket *packet;
    CrystalSprite *sprite;

    CrystalWorkBufferAddr = work;
    CRYSTAL_CalcNormals();
    setup_View();
    position.v[0] = 0; position.v[1] = 0; position.v[2] = -1000; position.v[3] = 1;
    interest.v[0] = 0; interest.v[1] = 0; interest.v[2] = 0; interest.v[3] = 1;
    SetCameraPos(&position);
    SetCameraInt(&interest);
    SetCameraVsAng(35.489341735839844f);
    SetView();
    ee_vsub_xyzw(&CrystalEyeDir, &interest, &position);
    sceVu0Normalize(&CrystalEyeDir, &CrystalEyeDir);
    CrystalReflectDir.v[0] = -1; CrystalReflectDir.v[1] = -1; CrystalReflectDir.v[2] = -1; CrystalReflectDir.v[3] = 0;
    sceVu0Normalize(&CrystalReflectDir, &CrystalReflectDir);
    for (i = 0; i < 3; i++) CrystalManage[i].active = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 6; k++) GSPRM_InitVif1Code(&CrystalCubePkt[i][j][k], 26);
            packet = &CrystalPlatePkt[i][j];
            GSPRM_InitVif1Code(packet, 26);
            sprite = &packet->sprites[0];
            GSPRM_InitSprtPacket(sprite, TitleBaseTex0, mode, 0);
            sprite->primitive = 0x8000000042ULL;
            sprite = &packet->sprites[1];
            GSPRM_InitSprtPacket(sprite, TitleModeTex0, mode, 0);
            sprite->primitive = 0x8000000048ULL;
        }
    }
}
