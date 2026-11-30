#include "ee_macros.h"
#include "029_effect.h"

void effect_hit_light(const Vector *position, Vector *direction)
{
    Sheet *sheet;
    float size = 120.0f;
    unsigned int i;
    SheetPacket *packet;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* HIT SPARKS FOR EVERYONE (set_damage0) */
        extern int dw2_mod_sparks;
        extern void effect_hit(const Vector *, Vector *);
        if (dw2_mod_sparks) {
            effect_hit(position, direction);
            return;
        }
    }
#endif
    sheet = getList(2);
    if (sheet) {
        set_sheet_obj(sheet, position, size, size, HIT_TEX, 80);
        sheet->state[5] = 0;
        for (i = 0, packet = sheet->packet; i < 2; i++, packet++) {
            if (packet->body.texture) {
                packet->body.prim = 636;
            } else {
                packet->body.prim = 620;
            }
        }
        sheet->rotation.v[2] = (float)rand() * (1.0f / 2147483648.0f) * 3.1415927410125732f;
        sheet->state[10] = 0;
        sheet->state[11] = 0;
        sheet->state[12] = 16;
        sheet->state[13] = 0;
        sheet->state[14] = 0;
        sheet->state[16] = 32;
        sheet->state[15] = 32;
        sceVu0Normalize(direction->v, direction->v);
        sceVu0ScaleVector(direction->v, direction->v, 5.0f);
        ee_copy16(&sheet->anchor, direction);
        sheet->update = set_hit;
        sheet->draw = draw_sheet;
    }
}
