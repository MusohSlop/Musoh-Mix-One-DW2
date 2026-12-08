#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned long long u64;
typedef struct {unsigned char pad[0x13],state;} GroupData128;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {u64 prefix[6];unsigned char side,pad31,flags,leader,index,unit,pad36,pad37,pad38,hidden,army;char gap[0x11];DW2_REL32(GroupData128) data;} Group128;
#else
typedef struct {u64 prefix[6];unsigned char side,pad31,flags,leader,index,unit,pad36,pad37,pad38,hidden,army;char gap[0x11];GroupData128*data;} Group128;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char prefix[0x15];unsigned char side;char gap[0x37];unsigned char army;char tail[34]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; char dw2_tail_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_tail_90[128]; void *dw2_p110[3]; char dw2_dw2_tail_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_tail_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_tail_1a0[92]; void *dw2_p1fc; char dw2_tail_200[28]; void *dw2_p21c; char dw2_tail_220[48];} Unit128;
#else
typedef struct {char prefix[0x15];unsigned char side;char gap[0x37];unsigned char army;char tail[0x202];} Unit128;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Unit128 unit[9];unsigned char side;char pad[11];GroupData128*data;} Units128;
#else
typedef struct {Unit128 unit[9];unsigned char side;char pad[11];GroupData128*data;} Units128;
#endif
typedef struct {u64 prefix[0x4c];int appeared,deadtime;char gap[8];short flag;unsigned char inactive;char tail[0x1d];} Army128;
extern Group128 group_info[2][255];
extern Units128 *unit_group;
extern struct {Army128 army[2][12];char gap[0xb8];unsigned char leader;char pad[0x2b];int time;} maindata;
extern void scenario_kill_group_one(Group128*);
void scenario_treason(int side,int army)
{
 int other=side^1,i,changed=0,newarmy=0;
 Group128 *source=group_info[side],*target=group_info[other];
 for(i=0;i<255;i++,source++,target++){
  if(source->army==army&&i!=maindata.leader){
   if(!source->hidden){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    GroupData128 *data=DW2_REL(target->data);newarmy=target->army;*target=*source;DW2_SLOT_SET(target->unit,DW2_SLOT(source->unit));DW2_REL_SET(target->data,data);target->army=newarmy;data->state=0;target->side=other;target->pad37=0;target->pad38=255;
#else
    GroupData128 *data=target->data;newarmy=target->army;*target=*source;target->data=data;target->army=newarmy;data->state=0;target->side=other;target->pad37=0;target->pad38=255;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if(target->unit<=144){Units128 *units=&unit_group[DW2_SLOT(target->unit)];units->side=other;units->data=DW2_REL(target->data);{Unit128 *unit=units->unit;for(i=0;i<9;i++,unit++){unit->side=other;unit->army=newarmy;}}}
#else
    if(target->unit<=144){Units128 *units=&unit_group[target->unit];units->side=other;units->data=target->data;{Unit128 *unit=units->unit;for(i=0;i<9;i++,unit++){unit->side=other;unit->army=newarmy;}}}
#endif
    scenario_kill_group_one(source);source->hidden=1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    *((unsigned char*)source+0x26)=0;DW2_REL(source->data)->state=5;source->leader=255;changed=1;
#else
    *((unsigned char*)source+0x26)=0;source->data->state=5;source->leader=255;changed=1;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   }else {target->hidden=1;*((unsigned char*)target+0x26)=0;DW2_REL(target->data)->state=0;DW2_REL(source->data)->state=0;}
#else
   }else {target->hidden=1;*((unsigned char*)target+0x26)=0;target->data->state=0;source->data->state=0;}
#endif
  }
 }
 if(changed){__builtin_memcpy(&maindata.army[other][newarmy],&maindata.army[side][army],sizeof(Army128));maindata.army[side][army].inactive=1;maindata.army[side][army].flag=1;maindata.army[side][army].deadtime=maindata.time;maindata.army[other][newarmy].appeared=maindata.time;}
}
