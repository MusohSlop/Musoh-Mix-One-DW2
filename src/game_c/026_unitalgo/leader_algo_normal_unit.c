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

typedef struct { char pad[0x3e64]; int time; } LanuMain;
extern LanuMain maindata;
extern int check_can_move_base_supgene(Group *, int, int);

void leader_algo_normal_unit(Group *g, Unit *u, Units *units, int enemy)
{
    float target[4];
    float center[2];
    float dst[2];
    float range;
    unsigned char found;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(g->data)[18] != 4) {
#else
    if (g->data[18] != 4) {
#endif
        target[0] = g->x;
        target[2] = g->z;
        dst[0] = g->x;
        dst[1] = g->z;
        if (get_move_target(g, dst, 1)) {
            target[0] = g->ex;
            target[2] = g->ez;
            if (move_leader_to(u, target, normalize_angle(g->dir * 45.0f * UA_PI / 180.0f))) {
                if ((units->data[5] >> 4) == g->cell[0] && (units->data[5] & 0xf) == g->cell[1])
                    g->unknown = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (maindata.time >= *(unsigned short *)(DW2_REL(g->data) + 24) * FR(60)
#else
                if (maindata.time >= *(unsigned short *)(g->data + 24) * FR(60)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    && (!g->unknown || DW2_REL(g->data)[18] == 1 || DW2_REL(g->data)[18] == 3 || DW2_REL(g->data)[18] == 6)) {
#else
                    && (!g->unknown || g->data[18] == 1 || g->data[18] == 3 || g->data[18] == 6)) {
#endif
                    if (check_can_move_base_supgene(g, enemy, 1)) {
                        int i, ok = 1;
                        Unit *p;
                        for (p = units->unit, i = 0; i < 9; i++, p++) {
                            if (units->leader != i && !p->dead && p->stance) {
                                ok = 0;
                                break;
                            }
                        }
                        if (ok) move_base(g, g->base, 1);
                    }
                }
            }
        } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL(g->data)[18] != 5) move_base(g, g->cell, 1);
#else
            if (g->data[18] != 5) move_base(g, g->cell, 1);
#endif
        }
        center[0] = u->pos[0];
        center[1] = u->pos[2];
        set_formation_target(units, center, normalize_angle(g->dir * 45.0f * UA_PI / 180.0f),
                             units->unit[0].kind == 2 || units->unit[0].kind == 3);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(g->data)[18] == 8) range = 2250000.0f;
#else
    if (g->data[18] == 8) range = 2250000.0f;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    else if ((unsigned)(DW2_REL(g->data)[16] - 1) < 2 || DW2_REL(g->data)[18] == 5 || DW2_REL(g->data)[18] == 7) range = 9000000.0f;
#else
    else if ((unsigned)(g->data[16] - 1) < 2 || g->data[18] == 5 || g->data[18] == 7) range = 9000000.0f;
#endif
    else range = 64000000.0f;
    if (check_near_group_detour(g, enemy, &g->target, &found, 1, range)) {
        if (found == 255) {
            EnemyCheck *e = &enemy_for_check[g->target];
            if (get_move_target(g, &e->x, 1) || !e->active) {
                u->mode = 1;
                g->mode = 1;
                DW2_SLOT_SET(u->enemy, DW2_SLOT(group_info[enemy][g->target].unit_index));
            }
        } else if (!g->locked) {
            g->lock_target = found;
            g->locked = 1;
        }
    }
    if (g->locked) {
        if (group_info[enemy][g->lock_target].lost) {
            g->locked = 0;
            g->lock_target = 255;
        }
    }
}
