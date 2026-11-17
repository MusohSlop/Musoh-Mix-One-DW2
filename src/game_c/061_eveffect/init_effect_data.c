#include "ee_macros.h"
#include "061_eveffect.h"

typedef struct FallsObj {
    unsigned char pad0[0x10];
    short active, visible;
    unsigned char pad14[0x20 - 0x14];
    EffectVector position;
    EffectVector direction;
    unsigned char pad40[0x64 - 0x40];
    void (*exec)(struct FallsObj *);
} FallsObj;

typedef struct FireGobj {
    unsigned char pad0[4];
    struct FireGobj *next;
    unsigned char pad8[0x1b - 8];
    unsigned char type;
} FireGobj;

extern int g_bEventNow, g_pFogStage;
extern void *g_pFalls;
extern ShipObject *g_pEvSplashShipObj;
extern FireGobj *pGobjHead;
extern FireGobj *g_pFireGObjTable[192];
extern signed char g_achFireEffectType[192];
extern void InitFogStage(void), g_InitStageEffectWeather(), g_SetEffecrFirePillerAll();
extern void InitSplashFallsSmoke(FallsObj *), ExecSplashFalls(FallsObj *);
extern void ExecFireGObject(SplashSheet *), DispFireGObject(SplashSheet *, int);

static __inline__ void entry_fire_gobj(FireGobj *g, int type)
{
    FireGobj **p = g_pFireGObjTable;
    FireGobj **empty = 0;
    int no = 0;
    int n;

    for (n = 192; n > 0; n--, p++) {
        if (*p == g)
            return;
        if (empty == 0 && *p == 0) {
            empty = p;
            no = 192 - n;
        }
    }
    if (empty) {
        *empty = g;
        g_achFireEffectType[no] = type;
    }
}

static __inline__ void start_fire_sheet(int stage)
{
    EffectVector v;
    SplashSheet *sheet;

    sheet = getList(0);
    if (sheet) {
        sceVu0ScaleVector(&v, &v, 0.0f);
        set_sheet_obj(sheet, &v, 0.0f, 0.0f, 0, 0);
        sheet->unused200 = stage;
        sheet->update = ExecFireGObject;
        sheet->draw = DispFireGObject;
        sheet->life = 1;
        sheet->fade_count = 0;
        g_pFalls = sheet;
    }
}

static __inline__ void start_fire_gobj(int kind)
{
    FireGobj *g;
    for (g = pGobjHead; g; g = g->next) {
        if (g->type == kind)
            entry_fire_gobj(g, 30);
    }
}

static __inline__ void start_splash_falls(float x, float y, float z, float angle)
{
    FallsObj *falls;

    if (g_pFalls) {
        if (((FallsObj *)g_pFalls)->exec == ExecSplashFalls)
            UnlinkList(g_pFalls);
        g_pFalls = 0;
    }
    falls = (FallsObj *)getList(4);
    if (falls) {
        falls->position.v[3] = 1.0f;
        falls->position.v[0] = x;
        falls->position.v[1] = y;
        falls->position.v[2] = z;
        g_pFalls = falls;
        falls->direction.v[0] = ee_vu0_cos(angle);
        falls->direction.v[1] = 0.0f;
        falls->direction.v[2] = ee_vu0_sin(angle);
        falls->direction.v[3] = 0.0f;
        InitSplashFallsSmoke(falls);
        falls->visible = 1;
        falls->exec = ExecSplashFalls;
        falls->active = 1;
    }
}

void init_effect_data(int stage)
{
    g_bEventNow = 0;
    g_pFogStage = 0;
    g_pFalls = 0;
    g_pEvSplashShipObj = 0;
    InitFogStage();
    {
        FireGobj **p = g_pFireGObjTable;
        signed char *q = g_achFireEffectType;
        int i;

        for (i = 192; i > 0; i--) {
            *p++ = 0;
            *q++ = -1;
        }
    }
    g_InitStageEffectWeather();
    switch (stage) {
    case 0:
        g_SetEffecrFirePillerAll();
        break;
    case 2:
        start_fire_sheet(stage);
        start_fire_gobj(16);
        break;
    case 4:
        start_fire_sheet(stage);
        start_fire_gobj(12);
        break;
    case 5:
        start_splash_falls(37000.0f, -950.0f, 72975.0f, -1.5707964f);
        break;
    case 6:
        start_fire_sheet(stage);
        start_fire_gobj(4);
        break;
    case 7:
        start_splash_falls(11800.0f, -200.0f, 20500.0f, 0.0f);
        start_fire_sheet(stage);
        start_fire_gobj(9);
        break;
    }
}
