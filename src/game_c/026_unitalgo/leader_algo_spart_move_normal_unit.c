#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "ee_macros.h"
#include "026_unitalgo.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
#include "region.h"
/* Europe (50 Hz): frame counts are x5/6. */
#if DW2_PAL
#define FR(n) ((n) * 5 / 6)
#else
#define FR(n) (n)
#endif

typedef struct { char pad[0x3e64]; int time; } LasmMain;
extern LasmMain maindata;
extern int check_field_cant_move(Group *, unsigned char *, int, int, unsigned char);

void leader_algo_spart_move_normal_unit(Group *g, Unit *u, Units *units, int enemy)
{
    float target[4];
    float center[2];
    float dst[2];
    unsigned char found;

    target[0] = g->x;
    target[2] = g->z;
    dst[0] = g->x;
    dst[1] = g->z;
    if (get_move_target(g, dst, 1)) {
        target[0] = g->ex;
        target[2] = g->ez;
        if (move_leader_to(u, target, normalize_angle(g->dir * 45.0f * UA_PI / 180.0f))) {
            if ((units->data[5] >> 4) == g->cell[0] && (units->data[5] & 0xf) == g->cell[1]) {
                g->unknown = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                DW2_REL(g->data)[19] = 0;
#else
                g->data[19] = 0;
#endif
            }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (maindata.time >= *(unsigned short *)(DW2_REL(g->data) + 24) * FR(60)) {
#else
            if (maindata.time >= *(unsigned short *)(g->data + 24) * FR(60)) {
#endif
                if (!check_field_cant_move(g, g->base, 1, 0, g->health)) {
                    int i, ok = 1;
                    Unit *p;
                    for (p = units->unit, i = 0; i < 9; i++, p++) {
                        if (units->leader != i && !p->dead && p->stance) {
                            ok = 0;
                            break;
                        }
                    }
                    if (ok) move_base(g, g->base, 1);
                } else if (check_near_group_detour(g, enemy, &g->target, &found, 0, 9000000.0f) && found == 255) {
                    g->mode = 1;
                    u->mode = 1;
                    DW2_SLOT_SET(u->enemy, DW2_SLOT(group_info[enemy][g->target].unit_index));
                }
            }
        }
    } else {
        move_base(g, g->cell, 1);
    }
    center[0] = u->pos[0];
    center[1] = u->pos[2];
    set_formation_target(units, center, normalize_angle(g->dir * 45.0f * UA_PI / 180.0f),
                         units->unit[0].kind == 2 || units->unit[0].kind == 3);
}
