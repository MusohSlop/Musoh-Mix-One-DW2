typedef struct __attribute__((aligned(8))) Hit{float v[8];}Hit;
typedef struct Chara{Hit hit[9];unsigned char p[16];}Chara;
typedef struct Info{unsigned char p[0x26];unsigned char id;}Info;
typedef struct Attack{unsigned int p;unsigned short flags;unsigned char p1[2],mask;}Attack;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the unit's motion frame (021_frame.h's Frame) */
typedef struct Motion{unsigned char p[0x20];void*dw2_p20[3];Attack*attack;}Motion;
#else
typedef struct Motion{unsigned char p[0x2c];Attack*attack;}Motion;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the display model's weapon side from its range pointer (include/008_mdlview.h's MdlSide: 0xed0 a side) */
typedef struct Weapon{Hit*hit;void*p;int part;unsigned char p2[0xeb4 + (__SIZEOF_POINTER__ == 8 ? 8 : 0)];}Weapon;
#else
typedef struct Weapon{Hit*hit;unsigned int p;int part;unsigned char p2[0xeb4];}Weapon;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Part{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[128]; void *dw2_p80[3]; unsigned char dw2_p_8c[4];}Part;
#else
typedef struct Part{unsigned char p[0x90];}Part;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the display model (include/008_mdlview.h's MdlUnit layout) */
typedef struct Unit{char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[8];Info*info;Part*parts;void*dw2_p10[2];Motion*motion;void*dw2_p1c;unsigned char dw2_p2_20[0x10];char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_p2_30[0x3b0-0x30];char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_p2_3b0[0xeb0];Weapon weapon[2];}Unit;
#else
typedef struct Unit{unsigned char p[8];Info*info;Part*parts;unsigned char p1[8];Motion*motion;unsigned char p2[0x1244];Weapon weapon[2];}Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Player{unsigned char p[0x18];short x,z;unsigned char p2[4]; void *dw2_p20[3];Unit*unit;}Player;
#else
typedef struct Player{unsigned char p[0x18];short x,z;unsigned char p2[16];Unit*unit;}Player;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Cobj{unsigned char p[0]; void *dw2_p0[5]; unsigned char dw2_p_14[12];char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4];unsigned char p1[16];float min[4],max[4];}Cobj;
#else
typedef struct Cobj{unsigned char p[0x20];float pos[4];unsigned char p1[16];float min[4],max[4];}Cobj;
#endif
typedef struct Bobj{struct Bobj*next;Cobj*owner;unsigned char p[2],state,p1,x,z;}Bobj;
extern Player gPlayerData;extern Bobj*pBobjHead;extern signed char gHitPartID[];extern Chara gCharaParam[];
extern int abs(int);extern int check_hit_part(Part*,Hit*,float*,float);extern void SetBobjBroken(Bobj*);
void CheckHitBrokenObject(void)
{
    Hit copy;
    Hit *hits[2];
    int parts[2], i, x, z;
    Unit *u;
    Attack *a;
    Bobj *b, *head;
    float scale = 1.0f, height;

    x = gPlayerData.x;
    u = gPlayerData.unit;
    z = gPlayerData.z;
    a = u->motion->attack;
    if (a->flags & 0x1000)
        scale = 2.0f;
    head = pBobjHead;
    {
        Attack *attack = a;
        for (i = 0; i < 2; i++) {
            int kind = (attack->mask >> (i * 4)) & 15;
            if (kind == 1) {
                parts[i] = (u->weapon + i)->part;
                hits[i] = (u->weapon + i)->hit;
            } else if (kind) {
                hits[i] = &gCharaParam[u->info->id].hit[kind - 1];
                parts[i] = gHitPartID[kind - 1] + i;
            } else {
                hits[i] = 0;
            }
        }
    }
    for (b = head; b; b = b->next) {
        Cobj *c;
        int dx, dz;
        if (b->state != 1)
            continue;
        dx = abs(x - b->x);
        c = b->owner;
        if (dx >= 2)
            continue;
        dz = abs(z - b->z);
        if (dz >= 2)
            continue;
        height = c->max[1] - c->min[1];
        for (i = 0; i < 2; i++) {
            if (hits[i]) {
                copy = *hits[i];
                copy.v[3] *= scale;
                if (check_hit_part(&u->parts[parts[i]], &copy, c->pos, height)) {
                    SetBobjBroken(b);
                    break;
                }
            }
        }
    }
}
