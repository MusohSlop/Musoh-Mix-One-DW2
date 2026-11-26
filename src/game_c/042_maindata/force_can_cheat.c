#include "region.h"
typedef struct GameStatusFlags {
    unsigned char reserved_0000[0x1e1c];
    int field_1e1c;
    int field_1e20;
    int field_1e24;
    int field_1e28;
    int field_1e2c;
    int field_1e30;
    unsigned char reserved_1e34[0x16c];
} GameStatusFlags;
typedef struct MainDataFlags {
    unsigned char reserved_0000[0x3e9c];
#if DW2_REGION >= DW2_REGION_US
    unsigned short continued;       /* 0x3e9c US: the stage resumes from a continue save */
    unsigned short can_cheat;       /* 0x3e9e US (sh) */
#else
    int can_cheat;
#endif
} MainDataFlags;
extern GameStatusFlags gstatus;
extern MainDataFlags maindata;
void force_can_play_char(void) { gstatus.field_1e2c = 1; gstatus.field_1e24 = 1; }
void force_can_play_stage(void) { gstatus.field_1e30 = 1; }
void force_can_use_sound(void) { gstatus.field_1e1c = 1; }
void force_can_select_force(void) { gstatus.field_1e24 = 1; }
void force_can_use_op_edit(void) { gstatus.field_1e20 = 1; }
void force_can_cheat(void) { maindata.can_cheat = 1; }
void init_can_cheat(void) { maindata.can_cheat = 0; }
