typedef unsigned char u8;

typedef struct GroupData {
    u8 pad0[0xc];
    u8 attack;                  /* 0x0c */
    u8 defense;                 /* 0x0d */
    u8 pade[2];
    u8 rank;                    /* 0x10 */
    u8 move;                    /* 0x11 */
    u8 type;                    /* 0x12 */
    u8 appear;                  /* 0x13 */
} GroupData;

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
    GroupData *data;            /* 0x4c */
} Group;

typedef struct Army {
    u8 pad0[0x270];
    short morale;
    u8 pad272[0x1e];
} Army;
extern struct { Army army[2][12]; } maindata;

extern int get_direction(float *direction, float *from, float *to);
extern int rand(void);

void battle_algo(Group *group, Group *enemy)
{
    float from[4], to[4];
    int power, diff, damage, type;
    GroupData *mine, *other;

    from[0] = group->x;
    from[2] = group->z;
    to[0] = group->targetX;
    to[2] = group->targetZ;
    get_direction(&group->direction, from, to);
    if (group->timer >= 240) {
    power = group->soldiers * 8 / 9;
    group->timer = 0;
    other = enemy->data;
    mine = group->data;
    diff = (maindata.army[0] + group->army + group->side * 12)->morale / 100
         - (maindata.army[0] + enemy->army + enemy->side * 12)->morale / 100;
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
