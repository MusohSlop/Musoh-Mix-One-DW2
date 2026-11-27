#include "ee_macros.h"
#include "058_mobcon.h"

int SetFallenMobj(Mobj *object)
{
    MobjVector normal;
    MobjVector step;
    MobjVector probe;
    Cobj *cobj = object->cobj;
    Gobj *gobj = cobj->gobj;
    float height;
    int stop = 0;
    int table;

    height = get_height2(cobj->u.pos, normal, 0, 1);
    if (cobj->kind == 6) {
        sceVu0ScaleVector(step, object->vel, 2.0f);
        ee_vadd_xyzw(probe, cobj->u.pos, step);
        if (CheckInCobj(probe) && probe[1] > -1600.0f)
            stop = 1;
    }
    if (!stop && cobj->u.pos[1] + object->vel[1] + 40.0f < height) {
        object->vel[1] += 0.535529125;
        gobj->rot[0] += -object->vel[2] * MOBCON_HZ(0.10471975058317184f, 0.12566371262073517f) * 0.05;
        gobj->rot[2] += object->vel[0] * MOBCON_HZ(0.10471975058317184f, 0.12566371262073517f) * 0.05;
        ClampVectorRot(gobj->rot);
        ee_vadd_xyzw(gobj->pos, gobj->pos, object->vel);
        ee_vadd_xyzw(cobj->u.pos, cobj->u.pos, object->vel);
        ee_vadd_xyzw(gobj->min, gobj->min, object->vel);
        ee_vadd_xyzw(gobj->max, gobj->max, object->vel);
        ResetGobjAndCobj(gobj, cobj, 1);
        return 1;
    }
    effect_smoke(gobj->pos, 166, 153, 134, 160, 80.0f);
    object->phase = 0;
    object->timer = (rand() % 6) * MOBCON_HZ(60, 50) + MOBCON_HZ(180, 150);
    object->vel[0] = 0.0f;
    object->vel[1] = 0.0f;
    object->vel[2] = 0.0f;
    gobj->attr = (gobj->attr | 0x20000) & ~0x40000;
    table = GetFreeFragRockTable();
    if (table != -1) {
        InitFragment(pFragRockHead, 5, fragRockAc, fragRockRot, fragRockNum / 5, table);
        SetFragment(pFragRockHead, 5, gobj->pos, fragRockOffset, fragRockNum / 5, table);
    }
    gobj->pos[3] = 1.0f;
    if (checkFreeSeId())
        msSeOn3DEnv(20, gobj->pos);
    ee_copy16(gobj->pos, object->pos);
    ee_copy16(gobj->min, object->min);
    ee_copy16(gobj->max, object->max);
    ee_copy16(cobj->u.pos, object->pos);
    if (!(int)((eventTable >> (object->index & 31)) & 1))
        return 0;
    if (cobj->kind == 6) {
        object->landed = 0;
        return 1;
    }
    object->landed = 1;
    return 1;
}
