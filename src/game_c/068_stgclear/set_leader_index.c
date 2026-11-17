typedef unsigned short u16;
typedef unsigned char u8;
typedef float ReplayVector[4] __attribute__((aligned(16)));
typedef float ReplayMatrix[4][4] __attribute__((aligned(16)));

struct Clear0 {
    char prefix[0x7ab0];
    ReplayMatrix matrix[54];
    ReplayVector rotation[54], position[54];
    ReplayMatrix light_matrix[54];
    float scale[54];
    int state, x, y, time, has_player, counts[2];
    int replay_index[2][12], leaders[2][12], indices[2][12];
};
struct ReplayRecord {
    u16 health[200];
    u8 point[200];
    int group_id, unknown, death, leave;
    char tail[40];
};
struct MainData {
    struct ReplayRecord groups[2][12];
    char pad[184];
    u8 leader;
};
struct UnitInfo {
    char pad[16];
    u8 special;
    char pad1[2];
    u8 type;
};
struct GroupInfo {
    char pad[76];
    struct UnitInfo *unit;
};

extern struct Clear0 *cl0buf;
extern struct MainData maindata;
extern struct GroupInfo group_info[2][255];

static inline struct GroupInfo *get_group(int side, int index)
{
    return (struct GroupInfo *)((unsigned char *)&group_info +
        (side * sizeof(group_info[0]) + index * sizeof(struct GroupInfo)));
}

void set_leader_index(int army, int time)
{
    int count = 0, i = 0, j = 0;

    for (; i < cl0buf->counts[army];) {
        struct ReplayRecord *record = &maindata.groups[army][cl0buf->replay_index[army][i]];
        cl0buf->indices[army][i] = -1;
        if (army != 1) {
            if (!get_group(army, record->group_id)->unit->special && maindata.leader >= 251)
                goto next;
            if (cl0buf->replay_index[army][i] >= 11)
                goto next;
        }
        if (record->death / 1800 <= time && get_group(army, record->group_id)->unit->type != 4)
            cl0buf->indices[army][i] = count++;
    next:
        i++;
        if (++j >= 12)
            break;
    }
    cl0buf->counts[army] = j;
}
