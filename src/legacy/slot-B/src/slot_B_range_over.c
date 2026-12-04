#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef struct Leader {unsigned char pad[0x12],state;} Leader;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct RangeUnit {unsigned char pad[0x4c];DW2_REL32(Leader) leader;} RangeUnit;
#else
typedef struct RangeUnit {unsigned char pad[0x4c];Leader *leader;} RangeUnit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct RangeTarget {unsigned char pad[0x4c],id;unsigned char pad2[__SIZEOF_POINTER__ == 8 ? 0x183 : 0x153];unsigned char position[1];} RangeTarget;   /* (64-bit: a unit, its frame at 0x50: pivot at 0x1d0) */
#else
typedef struct RangeTarget {unsigned char pad[0x4c],id;unsigned char pad2[0x153];unsigned char position[1];} RangeTarget;
#endif
extern void move_to_target_org(void*,void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void battle_algo_unit_range_over(RangeUnit*unit,void*context,RangeTarget*target){if(DW2_REL(unit->leader)->state!=4)move_to_target_org(context,target->position,target->id);}
#else
void battle_algo_unit_range_over(RangeUnit*unit,void*context,RangeTarget*target){if(unit->leader->state!=4)move_to_target_org(context,target->position,target->id);}
#endif
