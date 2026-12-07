#include "ee_macros.h"
#include "009_gsfunc.h"
#include "024_ddinit.h"
#include "034_horse.h"
#include "disp_slots.h"   /* the horses' slots follow the DISP_UNITS of the units (EVERY UNIT DRAWN on the PC) */

typedef struct RiderMotionEntry {
    int flags;
} RiderMotionEntry;

typedef struct RiderMotion {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char pad0[__SIZEOF_POINTER__ == 8 ? 0x78 : 0x74];   /* (64-bit: the unit's frame at 0x50, its second pointer at 0x28) */
#else
    unsigned char pad0[0x74];
#endif
    const RiderMotionEntry *entry;
} RiderMotion;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct HorseDisplay { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8];
    void *owner;
    GsCoord *coord;
    unsigned char pad10[0]; void *dw2_p10[2];
    HorseInfo *unit;
    unsigned char pad1c[0]; void *dw2_p1c; unsigned char dw2_pad1c_20[6];
    signed char visible;
    unsigned char mode;
    unsigned char tail[8]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_tail_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_tail_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_2130[24]; void *dw2_p2148; unsigned char dw2_tail_214c[28]; void *dw2_p2168; unsigned char dw2_tail_216c[28]; void *dw2_p2188; unsigned char dw2_tail_218c[28]; void *dw2_p21a8; unsigned char dw2_tail_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_tail_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_tail_21c4[28];
} HorseDisplay;
#else
typedef struct HorseDisplay {
    unsigned char pad0[8];
    void *owner;
    GsCoord *coord;
    unsigned char pad10[8];
    HorseInfo *unit;
    unsigned char pad1c[10];
    signed char visible;
    unsigned char mode;
    unsigned char tail[0x21e0 - 0x28];
} HorseDisplay;
#endif

extern HorseDisplay *gDData;
extern int gMaxDispCnt;
extern Model gModelHorse[2];
extern void set_draw_model(HorseDisplay *, Model *, HorseInfo *, int);
extern void GetRootTrans(float, int *, float *);

HorseDisplay *SetDispHorse(HorseInfo *owner)
{
    HorseInfo *unit;
    int limit;
    int i, free_slot = DISP_UNITS + gMaxDispCnt, count;
    HorseDisplay *model = gDData + DISP_UNITS, *base;

    unit = owner;
    i = DISP_UNITS;
    /* FAKEMATCH: empty single-pass loop is a scheduling barrier that keeps the
       count and base copies after the prologue stores and setup arithmetic */
    do { } while (0);
    count = gMaxDispCnt;
    base = gDData;
    goto slot_test;
    do {
next_slot:
        i++;
        model++;
slot_test:
        limit = DISP_UNITS + count;
        if (i >= limit)
            goto slots_exhausted;
        if (!model->visible) {
            if (free_slot == limit)
                free_slot = i;
            goto next_slot;
        }
    } while (model->unit != unit);
    goto found;

slots_exhausted:
    if (free_slot == limit) {
        model = 0;
        goto found;
    }
    model = base + free_slot;
    model->visible = 1;
    model->owner = owner;
    model->unit = unit;
    unit->displayed = 1;
    unit->link = (HorseLink *)model;
    {
        short kind = owner->number / 5;
        int variation = owner->number % 5;
        set_draw_model(model, gModelHorse + (short)(kind % 2), unit, variation);
    }
    if ((gGameMode & 0x12) != 2 && unit->frame < 0)
        unit->frame = 0;
    model->mode = 0;
    {
        float root[4], sine, cosine;
        float x, z, dx, dz;
        float frame = unit->frame;
        GetRootTrans(frame, (int *)unit->motion_data, root);
        ee_vu0_sincos(unit->rotation[1], &sine, &cosine);
        dz = root[2] * cosine - root[0] * sine;
        dx = root[2] * sine + root[0] * cosine;
        z = unit->position[2] + dz;
        x = unit->position[0] + dx;
        unit->position[2] = z;
        unit->position[0] = x;
    }
found:
    if (model) {
        HorseUnit *rider = owner->rider;
        if (rider && ((gGameMode & 0x12) == 2 ||
                      (((const RiderMotion *)rider)->entry->flags & 0x08000000))) {
            int i;
            HorseDisplay *other = gDData;
            for (i = 0; i < DISP_UNITS; i++, other++) {
                if (rider == other->owner) {
                    other->coord->parent = &model->coord[20];
                    break;
                }
            }
        }
    }
    return model;
}
