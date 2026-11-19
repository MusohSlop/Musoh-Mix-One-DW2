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
    const BattleGroupData *mine, *other;

    from[0] = group->x;
    from[2] = group->z;
    to[0] = group->targetX;
    to[2] = group->targetZ;
    get_direction(&group->direction, from, to);
    if (group->timer >= 240) {
    int enemy_army = enemy->army;
    int enemy_side = enemy->side;

    group->timer = 0;
    power = group->soldiers * 8 / 9;
    mine = group->data;
    other = enemy->data;
    diff = battle_army_morale(group->side * (int)sizeof(maindata.army[0]), group->army) / 100
         - battle_army_morale(enemy_side * (int)sizeof(maindata.army[0]), enemy_army) / 100;
    if (power < 2) {
        power = 2;
    }
    damage = power * (mine->attack * mine->attack) / (other->defense * other->defense);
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
    if (mine->rank == 3) {
        damage *= 3;
    } else if (mine->rank <= 4) {
        damage *= 2;
    }
    type = mine->type;
    if (type == 6) {
        damage *= 4;
    }
    if (other->type == 6) {
        damage *= 4;
    }
    if (type == 2 || type == 5 || type == 7 || type == 8) {
        damage /= 4;
    }
    type = other->type;
    if (type == 2 || type == 5 || type == 7 || type == 8) {
        damage /= 4;
    }
    if (other->rank < 5) {
        damage /= 8;
    }
    if (damage > 0) {
        enemy->life -= damage;
        if (other->move != 2 && other->move != 3) {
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
