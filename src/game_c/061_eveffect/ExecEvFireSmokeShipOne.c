#include "ee_macros.h"
#include "061_eveffect.h"
#include "region.h"
/* EU (SLES_500.57): 50 Hz, the smoke lives 5/6 as long (120 -> 100). */
#if DW2_REGION >= DW2_REGION_EU
#define FIRE_SMOKE_LIFE 100
#elif DW2_REGION >= DW2_REGION_US
#define FIRE_SMOKE_LIFE 120
#else
#define FIRE_SMOKE_LIFE 120
#endif

static __inline__ unsigned int pack_color(unsigned int r, unsigned int g, unsigned int b, unsigned int a)
{
    unsigned int hi = g << 8;
    unsigned int lo = b << 16 | r;
    return hi | a << 24 | lo;
}

static __inline__ void color_sheet(SplashSheet *sheet, unsigned int color)
{
    int i;
    for (i = 1; i >= 0; i--) {
        SheetVertices *vertices = &SHEET_PACKET(sheet, i)->v;
        int j;
        for (j = 3; j >= 0; j--)
            vertices->vertex[j].rgba = color;
    }
}

void ExecEvFireSmokeShipOne(SplashSheet *sheet)
{
    unsigned int age = sheet->life;
    unsigned int tint;

    if (age > FIRE_SMOKE_LIFE || !g_bEventNow) {
        UnlinkList(sheet);
        return;
    }
    sheet->life = age + 1;
    sheet->tick++;
    if (sheet->tick >= sheet->delay) {
        unsigned int frame;
        unsigned int alpha = sheet->alpha;

        if (alpha < 3) {
            UnlinkList(sheet);
            return;
        }
        sheet->alpha = alpha - sheet->fade_count;
        frame = sheet->frame + 1;
        if (frame >= sheet->end)
            frame = sheet->start;
        sheet->frame = frame;
        Setsheet_objST(sheet);
        sheet->tick = 0;
    }
    /* The smoke constructor uses this field for both green and blue. */
    tint = sheet->unused200;
    if (tint < 253) {
        unsigned short shade = tint + 1;
        unsigned int color;
        sheet->unused200 = shade;
        color = pack_color(255, shade, shade, sheet->alpha);
        color_sheet(sheet, color);
    }
    sceVu0ScaleVector(&sheet->scale, &sheet->scale, 1.0160000324249268f);
    ee_vadd_xyzw(&sheet->position, &sheet->position, &sheet->velocity);
}
