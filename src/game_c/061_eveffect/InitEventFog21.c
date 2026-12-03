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

extern void InitEventFogOne(EffectVector *, int, EffectVector *, int, unsigned short);

static __inline__ void create_fog(EffectVector *position, EffectVector *velocity, unsigned short mode)
{
    SplashSheet *sheet;
    int j, k;
    sheet = getList(2);
    if (!sheet)
        return;
    set_sheet_obj(sheet, position, 1000.0f, 400.0f, SMOKE1_TEX, 10);
    set_fog_sheet_obj(sheet);
    sheet->rotation = 0.0f;
    sheet->state = 2;
    sheet->mode = mode;
    sheet->f1f2 = 1;
    for (j = 1; j >= 0; j--) {
        SheetVertices *vertices = &SHEET_PACKET(sheet, j)->v;
        for (k = 0; k < 4; k++)
        SHEET_VERTEXsetRGBA(vertices, k, 240, 240, 200, 128);
    }
    sheet->frame = 32;
    sheet->start = 32;
    sheet->end = 64;
    sheet->delay = 0;
    sheet->tick = 0;
    sheet->width = 32;
    sheet->height = 32;
    Setsheet_objST(sheet);
    ee_copy16(&sheet->velocity, velocity);
    sheet->life = 1;
    sheet->update = ExecEventDustOne;
}

void InitEventFog21(FogEvent *event)
{
    EffectVector pos, at, step, side, origin;
    unsigned short mode;
    int i;

    GetViewAtp(&at);
    GetViewPos(&pos);
    ee_vsub_xyzw(&side, &at, &pos);
    side.v[1] = 0.0f;
    side.v[3] = 0.0f;
    sceVu0Normalize(&at, &side);
    sceVu0ScaleVector(&side, &at, 1500.0f);
    ee_vadd_xyzw(&pos, &pos, &side);
    side.v[0] = at.v[2];
    side.v[2] = at.v[0];
    side.v[1] = 0.0f;
    side.v[3] = 0.0f;
    ee_copy16(&origin, &pos);
    sceVu0Normalize(&side, &side);
    sceVu0ScaleVector(&step, &side, 4000.0f);
    ee_vsub_xyzw(&pos, &pos, &step);
    sceVu0ScaleVector(&step, &side, 8.0f);
    mode = event->mode;
    for (i = 6; i >= 0; i--) {
        ee_vsub_xyzw(&pos, &pos, &at);
        pos.v[0] += side.v[0] * 700.0f;
        pos.v[2] += side.v[2] * 700.0f;
        InitEventFogOne(&pos, i, &step, 104, mode);
    }
    ee_copy16(&at, &side);
    sceVu0ScaleVector(&step, &at, 3.0f);
    i = 30;
    do {
        sceVu0ScaleVector(&side, &at, (float)(rand() % 5000) - 4000.0f);
        ee_vadd_xyzw(&side, &pos, &side);
        side.v[1] += (float)(rand() % 800) - 600.0f;
        create_fog(&side, &step, mode);
    } while (--i > 0);
    for (i = 15; i > 0; i--) {
        sceVu0ScaleVector(&side, &at, (float)(rand() % 5000) - 4000.0f);
        ee_vadd_xyzw(&side, &pos, &side);
        side.v[1] += 300.0f - (float)(rand() % 100);
        create_fog(&side, &step, mode);
    }
    sceVu0ScaleVector(&at, &at, 0.0f);
    InitEventFogOne(&origin, 3200, &at, 24, mode);
    InitEventFogOne(&origin, 7, &at, 48, mode);
    UnlinkList((SplashSheet *)event);
}
