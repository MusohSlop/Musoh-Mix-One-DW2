#include "ee_macros.h"
#include "061_eveffect.h"

extern signed char g_cShipIdx[];
extern void ExecEvSplashShipOne(SplashSheet *);

static __inline__ void setup_splash_sheet(SplashSheet *sheet, EffectVector *v)
{
    set_sheet_obj(sheet, v, 300.0f, 300.0f, SMOKE1_TEX, 240);
    set_fog_sheet_obj(sheet);
    sheet->rotation = 0.0f;
    sheet->f1f2 = 1;
    ee_copy16(&sheet->velocity, v);
}

static __inline__ void splash_ring(int no, ShipPart *part, float mx, float mz, float tz, float mul, float add, float h)
{
    EffectMatrix work;
    EffectVector v;
    SplashSheet *sheet;
    float ang;
    ee_unit_matrix(work);
    work[0][0] = (mx);
    work[2][2] = (mz);
    work[3][2] = (tz);
    ee_vu0_rot_matrix_y(work, work, part->rotation.v[1] + 3.1415927f);
    for (ang = -2.727077f; ang <= 2.727077f; ang += 0.21816616f) {
        sheet = getList(2);
        if (!sheet) {
            sheet = getList(7);
            if (!sheet)
                return;
        }
        v.v[0] = ee_vu0_sin(ang);
        v.v[1] = 0.0f;
        v.v[2] = ee_vu0_cos(ang);
        v.v[3] = 1.0f;
        sceVu0ApplyMatrix(&v, work, &v);
        v.v[3] = 0.0f;
        setup_splash_sheet(sheet, &v);
        sheet->fade_count = no;
        sheet->unused200 = part->id;
        sheet->frame = rand() % 30;
        sheet->start = 0;
        sheet->end = 32;
        sheet->tick = 0;
        sheet->width = 32;
        sheet->height = 32;
        sheet->delay = 3;
        Setsheet_objST(sheet);
        sheet->update = ExecEvSplashShipOne;
        sheet->life = 1;
        sheet->height_override = (h);
        sceVu0ScaleVector(&sheet->scale, &sheet->scale, (3.1415927f - ee_fabs_mask(ang)) * (mul) + (add));
        sheet->scale.v[0] *= 1.3f;
    }
}

void InitSplashShip(int no, ShipObject *ship)
{
    ShipPart *part;

    if (ship->model == 0)
        return;
    part = ship->model->parts[no];
    if (part == 0)
        return;
    g_cShipIdx[no] = no;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    switch (*(unsigned short *)((unsigned char *)ship + (__SIZEOF_POINTER__ == 8 ? 0x22 : 0x12))) {   /* the stage (slot_E233), after the list node */
#else
    switch (*(unsigned short *)((unsigned char *)ship + 0x12)) {
#endif
    case 3:
        switch (*(unsigned short *)((unsigned char *)part + 0x0e)) {
        case 15:
            splash_ring(no, part, 320.0f, 880.0f, -170.0f, 0.55f, 0.4f, -1100.0f);
            break;
        case 16:
        case 17:
            splash_ring(no, part, 220.0f, 650.0f, -50.0f, 0.25f, 0.15f, -1100.0f);
            break;
        case 18:
        case 19:
            splash_ring(no, part, 150.0f, 350.0f, -100.0f, 0.2f, 0.1f, -1100.0f);
            break;
        }
        break;
    case 5:
        if (*(unsigned short *)((unsigned char *)part + 0x0e) == 100)
            splash_ring(no, part, 200.0f, 650.0f, -70.0f, 0.25f, 0.15f, -950.0f);
        break;
    case 4:
        splash_ring(no, part, 320.0f, 880.0f, -170.0f, 0.55f, 0.4f, -1800.0f);
        break;
    }
}
