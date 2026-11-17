typedef struct {
    int capacity, level, skill;
    int hp, attack, defense;
} MemberGrades;

typedef struct {
    char pad[0x3e10];
    MemberGrades member;
    int experience_level;
} MainData;

typedef struct {
    int hp, attack, defense;
} CombatStats;

typedef struct {
    char pad[0x1ad0];
    int exp, count, total_exp, countcopy;
    int text_ids[2], name_id, button;
    int level, skill, member_class, ranking;
    CombatStats previous, member;
} ClearState;

typedef struct {
    unsigned char name_id;
    unsigned char attributes[2];
} MemberLevel;

extern MainData maindata;
extern ClearState *cl2buf;
extern MemberLevel mem_lev_to[4];
extern int mem_lev_up(int);
extern void g_IntMinMaxClip(int *, int, int);

static __inline__ int update_value(int *target, int value)
{
    int old = *target;
    *target = value;
    return old != value;
}

int stgclear2_set_go_param(int changed)
{
    int value, old;

    mem_lev_up(cl2buf->exp);
    cl2buf->member_class = maindata.member.capacity;
    g_IntMinMaxClip(&cl2buf->member_class, 0, 3);
    value = cl2buf->member_class * 2 + 2;
    g_IntMinMaxClip(&value, 2, 9);

    old = cl2buf->count;
    if ((cl2buf->countcopy = cl2buf->count = value) != old)
        changed = 1;
    if (update_value(&cl2buf->level, maindata.member.level))
        changed = 1;

    value = mem_lev_to[cl2buf->level].name_id;
    {
        int ranking = mem_lev_to[2].name_id < value;
        ranking += mem_lev_to[1].name_id < value;
        ranking += mem_lev_to[3].name_id < value;
        cl2buf->ranking = ranking;
    }
    {
        int base_hp = cl2buf->level * 10 + 150;
        if (update_value(&cl2buf->skill, maindata.member.skill))
            changed = 1;
        cl2buf->member.hp = maindata.member.hp * 30 + base_hp;
    }
    cl2buf->member.attack = 80 + maindata.member.attack * 30;
    cl2buf->member.defense = 80 + maindata.member.defense * 30;

    g_IntMinMaxClip(&cl2buf->member.hp, 0, 400);
    g_IntMinMaxClip(&cl2buf->member.attack, 0, 255);
    g_IntMinMaxClip(&cl2buf->member.defense, 0, 255);
    return changed;
}
