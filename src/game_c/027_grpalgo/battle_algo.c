#include "region.h"
#include "042_maindata.h"

typedef unsigned char u8;

typedef struct BattleGroupData {
    u8 pad0[0xc];
    u8 attack;                  /* 0x0c */
    u8 defense;                 /* 0x0d */
    u8 pade[2];
    u8 rank;                    /* 0x10 */
    u8 move;                    /* 0x11 */
    u8 type;                    /* 0x12 */
    u8 appear;                  /* 0x13 */
    u8 tail[0x20 - 0x14];
} BattleGroupData;

typedef struct Group {
    float x, z, targetX, targetZ;
    char pad10[8];
    float direction;            /* 0x18 */
    char pad1c[10];
    u8 soldiers;                /* 0x26 */
    u8 pad27;
    unsigned short damage;      /* 0x28 */
    char pad2a[4];
    short life;                 /* 0x2e */
    u8 side;                    /* 0x30 */
    u8 state;                   /* 0x31 */
    u8 pad32;
    u8 attacker;                /* 0x33 */
    u8 index;                   /* 0x34 */
    u8 pad35[5];
    u8 army;                    /* 0x3a */
    u8 pad3b;
    short timer;                /* 0x3c */
    char pad3e[14];
    BattleGroupData *data;      /* 0x4c */
} Group;

extern int get_direction(float *direction, float *from, float *to);

void battle_algo(Group *group, Group *enemy)
{
    float from[4], to[4];
    float target[2]; /* FAKEMATCH: unused; keeps the 112-byte frame (move_to_target has the same local, used) */
    int power, diff, damage, type;

    from[0] = group->x;
    from[2] = group->z;
    to[0] = group->targetX;
    to[2] = group->targetZ;
    get_direction(&group->direction, from, to);
#if DW2_REGION >= DW2_REGION_EU
    if (group->timer >= 200) {
#else
    if (group->timer >= 240) {
#endif
        Army *mine, *other;
        mine = &maindata.army[group->side][group->army];
        other = &maindata.army[enemy->side][enemy->army];
        group->timer = 0;
        power = group->soldiers * 8 / 9;
        if (power < 2) power = 2;
        damage = power * (group->data->attack * group->data->attack) / (enemy->data->defense * enemy->data->defense);
        diff = mine->morale / 100 - other->morale / 100;
        if (diff < -2) {
            damage = 0;
        } else {
            if (diff == -2) {
            } else if (diff == -1) {
                damage *= 2;
            } else if (diff == 0) {
                damage *= 4;
            } else if (diff == 1) {
                damage *= 8;
            } else if (diff == 2) {
                damage *= 16;
            } else if (diff == 3) {
                damage *= 32;
            } else {
                damage *= 48;
            }
        }
        if (group->data->rank == 3) {
            damage *= 3;
        } else if (group->data->rank <= 4) {
            damage *= 2;
        }
        if (group->data->type == 6) {
            damage *= 4;
        }
        if (enemy->data->type == 6) {
            damage *= 4;
        }
        if (group->data->type == 2 || group->data->type == 5 || group->data->type == 7 || group->data->type == 8) {
            damage /= 4;
        }
        type = enemy->data->type;
        if (type == 2 || type == 5 || type == 7 || type == 8) {
            damage /= 4;
        }
        if (enemy->data->rank < 5) {
            damage /= 8;
        }
        if (damage > 0) {
            enemy->life -= damage;
            if (enemy->data->move != 2 && enemy->data->move != 3) {
                enemy->damage += damage;
            }
            if (enemy->life <= 0 || (rand() & 1)) {
                enemy->attacker = group->index;
            }
            if (enemy->data->appear == 3 && enemy->state == 0) {
                enemy->state = 2;
                enemy->attacker = group->index;
            }
        }
    } else {
        group->timer += 4;
    }
}
