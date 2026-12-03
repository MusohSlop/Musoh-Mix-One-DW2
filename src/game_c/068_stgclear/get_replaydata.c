#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define CL0_GROW 0x120 /* France: the Clear0 work area before the replay matrices is 288 B larger */
#elif DW2_REGION == DW2_REGION_DE
#define CL0_GROW 0x900 /* Germany: 2304 B larger */
#else
#define CL0_GROW 0
#endif
/* Preserve the displayed and sampled replay rows across frame updates. */
#include "042_maindata.h"
typedef float Matrix[4][4] __attribute__((aligned(16)));
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
 char prefix[0x7ab0 + CL0_GROW];
 Matrix matrices[54];Vector rotation[54],position[54];Matrix light_matrices[54];float scale[54];
 int state,x,y,time,has_player,counts[2];
 int replay_index[2][12],leader_font_slots[2][12],indices[2][12],ranks[2][12],opponent[2][12];
 int stars[6][12],code[4][12],direction[4][12],power[6],flags[54],models[54];
} ReplayView;
extern ReplayView *cl0buf;
extern void get_replaydata1(int,int),set_leader_index(int,int);

static inline GroupInfo *get_group(int side, int index)
{
 return (GroupInfo *)((unsigned char *)&group_info +
    (side * sizeof(group_info[0]) + index * sizeof(GroupInfo)));
}

static inline int HasReplayRecord(int side,int index){
 int valid=1,first=11;
 if(!side){
  int i=0;
  Army *p;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(!DW2_REL(get_group(0,maindata.army[0][0].leader)->data)->side)first=0;
#else
  if(!get_group(0,maindata.army[0][0].leader)->data->side)first=0;
#endif
  else{
   goto again;
   for(;;){
   again:
    ++i;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if(i<11){ p=&maindata.army[0][i]; if(DW2_REL(get_group(0,p->leader)->data)->side)continue; first=i; }
#else
    if(i<11){ p=&maindata.army[0][i]; if(get_group(0,p->leader)->data->side)continue; first=i; }
#endif
    break;
   }
  }
 }
 if(side==0 && first<11 && index==11)valid=0;
 else{
  Army *record=&maindata.army[side][index];
  if(record->leader==255)valid=0;
  else if(!record->deadtime)valid=0;
 }
 return valid;
}
static inline void CopyReplayCode(int from,int to){
 int side,index;
 for(side=0;side<2;++side){
  for(index=0;index<cl0buf->counts[side];++index)cl0buf->code[to+side][index]=cl0buf->code[from+side][index];
 }
}
static inline void CopyReplayStars(int from,int to){
 int side,index;
 for(side=0;side<2;++side){
  for(index=0;index<cl0buf->counts[side];++index)cl0buf->stars[to+side][index]=cl0buf->stars[from+side][index];
  cl0buf->power[to+side]=cl0buf->power[from+side];
 }
}
void get_replaydata(int frame){
 int side,index;
 if(frame==0){
  cl0buf->has_player=0;
  for(side=0;side<2;++side){
   int used=0;
   Army *record;
   for(index=0;index<12;++index){
    GroupInfo *group;
    int name_id;
    if(!HasReplayRecord(side,index))continue;
    record=&maindata.army[side][index];
    cl0buf->ranks[side][used]=0;
    cl0buf->replay_index[side][used]=index;
    cl0buf->opponent[side][used]=-1;
    group = &group_info[side][record->leader];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if(!DW2_REL(group->data)->side)cl0buf->has_player=1;
#else
    if(!group->data->side)cl0buf->has_player=1;
#endif
    /* The shared GroupData view leaves the facing byte at +0x04 unnamed. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    name_id=DW2_REL(group->data)->name;
#else
    name_id=group->data->name;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    cl0buf->direction[side][used]=DW2_REL(group->data)->pad0[4];
#else
    cl0buf->direction[side][used]=group->data->pad0[4];
#endif
    if(record->appeared>0){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
     if(DW2_REL(group->data)->appear==4)cl0buf->ranks[side][used]=2;
#else
     if(group->data->appear==4)cl0buf->ranks[side][used]=2;
#endif
     else cl0buf->ranks[side][used]=3;
    }else{
     int other=side^1,other_index,other_used=0;
     Army *other_record;
     cl0buf->ranks[side][used]=5;
     for(other_index=0;other_index<12;++other_index){
      if(!HasReplayRecord(other,other_index))continue;
      other_record=&maindata.army[other][other_index];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
      if(name_id==DW2_REL(get_group(other,other_record->leader)->data)->name){
#else
      if(name_id==get_group(other,other_record->leader)->data->name){
#endif
       cl0buf->opponent[other][other_used]=used;
       cl0buf->ranks[side][used]=4;
       break;
      }
      if(++other_used>=12)break;
     }
    }
    if(++used>=12)break;
   }
   cl0buf->counts[side]=used;
   set_leader_index(side,frame);
  }
 }
 /* Keep the previous stars and facing before reading the next cell sample. */
 CopyReplayStars(2,4);
 for(side=0;side<2;++side){
  for(index=0;index<cl0buf->counts[side];++index)cl0buf->direction[side+2][index]=cl0buf->direction[side][index];
 }
 /* Save the next cells before updating the models for the current frame. */
 get_replaydata1(frame+1,0);
 for(side=0;side<2;++side){
  for(index=0;index<cl0buf->counts[side];++index)cl0buf->code[side+2][index]=cl0buf->code[side][index];
 }
 get_replaydata1(frame,1);
 CopyReplayStars(0,2);
 if(frame==0)CopyReplayStars(2,4);
 CopyReplayStars(4,0);
}
