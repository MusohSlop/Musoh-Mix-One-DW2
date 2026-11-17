/* get_replaydata: legacy slot-E draft, copy loops rewritten on the original structure. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {float values[16];} Matrix;
typedef struct {float values[4];} Vector;
typedef struct {
 char prefix[0x7ab0];
 Matrix matrices[54];Vector rotation[54],position[54];Matrix objects[54];float scale[54];
 int state,x,y,time,has_player,counts[2];
 int replay_index[2][12],leaders[2][12],indices[2][12],ranks[2][12],opponent[2][12];
 int stars[6][12],code[4][12],direction[4][12],power[6],flags[54],models[54];
} ReplayView;
typedef struct {u16 health[200];u8 point[200];int group,unknown,death,leave;char tail[40];} ReplayRecord;
typedef struct {ReplayRecord records[2][12];} MainData;
typedef struct {char prefix[4];u8 direction;char gap[5];u8 identity;char gap11[5];u8 special;char gap17[2];u8 type;} GroupState;
typedef struct {char prefix[76];GroupState *state;} Group;
extern ReplayView *cl0buf;
extern MainData maindata;
extern Group group_info[2][255];
extern void get_replaydata1(int,int),set_leader_index(int,int);
static inline Group *get_group(int side,int index){return (Group*)((char*)group_info+(side*sizeof(group_info[0])+index*sizeof(Group)));}
static inline int FirstPlayerRecord(void){
 int index=0;
 if(!get_group(0,maindata.records[0][0].group)->state->special)return 0;
again:
 if(++index>=11)return 11;
 if(get_group(0,maindata.records[0][index].group)->state->special)goto again;
 return index;
}
static inline int HasReplayRecord(int side,int index,ReplayRecord *record){
 int valid=1,first=11;
 if(!side)first=FirstPlayerRecord();
 if(side==0 && first<11 && index==11)valid=0;
 else if(record->group==255)valid=0;
 else if(!record->leave)valid=0;
 return valid;
}
static inline void CopyReplayRows(int from,int to){
 int side,index;
 for(side=0;side<2;++side){
  for(index=0;index<cl0buf->counts[side];++index)cl0buf->direction[to+side][index]=cl0buf->direction[from+side][index];
 }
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
   ReplayRecord *record=maindata.records[side];
   view=cl0buf;
   for(index=0;index<12;++index,++record){
    GroupState *state;
    int identity;
    if(!HasReplayRecord(side,index,record))continue;
    view->ranks[side][used]=0;
    view->replay_index[side][used]=index;
    view->opponent[side][used]=-1;
    state = ((Group *)((unsigned char *)&group_info
        + (record->group * (int)sizeof(Group) + side_offset)))->state;
    if(!state->special)view->has_player=1;
    state = ((Group *)((unsigned char *)&group_info
        + (record->group * (int)sizeof(Group) + side_offset)))->state;
    view->direction[side][used]=state->direction;
    identity=state->identity;
    if(record->death>0){
     view->ranks[side][used]=state->type==4?2:3;
    }else{
     int other=side^1,other_index,other_used=0;
     ReplayRecord *other_record=maindata.records[other];
     view->ranks[side][used]=5;
     for(other_index=0;other_index<12;++other_index,++other_record){
      if(!HasReplayRecord(other,other_index,other_record))continue;
      if(get_group(other,other_record->group)->state->identity==identity){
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
 CopyReplayStars(2,4);
 for(side=0;side<2;++side){
  int index;
  for(index=0;index<cl0buf->counts[side];++index)cl0buf->direction[side+2][index]=cl0buf->direction[side][index];
 }
 get_replaydata1(frame+1,0);
 CopyReplayCode(0,2);
 get_replaydata1(frame,1);
 CopyReplayStars(0,2);
 if(frame==0)CopyReplayStars(2,4);
 CopyReplayStars(4,0);
}
