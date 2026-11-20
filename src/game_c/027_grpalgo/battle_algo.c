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

static __inline__ short battle_army_morale(int side_stride, int army)
{
    int army_stride = army * (int)sizeof(Army);
    const unsigned char *entry = (const unsigned char *)&maindata.army + army_stride;

    return ((const Army *)(entry + side_stride))->morale;
}

void battle_algo(Group *group, Group *enemy)
{
    float from[4], to[4];
    int power, diff, damage, type;

    from[0] = group->x;
    from[2] = group->z;
    to[0] = group->targetX;
    to[2] = group->targetZ;
    get_direction(&group->direction, from, to);
    if (group->timer >= 240) {
    int enemy_army = enemy->army;
    int enemy_side = enemy->side;
    u8 side;

    group->timer = 0;
    power = group->soldiers * 8 / 9;
    side = group->side;
    diff = 100;
    diff = -(battle_army_morale(enemy_side * (int)sizeof(maindata.army[0]), enemy_army) / 100) + battle_army_morale(side * (int)sizeof(maindata.army[0]), group->army) / diff;
    if (power < 2) power = 2;
    damage = (group->data->attack * group->data->attack) * power / (enemy->data->defense * enemy->data->defense);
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
