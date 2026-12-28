#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_field_layout.h"
typedef struct UnitTarget {
    unsigned char prefix[0x14];
    unsigned char field_14;         /* member index */
    unsigned char pad15[3];
    unsigned char field_18, field_19; /* target member and group slot */
    unsigned char field_1a, field_1b; /* mode and own group slot */
    unsigned char pad1c[0x70 - 0x1c];
    Dw2FieldMemberBody body;
    Dw2FieldMember followers[DW2_FIELD_MEMBERS - 1];
    unsigned char side, leader_slot;
    short leader;                   /* group_info index */
    short inactive;
    unsigned char pad14d6[6];
    void *data;
} UnitTarget;
DW2_FIELD_GROUP_VIEW(UnitTarget);
DW2_FIELD_CHECK(TargetSlot, DW2_FIELD_OFFSET(UnitTarget, field_1b, 0x1b, 0x1b));
DW2_FIELD_CHECK(TargetGroupIndex, DW2_FIELD_OFFSET(UnitTarget, leader, 0x14d2, 0x1712));
#else
typedef struct UnitTarget {unsigned char unknown0[0x14];unsigned char field_14;unsigned char unknown1[3];unsigned char field_18,field_19,field_1a,field_1b;unsigned char unknown2[0x14b6];short leader;unsigned char unknown_tail[12];} UnitTarget;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct MainTarget {unsigned char unknown[0x3e30];int dw2_player_off;unsigned char unknown1[8];int target_leader;unsigned char unknown_tail[0x60];} MainTarget;   /* dw2_player_off: DW2_MAIN_UNIT */
extern MainTarget maindata;
extern UnitTarget *unit_group;
void set_player_target(UnitTarget *unit){DW2_SLOT_SET(DW2_MAIN_UNIT(UnitTarget,maindata.dw2_player_off)->field_19,DW2_SLOT(unit->field_1b));DW2_MAIN_UNIT(UnitTarget,maindata.dw2_player_off)->field_18=unit->field_14;maindata.target_leader=unit_group[DW2_SLOT(unit->field_1b)].leader;}
#else
typedef struct MainTarget {unsigned char unknown[0x3e30];UnitTarget *target;unsigned char unknown1[8];int target_leader;unsigned char unknown_tail[0x60];} MainTarget;
extern MainTarget maindata;
extern UnitTarget *unit_group;
void set_player_target(UnitTarget *unit){maindata.target->field_19=unit->field_1b;maindata.target->field_18=unit->field_14;maindata.target_leader=unit_group[unit->field_1b].leader;}
#endif
