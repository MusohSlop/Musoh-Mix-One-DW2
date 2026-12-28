#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_field_layout.h"
typedef struct {
    Dw2FieldMember members[DW2_FIELD_MEMBERS];
    unsigned char side, leader;
    short a;                        /* group_info index */
    short b;                        /* inactive flag */
    unsigned char pad14d6[6];
    void *data;
} Group;
DW2_FIELD_GROUP_VIEW(Group);
DW2_FIELD_CHECK(InitGroupIndex, DW2_FIELD_OFFSET(Group, a, 0x14d2, 0x1712));
DW2_FIELD_CHECK(InitGroupInactive, DW2_FIELD_OFFSET(Group, b, 0x14d4, 0x1714));
#else
typedef struct { char pad[5330]; short a; short b; char pad2[10]; } Group;
#endif
extern Group *unit_group;
void init_unit_group(void){int i;for(i=0;i<DW2_FIELD_SLOTS;i++){unit_group[i].a=255;unit_group[i].b=1;}}
