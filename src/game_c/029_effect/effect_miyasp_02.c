#include "ee_macros.h"
#include "029_effect.h"

static __inline__ void setup_miyasp_sheet(Vector *position, Vector *velocity)
{
    Sheet *sheet;
    SheetPacket *packet;
    unsigned int k;
    sheet = getList(2);
    if (sheet) {
        set_sheet_obj(sheet, position, 150.0f, 150.0f, SMOKE1_TEX, 80);
        sheet->state[5] = 0;
        for (k = 0; k < 2; k++) {
            packet = &sheet->packet[k];
            if (packet->body.texture) {
                packet->body.prim = 636;
            } else {
                packet->body.prim = 620;
            }
        }
        sheet->state[0] = 2;
        sheet->state[1] = 1;
        sheet->rotation.v[2] = rand() * (1.0f / 2147483648.0f) * 3.1415927410125732f;
        sheet->state[11] = 0;
        sheet->state[12] = 32;
        sheet->state[10] = (float)sheet->state[12] * rand() * (1.0f / 2147483648.0f);
        sheet->state[13] = 0;
        sheet->state[14] = 0;
        sheet->state[16] = 32;
        sheet->state[15] = 32;
        ee_copy16(&sheet->anchor, velocity);
        sheet->update = set_kiri_loop;
        sheet->draw = draw_sheet;
    }
}

void effect_miyasp_02(void)
{
    sceVu0FVECTOR velocity;
    sceVu0FVECTOR eye;
    sceVu0FVECTOR forward;
    sceVu0FVECTOR position;
    int i;

    memset(velocity, 0, 16);
    velocity[1] = 0.009999999776482582f;
    GetViewPos(eye);
    GetViewZd(forward);
    sceVu0ScaleVector(forward, forward, 3000.0f);
    ee_vadd_xyzw(eye, eye, forward);
    for (i = 0; i < 120; i++) {
        position[0] = ee_vu0_cos(rand() * 3.1415927410125732f * (1.0f / 2147483648.0f)) * 500.0f;
        position[1] = ee_vu0_cos(rand() * 3.1415927410125732f * (1.0f / 2147483648.0f)) * 100.0f - 500.0f;
        position[2] = ee_vu0_cos(rand() * 3.1415927410125732f * (1.0f / 2147483648.0f)) * 500.0f;
        position[3] = 0.0f;
        ee_vadd_xyzw(position, eye, position);
        setup_miyasp_sheet((Vector *)position, (Vector *)velocity);
    }
}
