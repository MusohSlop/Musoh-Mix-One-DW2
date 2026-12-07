#include "ee_macros.h"
#include "042_maindata.h"
#include "058_mobcon.h"
#include "disp_slots.h"   /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN on the PC) */

typedef unsigned long long U64;

enum {
    FALLING_FRAGMENT = 2,
    HIT_FRAGMENT = 3,
    FALLEN_OBJECT_TYPE = 5,
    FALLEN_OBJECT_LANDED = 2
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Collision {          /* PC (64-bit): a Cobject, position at 0x40 */
    void *dw2_p0[5];
    unsigned char pad0[12];
    MobjVector position;
    unsigned char pad30[0x10];
    MobjVector minimum, maximum;
} Collision;
#else
typedef struct Collision {
    unsigned char pad0[0x20];
    MobjVector position;
    unsigned char pad30[0x10];
    MobjVector minimum, maximum;
} Collision;
#endif

typedef struct Model {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char pad0[__SIZEOF_POINTER__ == 8 ? 0x180 : 0x150];   /* (64-bit: 021_frame.h Frame, pivot at 0x180) */
#else
    unsigned char pad0[0x150];
#endif
    MobjVector pivot;
} Model;

typedef struct Unit {
    unsigned char pad0[0x0c];
    short hp;
} Unit;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Display { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8];
    Unit *unit;
    unsigned char pad0c[0]; void *dw2_pc[3];
    Model *model;
    unsigned char pad1c[0]; void *dw2_p1c; unsigned char dw2_pad1c_20[6];
    signed char active;
    unsigned char pad27[9]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad27_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad27_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad27_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad27_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad27_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad27_2130[24]; void *dw2_p2148; unsigned char dw2_pad27_214c[28]; void *dw2_p2168; unsigned char dw2_pad27_216c[28]; void *dw2_p2188; unsigned char dw2_pad27_218c[28]; void *dw2_p21a8; unsigned char dw2_pad27_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad27_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad27_21c4[28];
} Display;
#else
typedef struct Display {
    unsigned char pad0[8];
    Unit *unit;
    unsigned char pad0c[0x0c];
    Model *model;
    unsigned char pad1c[0x0a];
    signed char active;
    unsigned char pad27[0x21e0 - 0x27];
} Display;
#endif

typedef struct Moving {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char pad0[__SIZEOF_POINTER__ == 8 ? 0x48 : 0x44];   /* (64-bit: 058_mobcon.h Mobj, next at 0x48, index at 0x68) */
#else
    unsigned char pad0[0x44];
#endif
    struct Moving *next;
    Collision *object;
    Collision *first_link;
    union {
        U64 word;
        struct {
            Collision *second_link;
            unsigned char index, type, landed, state;
        } bytes;
    } control;
} Moving;

typedef struct Attack {
    unsigned char pad0[0x1c];
    int power;
} Attack;

extern Display *gDData;
extern Moving *pMobjHead;
extern Attack gAtkDataFallen;
extern int CheckMobjEventFlag(int);
extern void set_damage2(Unit *, Unit *, Attack *);

#define Magnitude sdk_abs

void CheckHitFallenObject(void)
{
    Display *d;
    int n;

    if (maindata.scenario == 0) {
        if (!CheckMobjEventFlag(6))
            return;
    } else if (maindata.scenario == 7) {
        if (!CheckMobjEventFlag(6) && !CheckMobjEventFlag(7))
            return;
    } else if (maindata.scenario == 2) {
        if (!CheckMobjEventFlag(21))
            return;
    } else {
        return;
    }

    d = gDData;
    for (n = 0; n < DISP_UNITS - 1; n++, d++) {
        if (d->active) {
            FragEntry *f = pFragRockHead;
            int i;
            Moving *m;

            for (i = 0; i < fragRockNum; i++, f++) {
                Attack *attack = &gAtkDataFallen;

                if (f->active == FALLING_FRAGMENT) {
                    Gobj *o = f->gobj;
                    Model *model = d->model;
                    float width = (o->max[0] + 50.0f - o->min[0]) * 0.5f;
                    float height = (o->max[1] + 170.0f - o->min[1]) * 0.5f;

                    if (Magnitude(o->pos[0] - model->pivot[0]) < width &&
                        Magnitude(o->pos[2] - model->pivot[2]) < width &&
                        Magnitude(o->pos[1] - model->pivot[1]) < height) {
                        int hp = d->unit->hp;
                        int cap = hp - 1;
                        int amount = hp / 2;
                        if (cap > amount)
                            cap = amount;
                        attack->power = cap;
                        set_damage2(d->unit, d->unit, attack);
                        f->active = HIT_FRAGMENT;
                        break;
                    }
                }
            }

            for (m = pMobjHead; m; m = m->next) {
                if (m->control.bytes.type == FALLEN_OBJECT_TYPE &&
                    m->control.bytes.landed == FALLEN_OBJECT_LANDED) {
                    Collision *o = m->object;
                    Model *model = d->model;
                    float width = (o->maximum[0] + 50.0f - o->minimum[0]) * 0.5f;
                    float height = (o->maximum[1] + 170.0f - o->minimum[1]) * 0.5f;

                    if (Magnitude(o->position[0] - model->pivot[0]) < width &&
                        Magnitude(o->position[2] - model->pivot[2]) < width &&
                        Magnitude(o->position[1] - model->pivot[1]) < height) {
                        int hp = d->unit->hp;
                        int cap = hp - 1;
                        int amount = hp * 3 / 4;
                        if (cap > amount)
                            cap = amount;
                        gAtkDataFallen.power = cap;
                        set_damage2(d->unit, d->unit, &gAtkDataFallen);
                        break;
                    }
                }
            }
        }
    }
}
