typedef struct Leader {unsigned char pad[0x12],state;} Leader;
typedef struct RangeUnit {unsigned char pad[0x4c];Leader *leader;} RangeUnit;
typedef struct RangeTarget {unsigned char pad[0x4c],id;unsigned char pad2[0x153];unsigned char position[1];} RangeTarget;
extern void move_to_target_org(void*,void*,int);
void battle_algo_unit_range_over(RangeUnit*unit,void*context,RangeTarget*target){if(unit->leader->state!=4)move_to_target_org(context,target->position,target->id);}
