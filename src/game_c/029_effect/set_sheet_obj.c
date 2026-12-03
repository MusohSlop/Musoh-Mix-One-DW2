#include "ee_macros.h"
#include "029_effect.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#undef set_sheet_obj
/* PC: the texture and alpha before the floats, as most callers pass them (the EE kept ints and floats apart) */
void set_sheet_obj(Sheet *sheet, const Vector *position, u64 texture, u16 alpha, float width, float height)
#else
void set_sheet_obj(Sheet *sheet, const Vector *position, float width, float height, u64 texture, u16 alpha)
#endif
{
    unsigned int i;
    float half_width, half_height;

    sheet->state[3] = alpha;
    sheet->state[2] = 2;
    sheet->state[6] = 1;
    sheet->state[0] = 1;
    sheet->state[1] = 0;
    sheet->state[4] = 0;
    sheet->state[5] = 1;
    sheet->state[10] = 0;
    sheet->state[12] = 0;
    sheet->state[13] = 0;
    sheet->state[14] = 0;
    for (i = 0; i < 2; i++) {
        SheetPacket *packet = &sheet->packet[i];
        SheetVertexList *body = &packet->body;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no VIF quadword or GIF tag (d2s_ref_sheet records the words after them) */
#else
        packet->vif[0] = 0;
        packet->vif[1] = 0;
        packet->vif[2] = 0;
        packet->vif[3] = 0x50000008;
        packet->tag[0] = SHEET_TAG[0] + 1;
        packet->tag[1] = SHEET_TAG[1];
#endif
        body->texture = texture;
        if (texture) {
            body->prim = 604;
        } else {
            body->prim = 588;
        }
        body->vertex[0].color = sheet_rgba(128, 128, 128, sheet->state[3]);
        body->vertex[0].q = 1.0f;
        body->vertex[1].color = sheet_rgba(128, 128, 128, sheet->state[3]);
        body->vertex[1].q = 1.0f;
        body->vertex[2].color = sheet_rgba(128, 128, 128, sheet->state[3]);
        body->vertex[2].q = 1.0f;
        body->vertex[3].color = sheet_rgba(128, 128, 128, sheet->state[3]);
        body->vertex[3].q = 1.0f;
    }
    half_width = width * 0.5f;
    half_height = height * 0.5f;
    sheet->corner[0][0] = -half_width;
    sheet->corner[0][1] = -half_height;
    sheet->corner[0][2] = 0.0f;
    sheet->corner[0][3] = 1.0f;
    sheet->corner[1][0] = -half_width;
    sheet->corner[1][1] = half_height;
    sheet->corner[1][2] = 0.0f;
    sheet->corner[1][3] = 1.0f;
    sheet->corner[2][0] = half_width;
    sheet->corner[2][1] = -half_height;
    sheet->corner[2][2] = 0.0f;
    sheet->corner[2][3] = 1.0f;
    sheet->corner[3][0] = half_width;
    sheet->corner[3][1] = half_height;
    sheet->corner[3][2] = 0.0f;
    sheet->corner[3][3] = 1.0f;
    sheet->scale[0] = 1.0f;
    sheet->scale[1] = 1.0f;
    sheet->scale[2] = 1.0f;
    sheet->scale[3] = 1.0f;
    sheet->uv[0] = 0.0f;
    sheet->uv[1] = 0.0f;
    sheet->uv[2] = 0.0f;
    sheet->uv[3] = 1.0f;
    sheet->uv[4] = 1.0f;
    sheet->uv[5] = 0.0f;
    sheet->uv[6] = 1.0f;
    sheet->uv[7] = 1.0f;
    sheet->clamp.vif[0] = ClampRegOff.vif[0];
    sheet->clamp.vif[1] = ClampRegOff.vif[1];
    sheet->clamp.vif[2] = ClampRegOff.vif[2];
    sheet->clamp.vif[3] = ClampRegOff.vif[3];
    sheet->clamp.registers[0] = ClampRegOff.registers[0];
    sheet->clamp.registers[1] = ClampRegOff.registers[1];
    sheet->clamp.registers[2] = ClampRegOff.registers[2];
    sheet->clamp.registers[3] = ClampRegOff.registers[3];
    ee_copy16(&sheet->position, position);
    sheet->update = 0;
    sheet->draw = draw_sheet;
}
