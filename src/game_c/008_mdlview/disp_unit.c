#include "ee_macros.h"
#include "008_mdlview.h"
#include "disp_slots.h"   /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN on the PC) */

void disp_unit(void)
{
    MdlMatrix work;
    MdlUnit *unit;
    void *model, *tex;
    int i, j;

    InitDrawVU1();
    if (!(gGameMode & 6)) {
        if (*gPlayerData.player->state < 0)
            SetAimingTarget(gPlayerData.player->aim);
    }
    unit = gDData;
    for (i = 0; i < DISP_SLOTS; i++, unit++) {
        if (!unit->active)
            continue;
        if (!(gGameMode & 2) && !i && (*unit->motion->state & 0x80000000))
            continue;
        draw_model_vu1(unit);
        if (i >= DISP_UNITS)
            continue;
        if (unit->weapon->kind == 27 && unit->motion->motion >= 57 && unit->motion->motion < 61)
            continue;
        if (*unit->motion->state & 0x80000000) {
            if (unit->motion->motion == 68 || unit->motion->motion == 78)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                model = gModelWeapon + (__SIZEOF_POINTER__ == 8 ? 0x480 : 0x300);   /* PC: model 24 (0x30 a model on x86-64) */
#else
                model = gModelWeapon + 0x300;
#endif
            else
                model = 0;
            if (unit->weapon->type == 14)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                tex = gModelWeapon + (__SIZEOF_POINTER__ == 8 ? 0x2a0 : 0x1c0);   /* PC: model 14 */
#else
                tex = gModelWeapon + 0x1c0;
#endif
            else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                tex = gModelWeapon + (__SIZEOF_POINTER__ == 8 ? 0x2d0 : 0x1e0);   /* PC: model 15 */
#else
                tex = gModelWeapon + 0x1e0;
#endif
        } else {
            model = unit->side[0].model;
            tex = unit->side[1].model;
        }
        draw_weapon(model, tex);
    }
    unit = gDData;
    for (i = 0; i < DISP_UNITS; i++, unit++) {
        if (unit->active) {
            for (j = 0; j < 2; j++)
                DrawLocus(&unit->side[j]);
        }
    }
    if ((gGameMode & 0x12) == 2) {
        set_stage_draw_env(gVif1Packet + MDL_DBUF_ID * 32, 0);
        unit = gDData;
        for (i = 0; i < DISP_UNITS; i++, unit++) {
            if (!unit->active)
                continue;
            if (unit->side[0].event < 25)
                continue;
            if (unit->side[0].event >= 31)
                continue;
            ee_unit_matrix(work);
            ee_vu0_rot_matrix_y(work, work, 3.1415927410125732f);
            ee_vu0_rot_matrix_z(work, work, 1.5707963705062866f);
            sceVu0MulMatrix(work, *unit->frames->matrix[MDL_DBUF_ID], work);
            draw_event_flag(gVif1Packet + MDL_DBUF_ID * 32, work);
        }
    }
}
