#include "ee_macros.h"
#include "061_eveffect.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned at
   0x20 on x86-64 */
typedef struct FogEvent {
    unsigned char prefix[8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char dw2_prefix10[6];
    unsigned short mode;
} FogEvent;
#else
typedef struct FogEvent {
    unsigned char prefix[22];
    unsigned short mode;
} FogEvent;
#endif

static __inline__ void create_fog(EffectVector *position, EffectVector *velocity,
                                  unsigned short mode, int alpha, int style)
{
    SplashSheet *sheet = getList(2);
    int j, k;

    if (sheet) {
        sheet->mode = mode;
        set_sheet_obj(sheet, position, 6000.0f, 6000.0f, style == 1 ? SMOKE1_TEX : 0, alpha);
        set_fog_sheet_obj(sheet);
        sheet->rotation = 0.0f;
        for (j = 1; j >= 0; j--) {
            SheetVertices *vertices = &SHEET_PACKET(sheet, j)->v;
            for (k = 0; k < 4; k++)
                SHEET_VERTEXsetRGBA(vertices, k, 254, 254, 254, alpha);
        }
        sheet->frame = 32;
        sheet->start = 32;
        sheet->end = 64;
        sheet->delay = 0;
        sheet->tick = 0;
        sheet->width = 32;
        sheet->height = 32;
        Setsheet_objST(sheet);
        if (style == 2)
            sheet->f1f2 = 2;
        ee_copy16(&sheet->velocity, velocity);
        sheet->update = ExecEventDustOne;
        sheet->draw = DrawEventFogOne;
        sheet->life = 1;
    }
}

void InitEventFog74(FogEvent *event)
{
    EffectVector position, direction, temporary;
    unsigned short mode;

    GetViewAtp(&direction);
    GetViewPos(&position);
    ee_vsub_xyzw(&temporary, &direction, &position);
    temporary.v[1] = 0.0f;
    temporary.v[3] = 0.0f;
    sceVu0Normalize(&direction, &temporary);
    sceVu0ScaleVector(&temporary, &direction, 600.0f);
    ee_vadd_xyzw(&position, &position, &temporary);
    temporary.v[0] = -direction.v[2];
    temporary.v[2] = direction.v[0];
    temporary.v[1] = 0.0f;
    temporary.v[3] = 0.0f;
    sceVu0Normalize(&temporary, &temporary);
    sceVu0ScaleVector(&direction, &temporary, 0.5f);
    mode = event->mode;
    create_fog(&position, &direction, mode, 48, 1);
    create_fog(&position, &direction, mode, 48, 2);
    UnlinkList((SplashSheet *)event);
}
