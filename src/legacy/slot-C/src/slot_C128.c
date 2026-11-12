typedef unsigned long long u64;
typedef struct {unsigned char pad[0x13],state;} GroupData128;
typedef struct {u64 prefix[6];unsigned char side,pad31,flags,leader,index,unit,pad36,pad37,pad38,hidden,army;char gap[0x11];GroupData128*data;} Group128;
typedef struct {char prefix[0x15];unsigned char side;char gap[0x37];unsigned char army;char tail[0x202];} Unit128;
typedef struct {Unit128 unit[9];unsigned char side;char pad[11];GroupData128*data;} Units128;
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
    GroupData128 *data=target->data;newarmy=target->army;*target=*source;target->data=data;target->army=newarmy;data->state=0;target->side=other;target->pad37=0;target->pad38=255;
    if(target->unit<=144){Units128 *units=&unit_group[target->unit];units->side=other;units->data=target->data;{Unit128 *unit=units->unit;for(i=0;i<9;i++,unit++){unit->side=other;unit->army=newarmy;}}}
    scenario_kill_group_one(source);source->hidden=1;
    *((unsigned char*)source+0x26)=0;source->data->state=5;source->leader=255;changed=1;
   }else {target->hidden=1;*((unsigned char*)target+0x26)=0;target->data->state=0;source->data->state=0;}
  }
 }
 if(changed){__builtin_memcpy(&maindata.army[other][newarmy],&maindata.army[side][army],sizeof(Army128));maindata.army[side][army].inactive=1;maindata.army[side][army].flag=1;maindata.army[side][army].deadtime=maindata.time;maindata.army[other][newarmy].appeared=maindata.time;}
}
