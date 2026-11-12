#include "ee_macros.h"
#include "061_eveffect.h"

static __inline__ unsigned int pack_color(unsigned int r, unsigned int g, unsigned int b, unsigned int a)
{
    return g << 8 | a << 24 | (b << 16 | r);
}

static __inline__ void color_sheet(SplashSheet *sheet, unsigned int color)
{
    int i;
    for (i = 1; i >= 0; i--) {
        FireStrip *strip = &sheet->strip[i];
        int j;
        for (j = 3; j >= 0; j--)
            strip->vertex[j].rgba = color;
    }
}

void ExecEvFireSmokeShipOne(SplashSheet *sheet)
{
    unsigned int life = sheet->life;

    if (life > 120 || !g_bEventNow) {
        UnlinkList(sheet);
        return;
    }
    sheet->life = life + 1;
    sheet->tick++;
    if (sheet->tick >= sheet->delay) {
        unsigned int frame;
        if (sheet->alpha < 3) {
            UnlinkList(sheet);
            return;
        }
        sheet->alpha -= sheet->fade_count;
        frame = sheet->frame + 1;
        if (frame >= sheet->end)
            frame = sheet->start;
        sheet->frame = frame;
        Setsheet_objST(sheet);
        sheet->tick = 0;
    }
    if (sheet->unused200 < 253) {
        unsigned short shade = sheet->unused200 + 1;
        unsigned int color = pack_color(255, shade, shade, sheet->alpha);
        sheet->unused200 = shade;
        color_sheet(sheet, color);
    }
    sceVu0ScaleVector(&sheet->scale, &sheet->scale, 1.0160000324249268f);
    ee_vadd_xyzw(&sheet->position, &sheet->position, &sheet->velocity);
}
