#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned char u8;

enum { GROUPS_PER_SIDE = 255, NO_TARGET = 255, NO_UNIT_SLOT = 145 };

typedef struct { u8 x, z; } FieldCell;
typedef struct {
    u8 pad0[0x10];
    u8 category, style, order;
    u8 pad13[13];
} GroupDef;

typedef struct {
    float pos[2], previous[2], target[2];
    u8 pad18[6];
    FieldCell from;
    u8 pad20[2];
    FieldCell destination;
    u8 pad24[0x30 - 0x24];
    u8 side, move, wait, killer, index, unit_slot, field_flags;
    u8 pad37[0x4c - 0x37];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GroupDef) definition;
#else
    GroupDef *definition;
#endif
} Group;

typedef struct {
    u8 active, move, row, col;
    u8 field_flags, inactive, slot, style;
    float x, z;
} EnemySnapshot;

typedef struct {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    u8 pad0[__SIZEOF_POINTER__ == 8 ? 0xc0 : 0xa0];   /* (64-bit: the unit's frame at 0x50, its position at 0x70 in it) */
#else
    u8 pad0[0xa0];
#endif
    float x, y, z;
} LeaderUnit;

typedef struct {
    LeaderUnit leader;
} PlayerUnits;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct {
    u8 pad0[0x3e30];
    int dw2_player_off;             /* the player's unit (DW2_MAIN_UNIT) */
    u8 pad3e34[4], player_group;
} MainData;
#else
typedef struct {
    u8 pad0[0x3e30];
    PlayerUnits *player;
    u8 pad3e34[4], player_group;
} MainData;
#endif

extern MainData maindata;
extern EnemySnapshot *enemy_for_check;
extern Group group_info[2][GROUPS_PER_SIDE];
extern u8 field_wall_data[33][33];
extern int check_around_field(Group *, int, int);
extern int check_influence(Group *, EnemySnapshot *, int);

static __inline__ int can_target_on_field(Group *group, u8 flags, int mode)
{
 int allow = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if ((unsigned int)(DW2_REL(group->definition)->style - 2) < 2) {
#else
 if ((unsigned int)(group->definition->style - 2) < 2) {
#endif
  allow = 1;
 } else if (mode) {
  if (flags) {
   if (group->field_flags & flags) {
    allow = 1;
   } else {
    if (field_wall_data[group->from.x * 2 + 1][group->from.z * 2 + 1] & 8) allow = 1; else allow = 0;
   }
  }
 } else if (!flags) {
  allow = 1;
 } else {
  if (group->field_flags & 1) { allow = 0; if (!(flags & 2)) allow = 1; } else { allow = 0; if (!(flags & 1)) allow = 1; }
 }
 return allow;
}

/* FAKEMATCH: per-call copy of can_target_on_field for the first scan-loop call; only the
   do/while(0) below differs in effect (the if/else select is the same code as the per-arm form) */
static __inline__ int can_target_on_field_scan(Group *group, u8 flags, int mode)
{
 int allow = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if ((unsigned int)(DW2_REL(group->definition)->style - 2) < 2) {
#else
 if ((unsigned int)(group->definition->style - 2) < 2) {
#endif
  allow = 1;
 } else if (mode) {
  if (flags) {
   if (group->field_flags & flags) {
    allow = 1;
   } else {
    if (field_wall_data[group->from.x * 2 + 1][group->from.z * 2 + 1] & 8) allow = 1; else allow = 0;
   }
  }
 } else if (!flags) {
  allow = 1;
 } else {
  /* FAKEMATCH: nested do/while(0) doubles the loop-depth weight of the hoisted 1 (cmove source)
     so global alloc gives it s3 ahead of i; the next label (0x320) is already 8-aligned */
  { int blocked; if (group->field_flags & 1) blocked = flags & 2; else blocked = flags & 1;
    do { do { allow = 0; if (!blocked) allow = 1; } while (0); } while (0); }
 }
 return allow;
}

int check_near_group_detour(Group *group, int side, u8 *out, u8 *alternate,
                            int mode, float limit)
{
    int primary = 1, secondary, found, i;
    EnemySnapshot *enemy;
    float nearest, distance;
    float dx, dz;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(group->definition)->order != 2 && DW2_REL(group->definition)->order != 5 &&
#else
    if (group->definition->order != 2 && group->definition->order != 5 &&
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        DW2_REL(group->definition)->order != 7 && DW2_REL(group->definition)->order != 4 &&
#else
        group->definition->order != 7 && group->definition->order != 4 &&
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        DW2_REL(group->definition)->order != 8)
#else
        group->definition->order != 8)
#endif
        primary = 0;
    secondary = 1;
    *alternate = NO_TARGET;
    *out = NO_TARGET;
    found = 0;
    if (!(field_wall_data[group->destination.x * 2 + 1][group->destination.z * 2 + 1] & 4) &&
        check_around_field(group, side, mode)) {
        nearest = limit;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (group->side == 1 && DW2_REL(group->definition)->category < 5) {
#else
        if (group->side == 1 && group->definition->category < 5) {
#endif
            enemy = &enemy_for_check[maindata.player_group];
            if (can_target_on_field(group, enemy->field_flags, mode)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                dx = group->target[0] - DW2_MAIN_UNIT(PlayerUnits, maindata.dw2_player_off)->leader.x;
                dz = group->target[1] - DW2_MAIN_UNIT(PlayerUnits, maindata.dw2_player_off)->leader.z;
#else
                dx = group->target[0] - maindata.player->leader.x;
                dz = group->target[1] - maindata.player->leader.z;
#endif
                distance = dx * dx + dz * dz;
                if (distance < nearest &&
                    check_influence(group, &enemy_for_check[maindata.player_group], mode)) {
                    *out = maindata.player_group;
                    found = 1;
                }
            }
        }
        if (!found) {
            for (i = 0, enemy = enemy_for_check; i < GROUPS_PER_SIDE; i++, enemy++) {
                if (enemy->inactive)
                    continue;
                if (!secondary && (unsigned int)(enemy->move - 3) < 2)
                    continue;
                if (!primary && !can_target_on_field_scan(group, enemy->field_flags, mode))
                    continue;
                dx = group->target[0] - enemy->x;
                dz = group->target[1] - enemy->z;
                distance = dx * dx + dz * dz;
                if (primary) {
                    if (can_target_on_field(group, enemy->field_flags, mode) &&
                        distance < limit && check_influence(group, enemy, mode)) {
                        primary = 0;
                        nearest = limit;
                    }
                } else if (secondary && (unsigned int)(enemy->move - 3) >= 2 &&
                           distance < limit && check_influence(group, enemy, mode)) {
                    secondary = 0;
                    nearest = limit;
                }
                if (distance < nearest && check_influence(group, enemy, mode)) {
                    nearest = distance;
                    if (primary) {
                        *alternate = i;
                    } else {
                        *out = i;
                        found = 1;
                    }
                }
            }
        }
    }
    if (*alternate != NO_TARGET) {
        if (found) {
            *alternate = NO_TARGET;
        } else {
            int group_offset = *alternate * (int)sizeof(Group);
            int side_offset = side * (int)sizeof(group_info[0]);
            Group *candidate = (Group *)((u8 *)&group_info + (group_offset + side_offset));
            if (candidate->unit_slot < NO_UNIT_SLOT && !candidate->field_flags)
                *alternate = NO_TARGET;
            found = 1;
        }
    }
    return found;
}
