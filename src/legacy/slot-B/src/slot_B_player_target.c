typedef struct UnitTarget {unsigned char unknown0[0x14];unsigned char field_14;unsigned char unknown1[3];unsigned char field_18,field_19,field_1a,field_1b;unsigned char unknown2[0x14b6];short leader;unsigned char unknown_tail[12];} UnitTarget;
typedef struct MainTarget {unsigned char unknown[0x3e30];UnitTarget *target;unsigned char unknown1[8];int target_leader;unsigned char unknown_tail[0x60];} MainTarget;
extern MainTarget maindata;
extern UnitTarget *unit_group;
void set_player_target(UnitTarget *unit){maindata.target->field_19=unit->field_1b;maindata.target->field_18=unit->field_14;maindata.target_leader=unit_group[unit->field_1b].leader;}
