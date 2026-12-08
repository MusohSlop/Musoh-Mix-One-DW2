#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
typedef unsigned char u8;
extern u8 maindata[],*unit_group,group_info[];
extern int abs(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* p + 76: the group's Def (DW2_REL32 on x86-64); a unit group is 0x1730 bytes on x86-64 and its leader's status
   pointer (the unit's 0x74) at 0x78 (unit_algo_one.c's UnitGroup and Unit) */
#define DW2_GROUP_BYTES (__SIZEOF_POINTER__ == 8 ? 0x1730 : 5344)
#define DW2_UNIT_STATUS (__SIZEOF_POINTER__ == 8 ? 0x78 : 116)
int check_dead_for_leader(u8*p){int result;if(p[53]<145)result=unit_group[DW2_SLOT(p[53])*DW2_GROUP_BYTES+28]!=0;else result=p[57]!=0;if(result){u8*q=DW2_REL_AT(u8,p+76);int kind=q[19];if(kind==1||kind==2||kind==4)result=0;}return result;}
int check_dead_for_leader_down(u8*p){int result=0;if(p[53]<145){u8*q=unit_group+DW2_SLOT(p[53])*DW2_GROUP_BYTES;if(q[28]){unsigned int*r=*(unsigned int**)(q+DW2_UNIT_STATUS);if((*r&64)||q[29]==0)result=1;}}else result=p[57]!=0;if(result){u8*q=DW2_REL_AT(u8,p+76);int kind=q[19];if(kind==1||kind==2||kind==4)result=0;}return result;}
#else
int check_dead_for_leader(u8*p){int result;if(p[53]<145)result=unit_group[p[53]*5344+28]!=0;else result=p[57]!=0;if(result){u8*q=*(u8**)(p+76);int kind=q[19];if(kind==1||kind==2||kind==4)result=0;}return result;}
int check_dead_for_leader_down(u8*p){int result=0;if(p[53]<145){u8*q=unit_group+p[53]*5344;if(q[28]){unsigned int*r=*(unsigned int**)(q+116);if((*r&64)||q[29]==0)result=1;}}else result=p[57]!=0;if(result){u8*q=*(u8**)(p+76);int kind=q[19];if(kind==1||kind==2||kind==4)result=0;}return result;}
#endif
