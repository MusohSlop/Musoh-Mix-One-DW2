#include "ee_macros.h"
#include "079_crystal.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
extern void CRYSTAL_RecordCube(void *pk, void *face);
#endif

void CRYSTAL_Draw(void)
{
    CrystalMatrix work;
    int i, j;
    CrystalManager *crystal;
    CrystalVector *position, *rotation;

    for (i = 0; i < 3; i++) {
        crystal = &CrystalManage[i];
        if (!crystal->active) continue;
        position = &crystal->position;
        rotation = &crystal->rotation;
        SetView();
        ee_unit_matrix(&CrystalLocalRotMatrix);
        sceVu0TransMatrix(&work, &CrystalLocalRotMatrix, position);
        sceVu0MulMatrix(&CrystalLocalScrMatrixNoRot, &GsWSMATRIX, &work);
        ee_unit_matrix(&CrystalLocalRotMatrix);
        ee_vu0_rot_matrix_z(&CrystalLocalRotMatrix, &CrystalLocalRotMatrix, rotation->v[2]);
        ee_vu0_rot_matrix_x(&CrystalLocalRotMatrix, &CrystalLocalRotMatrix, rotation->v[0]);
        ee_vu0_rot_matrix_y(&CrystalLocalRotMatrix, &CrystalLocalRotMatrix, rotation->v[1]);
        sceVu0TransMatrix(&work, &CrystalLocalRotMatrix, position);
        sceVu0MulMatrix(&CrystalLocalScrMatrixReal, &GsWSMATRIX, &work);
        CRYSTAL_SetPlatePacket(i);
        CRYSTAL_MakeCubePacket(giDispFrame, i);
        CRYSTAL_ZSort(i);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        for (j = 0; j < 6; j++) {   /* (the plate: two sprites; a face: CRYSTAL_RecordCube) */
            if (j == CrystalSortPlate[i]) {
                d2_open(&CrystalPlatePkt[CRYSTAL_ACTIVE_BUFFER][i], 27);
                d2s_sprite(&CrystalPlatePkt[CRYSTAL_ACTIVE_BUFFER][i].sprites[0]);
                d2s_sprite(&CrystalPlatePkt[CRYSTAL_ACTIVE_BUFFER][i].sprites[1]);
                d2_close(gVif1Packet + CRYSTAL_ACTIVE_BUFFER * 32);
            }
            CRYSTAL_RecordCube(gVif1Packet + CRYSTAL_ACTIVE_BUFFER * 32,
                               &CrystalCubePkt[CRYSTAL_ACTIVE_BUFFER][i][CrystalSortTable[i][j]]);
        }
#else
        for (j = 0; j < 6; j++) {
            if (j == CrystalSortPlate[i])
                sceVif1PkRef(gVif1Packet + CRYSTAL_ACTIVE_BUFFER * 32,
                             &CrystalPlatePkt[CRYSTAL_ACTIVE_BUFFER][i], 27, 0, 0, 0);
            sceVif1PkRef(gVif1Packet + CRYSTAL_ACTIVE_BUFFER * 32,
                         &CrystalCubePkt[CRYSTAL_ACTIVE_BUFFER][i][CrystalSortTable[i][j]], 27, 0, 0, 0);
        }
#endif
    }
}
