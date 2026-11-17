#include "ee_macros.h"
#include "042_maindata.h"
#include "058_mobcon.h"

typedef unsigned long long U64;
typedef struct {float x,y,z,w;} Vec;
typedef struct {char prefix[32];Vec position;char pad48[16];Vec minimum,maximum;} Collision;
typedef struct {char prefix[336];Vec position;} Model;
typedef struct {char prefix[12];short hp;} Unit;
typedef struct {char pad0[8];Unit*unit;char pad12[12];Model*model;char pad28[10];signed char active;char pad39[8633];} Display;
typedef struct Moving Moving;struct Moving{char pad0[68];Moving*next;Collision*object;int pad76;U64 flags;};
typedef struct {char prefix[28];int damage;} Attack;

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
    for (n = 0; n < 27; n++, d++) {
        if (d->active) {
            FragEntry *f = pFragRockHead;
            int i;
            Moving *m;

            for (i = 0; i < fragRockNum; i++, f++) {
                if (f->active == 2) {
                    Gobj *o = f->gobj;
                    Model *model = d->model;
                    float width = (o->max[0] + 50.0f - o->min[0]) * 0.5f;
                    float height = (o->max[1] + 170.0f - o->min[1]) * 0.5f;

                    if (Magnitude(o->pos[0] - model->position.x) < width &&
                        Magnitude(o->pos[2] - model->position.z) < width &&
                        Magnitude(o->pos[1] - model->position.y) < height) {
                        int hp = d->unit->hp;
                        int cap = hp - 1;
                        int amount = hp / 2;
                        if (cap > amount)
                            cap = amount;
                        gAtkDataFallen.damage = cap;
                        set_damage2(d->unit, d->unit, &gAtkDataFallen);
                        f->active = 3;
                        break;
                    }
                }
            }

            for (m = pMobjHead; m; m = m->next) {
                if ((m->flags & (0xffffULL << 40)) == (0x8140ULL << 34)) {
                    Collision *o = m->object;
                    Model *model = d->model;
                    float width = (o->maximum.x + 50.0f - o->minimum.x) * 0.5f;
                    float height = (o->maximum.y + 170.0f - o->minimum.y) * 0.5f;

                    if (Magnitude(o->position.x - model->position.x) < width &&
                        Magnitude(o->position.z - model->position.z) < width &&
                        Magnitude(o->position.y - model->position.y) < height) {
                        int hp = d->unit->hp;
                        int cap = hp - 1;
                        int amount = hp * 3 / 4;
                        if (cap > amount)
                            cap = amount;
                        gAtkDataFallen.damage = cap;
                        set_damage2(d->unit, d->unit, &gAtkDataFallen);
                        break;
                    }
                }
            }
        }
    }
}
