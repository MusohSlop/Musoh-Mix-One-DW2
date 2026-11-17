#include "ee_macros.h"
#include "036_collisionf.h"

typedef struct LineSweepSegment {
    CVec4 vertices[2];
    CVec4 plane;
} LineSweepSegment;

static __inline__ void normalize_segment(float *direction,const float *to,const float *from) {
 CVec4 delta;
 ee_vsub_xyzw(delta,to,from);
 sceVu0Normalize(direction,delta);
}
#define UPDATE_DIRECTION() do { ee_copy16(to,position); normalize_segment(direction,to,from); } while(0)
int SearchLine(float *position,float *normal,LineSelection *selection,const float *from,float *to,int part) {
 CVec4 direction;
 LineData *data=selection->data;
 int total=data->count;
 short first=selection->first,count=selection->count;
 unsigned short available=selection->count;
 const LineSweepSegment *line;
 int last,index,i,result;
 if(selection->mode!=1){
  switch(part){
   case 0:count=selection->start;break;
   case 1:
    if(selection->mode==2)count=available-selection->start;
    else count=selection->end-selection->start;
    first+=selection->start;
    break;
   case 2:first+=selection->end;count=available-selection->end;break;
  }
 }
 if(first>0){first--;count++;}
 last=total-1;
 if(first+count<last)count++;
 line=(const LineSweepSegment *)data->lines+first;
 normalize_segment(direction,to,from);
 for(i=0,index=first;i<count;i++,index++,line++){
  result=CalcPolyVert(position,normal,from,to,direction,
                      line->plane,line->vertices,2,selection->closed==0);
  if(!result)continue;
  if(selection->closed==1){
   if(index==0 || index==last)ioEdge=1;else ioEdge=0;
  }
  if(result==1){UPDATE_DIRECTION();}
  if(result==1 || result==3){
   if(index<last){
    if(CalcPolyVert(position,normal,from,to,direction,(line+1)->plane,(line+1)->vertices,2,0)){
     if(collAttr&4){
      if(index+1>=last)return 1;
      UPDATE_DIRECTION();
      CalcPolyVert(position,normal,from,to,direction,(line+2)->plane,(line+2)->vertices,2,0);
      return 1;
     }
     UPDATE_DIRECTION();
     if(CalcPolyVert(position,normal,from,to,direction,line->plane,line->vertices,2,0))return 1;
     return 1;
    }
   }else if(selection->closed==0){
    const LineSweepSegment *head = (const LineSweepSegment *)data->lines;
    if(CalcPolyVert(position,normal,from,to,direction,head->plane,head->vertices,2,0))return 1;
   }
  }
  if(result==1 || result==2){
   if(index>0){
    if(!CalcPolyVert(position,normal,from,to,direction,(line-1)->plane,(line-1)->vertices,2,0))return 1;
    if(!(collAttr&4))return 1;
    if(index-1<=0)return 1;
    UPDATE_DIRECTION();
    if(CalcPolyVert(position,normal,from,to,direction,(line-2)->plane,(line-2)->vertices,2,0))return 1;
    return 1;
   }else{
    const LineSweepSegment *tail;
    if(selection->closed!=0)return 1;
    tail = (const LineSweepSegment *)data->lines + last;
    if(CalcPolyVert(position,normal,from,to,direction,tail->plane,tail->vertices,2,0))return 1;
    return 1;
   }
  }
 }
 return 0;
}
