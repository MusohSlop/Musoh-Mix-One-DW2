#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
typedef unsigned char u8;
typedef unsigned short u16;

enum { NO_UNIT_GROUP = 145, NO_GROUP_INDEX = 255, PLAYER_UNIT_GROUP = 144 };

typedef struct {
    u8 pad0[6];
    u8 field_cell;
    u8 pad7[3];
    u8 character;
    u8 pad11[4];
    u8 leader, state;
    u8 pad17[2];
    u8 appearance;
} GroupDef;

typedef struct {
    float x, z;
    u8 pad8[22], cell[2], pad20[16];
    u8 side, mode, pad32, target, index, unit_slot, pad36[3], inactive;
    u8 pad3a[6];
    int points;
    u8 pad44[8];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GroupDef) data;
#else
    GroupDef *data;
#endif
} Group;

typedef union {
    struct { u8 actor, group; } ids;
    u16 packed;
} UnitTarget;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    u8 pad0[0x18];
    UnitTarget target;
    u8 pad1a[2];
    u8 dead, visible;
    u8 pad1e[82]; void *dw2_p70;
    unsigned int *status;
    u8 pad78[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; u8 dw2_pad78_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad78_8c_90[128]; void *dw2_p110[3]; u8 dw2_dw2_dw2_pad78_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_dw2_pad78_8c_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad78_8c_1a0[92]; void *dw2_p1fc; u8 dw2_pad78_200[28]; void *dw2_p21c; u8 dw2_pad78_220[48];
} Unit;
#else
typedef struct {
    u8 pad0[0x18];
    UnitTarget target;
    u8 pad1a[2];
    u8 dead, visible;
    u8 pad1e[0x74 - 0x1e];
    unsigned int *status;
    u8 pad78[0x250 - 0x78];
} Unit;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    Unit unit[9];
    u8 side, leader;
    short index;
    u8 pad14d4[8]; void *dw2_p14dc;
} UnitGroup;
#else
typedef struct {
    Unit unit[9];
    u8 side, leader;
    short index;
    u8 pad14d4[12];
} UnitGroup;
#endif

typedef struct {
    u8 pad[0x3e38];
    u8 player_group;
} MainData;

extern Group group_info[2][255];
extern u8 field_wall_data[33][33];
extern UnitGroup *unit_group;
extern MainData maindata;
extern int set_situation_data(int,int,int,float,float);
extern void change_player_service_point(int);

static inline Group *get_group(int side, int index)
{
    return &group_info[side][index];
}
static inline void decode_field_cell(const GroupDef *data, int *out)
{
    out[0] = data->field_cell >> 4;
    out[1] = data->field_cell & 15;
}

static inline Group *target_group(Group *group)
{
    Group *target;
    if (group->unit_slot < NO_UNIT_GROUP) {
        UnitGroup *units = &unit_group[DW2_SLOT(unit_group[DW2_SLOT(group->unit_slot)].unit[0].target.ids.group)];
        int index = units->index;
        if (index < NO_GROUP_INDEX)
            return get_group(units->side, index);
    }
    target = get_group(group->side ^ 1, group->target);
    return target;
}

static inline int target_is_down(Group *group)
{
    int result = 0;
    if (group->unit_slot < NO_UNIT_GROUP) {
        Unit *unit = &unit_group[DW2_SLOT(group->unit_slot)].unit[0];
        if (unit->dead && ((*unit->status & 64) || !unit->visible))
            result = 1;
    } else {
        result = group->inactive != 0;
    }
    if (result) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        int appearance = DW2_REL(group->data)->appearance;
#else
        int appearance = group->data->appearance;
#endif
        if (appearance == 1 || appearance == 2 || appearance == 4)
            result = 0;
    }
    return result;
}

static inline int targets_player(Group *group)
{
    int result;
    if (group->unit_slot < NO_UNIT_GROUP) {
        /* FAKEMATCH: a 64-bit copy of the packed target makes the movn condition DImode, so combine
           cannot fold result = 1 into an SImode store-flag and the li stays in this arm. */
        long packed = unit_group[DW2_SLOT(group->unit_slot)].unit[0].target.packed;
        result = 1;
        if (packed != (PLAYER_UNIT_GROUP << 8))
            result = 0;
    } else {
        result = group->target == maindata.player_group;
    }
    return result;
}

static inline int Clamp(int maximum, int value)
{
    int result = maximum;
    if (value <= maximum)
        result = value;
    return result;
}

void close_io_field(Group *self)
{
    int pos[2], mask, message, i, x, z;
    int has_target = 1;
    Group *group;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    decode_field_cell(DW2_REL(self->data), pos);
#else
    decode_field_cell(self->data, pos);
#endif
    if (self->side == 0) {
        mask = 16;
        message = 53;
    } else {
        mask = 32;
        message = 15;
    }
    field_wall_data[pos[0] * 2 + 1][pos[1] * 2 + 1] &= ~mask;
    x = pos[0];
    z = pos[1];

    group = group_info[self->side];
    for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (!group->inactive && DW2_REL(group->data)->state == 6 &&
#else
        if (!group->inactive && group->data->state == 6 &&
#endif
            group->cell[0] == x && group->cell[1] == z)
            group->mode = 4;
    }

    if (self->unit_slot < NO_UNIT_GROUP) {
        if (unit_group[DW2_SLOT(self->unit_slot)].unit[0].target.ids.group == NO_UNIT_GROUP)
            has_target = 0;
    } else if (self->target == NO_GROUP_INDEX) {
        has_target = 0;
    }
    if (has_target) {
        Group *message_target = target_group(self);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (DW2_REL(message_target->data)->state >= 5)
#else
        if (message_target->data->state >= 5)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            message_target = get_group(message_target->side, DW2_REL(message_target->data)->leader);
#else
            message_target = get_group(message_target->side, message_target->data->leader);
#endif

        if (!target_is_down(message_target)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            set_situation_data(message, DW2_REL(message_target->data)->character, 0, self->x, self->z);
#else
            set_situation_data(message, message_target->data->character, 0, self->x, self->z);
#endif
        }
        if (targets_player(self)) {
            change_player_service_point(100);
        } else {
            int opponent_side = self->side ^ 1;
            Group *opponent = get_group(opponent_side, self->target);
            Group *opponent_leader;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL(opponent->data)->state >= 5)
#else
            if (opponent->data->state >= 5)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                opponent_leader = get_group(opponent_side, DW2_REL(opponent->data)->leader);
#else
                opponent_leader = get_group(opponent_side, opponent->data->leader);
#endif
            else
                opponent_leader = opponent;
            opponent_leader->points = Clamp(99999, opponent_leader->points + 100);
        }
    }
}
