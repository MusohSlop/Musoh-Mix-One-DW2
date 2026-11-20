/* Preserve the displayed and sampled replay rows across frame updates. */
#include "042_maindata.h"
typedef float Matrix[4][4] __attribute__((aligned(16)));
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
 char prefix[0x7ab0];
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

static inline int HasReplayRecord(int side,int index,Army *record){
 int valid=1,first=11;
 if(!side){
  int i=0;
  Army *p;
  if(!get_group(0,maindata.army[0][0].leader)->data->side)first=0;
  else{
   goto again;
   for(;;){
   again:
    ++i; p=&maindata.army[0][i];
    if(i<11){ if(get_group(0,p->leader)->data->side)continue; first=i; }
    break;
   }
  }
 }
 if(side==0 && first<11 && index==11)valid=0;
 else if(record->leader==255)valid=0;
 else if(!record->deadtime)valid=0;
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
 int side;
 ReplayView *view;
 if(frame==0){
  cl0buf->has_player=0;
  for(side=0;side<2;++side){
   int index,used=0;
   int side_offset = side * (int)sizeof(group_info[0]);
   Army *record=maindata.army[side];
   view=cl0buf;
   for(index=0;index<12;++index,++record){
    GroupInfo *group;
    GroupData *definition;
    int name_id;
    if(!HasReplayRecord(side,index,record))continue;
    view->ranks[side][used]=0;
    view->replay_index[side][used]=index;
    view->opponent[side][used]=-1;
    group = &group_info[0][record->leader];
    group = (GroupInfo *)((unsigned char *)group + side_offset);
    if(!group->data->side)view->has_player=1;
    definition = group->data;
    /* The shared GroupData view leaves the facing byte at +0x04 unnamed. */
    name_id=definition->name;
    view->direction[side][used]=definition->pad0[4];
    if(record->appeared>0){
     if(definition->appear==4)view->ranks[side][used]=2;
     else view->ranks[side][used]=3;
    }else{
     int other=side^1,other_index,other_used=0;
     Army *other_record;
     view->ranks[side][used]=5;
     for(other_index=0;other_index<12;++other_index){
      other_record=&maindata.army[other][other_index];
      if(!HasReplayRecord(other,other_index,other_record))continue;
      if(get_group(other,other_record->leader)->data->name==name_id){
       view->opponent[other][other_used]=used;
       view->ranks[side][used]=4;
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
  int index;
  for(index=0;index<cl0buf->counts[side];++index)cl0buf->direction[side+2][index]=cl0buf->direction[side][index];
 }
 /* Save the next cells before updating the models for the current frame. */
 get_replaydata1(frame+1,0);
 for(side=0;side<2;++side){
  int index;
  for(index=0;index<cl0buf->counts[side];++index)cl0buf->code[side+2][index]=cl0buf->code[side][index];
 }
 get_replaydata1(frame,1);
 CopyReplayStars(0,2);
 if(frame==0)CopyReplayStars(2,4);
 CopyReplayStars(4,0);
}
