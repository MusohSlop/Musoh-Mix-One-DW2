#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "ee_macros.h"
#include "region.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef struct {u32 flags;} UnitFlags;
typedef struct {char prefix[10];u8 packedFrame;} Animation;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the unit's ground, a collision object (040_cobcon.h Cobject): its flags at 0x2a on x86-64 */
typedef struct {char prefix[__SIZEOF_POINTER__ == 8 ? 0x2a : 22];u16 flags;} UnitItem;
#else
typedef struct {char prefix[22];u16 flags;} UnitItem;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: every pointer of the unit a pointer member and its 64-bit alignments, as in every view of it (m64_views.py) */
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 char p00[8];signed char cell[2];u8 block[2];char p0c[8];u8 index,p15,mode,p17,targetUnit,targetGroup,p1a,kind,inactive,dying;char p1e[3];u8 flags;
 char p22[6];u8 weapon;char p29[3];u8 followRange;char p2d[15];float distance,targetAngle;char p44[8];u8 movement;char p4d[3];float frame;
 char p54[28];void*dw2_p70;UnitFlags*behavior;void*dw2_p78;Animation*animation;void*dw2_p80,*dw2_p84,*dw2_p88;short motion;char p8e[2];
 char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char p90[4];float angle;char p98[8];float position[4];
 char pb0[96]; void *dw2_p110[3]; char dw2_pb0_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pb0_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float referencePosition[4];
 char p1b0[0x30];u8 hidden;char p1e1[3];u32 action;char p1e8[4];short keyX,keyY;char p1f0[12];UnitItem*item;char p200[0x1c];void*dw2_p21c;char p220[0x30];
}Unit;
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Unit units[9];u8 side,leader;char tail[10];void*dw2_p14dc;}UnitGroup;
#else
typedef struct Unit{
 char p00[8];signed char cell[2];u8 block[2];char p0c[8];u8 index,p15,mode,p17,targetUnit,targetGroup,p1a,kind,inactive,dying;char p1e[3];u8 flags;
 char p22[6];u8 weapon;char p29[3];u8 followRange;char p2d[15];float distance,targetAngle;char p44[8];u8 movement;char p4d[3];float frame;
 char p54[32];UnitFlags*behavior;char p78[4];Animation*animation;char p80[12];short motion;char p8e[6];float angle;char p98[8];float position[4];
 char pb0[0xf0];float referencePosition[4];char p1b0[0x30];u8 hidden;char p1e1[3];u32 action;char p1e8[4];short keyX,keyY;char p1f0[12];UnitItem*item;char p200[0x50];
}Unit;
typedef struct {Unit units[9];u8 side,leader;char tail[14];}UnitGroup;
#endif
typedef struct {char prefix[0x36];u8 movement;char tail[25];}GroupInfo;
typedef struct {char prefix[0x3e64];int frame;}MainData;
extern MainData maindata;extern UnitGroup*unit_group;extern u16 unit_attack_range[];extern int tmp_key_x,tmp_key_y;
extern void player_guard_warp(Unit*),SetDispList(Unit*,int),unit_use_item(Unit*),leader_algo(GroupInfo*,Unit*,UnitGroup*),slave_algo(GroupInfo*,Unit*,UnitGroup*),set_damage(Unit*,Unit*),rotate_force(Unit*),stop_cavarly(Unit*,UnitGroup*,GroupInfo*);
extern int bInViewVolumeXZ(float*),check_can_action(Unit*),fptosi(float);
#if DW2_REGION >= DW2_REGION_US
/* US: the unit's 5000-unit map cell and 1000-unit block from its position */
static __inline__ void unit_cell(Unit*unit){int x=fptosi(unit->position[0]),z;unit->cell[0]=x/5000;z=fptosi(unit->position[2]);unit->cell[1]=z/5000;unit->block[0]=x/1000;unit->block[1]=z/1000;}
#define UNIT_MOTION_CLEARS(unit) ((u16)((unit)->motion-79)<24)
#define UNIT_MOTION_STOPS(unit) ((u16)((unit)->motion-103)<6)
#else
#define UNIT_MOTION_CLEARS(unit) 1
#define UNIT_MOTION_STOPS(unit) ((unsigned)((u16)(unit)->motion-103)<6)
#endif
void unit_algo_one(Unit*unit,GroupInfo*info,UnitGroup*group){
 int view;
 if(!unit->inactive){
  if(unit->kind==144&&unit->index)player_guard_warp(unit);
  if(!unit->hidden){view=bInViewVolumeXZ(unit->position);if(view)SetDispList(unit,view);}
  unit_use_item(unit);
  if((unit->kind+unit->index)%8==maindata.frame%8){
   unit->flags&=127;
   if(info->movement){if(unit->item&&(unit->item->flags&8))unit->movement=2;else unit->movement=1;}
   if(group->leader!=unit->index){
    Unit*leader=&group->units[group->leader];float dx=leader->referencePosition[0]-unit->referencePosition[0];float dz=leader->referencePosition[2]-unit->referencePosition[2];float distance=dx*dx+dz*dz;
    switch(unit->followRange){case 0:if(distance>640000.0f)unit->followRange=1;break;case 1:if(distance<640000.0f)unit->followRange=0;else if(distance>2250000.0f)unit->followRange=2;break;case 2:if(distance<1690000.0f)unit->followRange=1;break;}
   }else unit->followRange=0;
   if(check_can_action(unit)){
    if(unit->mode==4){tmp_key_x=unit->keyX;tmp_key_y=unit->keyY;}
    unit->keyX=0;unit->keyY=0;unit->action=0;
    if(unit->index==group->leader)leader_algo(info,unit,group);else slave_algo(info,unit,group);
   }
#if DW2_REGION >= DW2_REGION_US
   else unit_cell(unit); /* US: a unit that cannot act still refreshes its map cell */
#endif
   if(unit->motion>=128){
    int phase=unit->animation->packedFrame>>3;
    if(phase==fptosi(unit->frame)/8&&unit->mode!=2&&unit->mode!=3){
     float range=unit_attack_range[unit->weapon];
     if(unit->distance<=range*range&&sdk_abs(unit->targetAngle-unit->angle)<0.7853981852531433f&&MOD_IF(MOD_ON(ANTI_AIR_FIX)||MOD_ON(AGGRESSIVE_AI),unit->targetGroup<=144,0)&&unit->targetUnit<9){   /* ANTI AIR FIX (0x23b1c4) */
      Unit*target=&unit_group[DW2_SLOT(unit->targetGroup)].units[unit->targetUnit];
      if((!unit->hidden||!target->hidden)&&(!target->inactive||target->dying)&&!(target->behavior->flags&0x2000))set_damage(unit,target);
     }
    }
   }
   if(unit->motion==11||(unit->motion==12&&unit->frame<0.0f))unit->action|=0x8000;
  }else{
   if(unit->mode==4){tmp_key_x=unit->keyX;tmp_key_y=unit->keyY;}
   rotate_force(unit);stop_cavarly(unit,group,info);
   if(unit->motion==11||(unit->motion==12&&unit->frame<0.0f))unit->action|=0x8000;
   else if((unit->action&0x8020)&&UNIT_MOTION_CLEARS(unit))unit->action=0;
   if(UNIT_MOTION_STOPS(unit))unit->action=0;
  }
 }else{
#if DW2_REGION >= DW2_REGION_US
  unit_cell(unit);
#endif
  unit->keyX=0;unit->keyY=0;unit->action=0;
  if(unit->dying&&!unit->hidden){view=bInViewVolumeXZ(unit->position);if(view)SetDispList(unit,view);}
 }
}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the PS2 sizes on 32 bits; on 64 bits the sizes every full view of the unit and its group has */
typedef char check_unit_size[(sizeof(Unit)==(sizeof(void*)==4?0x250:0x290))?1:-1];
typedef char check_group_size[(sizeof(UnitGroup)==(sizeof(void*)==4?0x14e0:0x1730))?1:-1];
#else
typedef char check_unit_size[(sizeof(Unit)==0x250)?1:-1];
typedef char check_group_size[(sizeof(UnitGroup)==0x14e0)?1:-1];
#endif
