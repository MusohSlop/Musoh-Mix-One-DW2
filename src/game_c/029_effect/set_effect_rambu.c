#include "ee_macros.h"
#include "029_effect.h"

static __inline__ void emit_rambu_smoke(float *position)
{
    sceVu0FVECTOR velocity, point;
    float speed, angle;
    int i;
    for (i = 0; i < 64; i++) {
        speed = rand() * (1.0f / 2147483648.0f);
        speed *= EFFECT_HZ(18.0f, 21.6f);
        angle = rand() * 6.2831854820251465f * (1.0f / 2147483648.0f);
        velocity[0] = ee_vu0_cos(angle);
        velocity[1] = 0.0f;
        velocity[2] = ee_vu0_sin(angle);
        velocity[3] = 0.0f;
        sceVu0Normalize(velocity, velocity);
        sceVu0ScaleVector(point, velocity, rand() * 100.0f * (1.0f / 2147483648.0f));
        sceVu0ScaleVector(velocity, velocity, speed);
        ee_vadd_xyzw(point, position, point);
        init_ramsmo_loop(point, velocity);
    }
}

static __inline__ void setup_rambu_sheet(Vector *position)
{
    Sheet *sheet;
    SheetPacket *packet;
    unsigned int k;
    sheet = getList(2);
    if (sheet) {
        set_sheet_obj(sheet, position, 200.0f, 200.0f, RAMPIKA_TEX, 128);
        sheet->state[5] = 0;
        for (k = 0, packet = sheet->packet; k < 2; k++, packet++) {
            if (packet->body.texture) {
                packet->body.prim = 636;
            } else {
                packet->body.prim = 620;
            }
        }
        sheet->scale[0] = 2.0f;
        sheet->scale[1] = 2.0f;
        sheet->scale[2] = 2.0f;
        sheet->scale[3] = 1.0f;
        sheet->uv[0] = 0.001953125f;
        sheet->uv[1] = 0.50390625f;
        sheet->uv[2] = 0.001953125f;
        sheet->uv[3] = 0.99609375f;
        sheet->uv[4] = 0.248046875f;
        sheet->uv[5] = 0.50390625f;
        sheet->uv[6] = 0.248046875f;
        sheet->uv[7] = 0.99609375f;
        sheet->update = set_rambuPIKA;
        sheet->draw = draw_sheet;
    }
}

void set_effect_rambu(RambuEffect *effect)
{
    sceVu0FVECTOR rotation = { 1.5707963705062866f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR view;

    GetViewRot(view);
    rotation[1] = view[1] + 1.5707963705062866f;
    if (rotation[1] > 3.1415927410125732f) {
        rotation[1] -= 6.2831854820251465f;
    } else if (rotation[1] < -3.1415927410125732f) {
        rotation[1] += 6.2831854820251465f;
    }
    switch (effect->count) {
    case 1:
        rotation[0] += 0.5235987901687622f;
        setup_rambu_sheet((Vector *)effect->position);
        rambu_poli(effect->position, effect->type);
        init_rambuWA(effect->position, rotation, effect->type);
        break;
    case 9:
        rotation[0] -= 0.5235987901687622f;
        init_rambuWA(effect->position, rotation, effect->type);
        break;
    case 17:
        init_rambuWA(effect->position, rotation, effect->type);
        effect->position[1] = get_height2(effect->position, view, 0, 0) - 40.0f;
        emit_rambu_smoke(effect->position);
        UnlinkList((Sheet *)effect);
        return;
    }
    effect->count++;
}
