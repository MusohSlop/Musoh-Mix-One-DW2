#include "ee_macros.h"
#include "036_collisionf.h"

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
 unsigned short available=selection->count;
 short count=selection->count;
 int first=selection->first;
 const LineRecord *line;
 int last,index,i,result;
 if(selection->mode!=1){
  switch(part){
   case 0:count=selection->start;break;
   case 1:
    if(selection->mode==2)count=available-selection->start;
    else count=selection->end-selection->start;
    first=(short)(first+selection->start);
    break;
   case 2: {
    unsigned short end = selection->end;
    count = available - end;
    first = (short)(first + end);
    break;
   }
  }
 }
 if(first>0){first=(short)(first-1);count++;}
 if(first+count<total-1)count++;
 last=total-1;
 line=data->lines+first;
 normalize_segment(direction,to,from);
 if (count <= 0)
  return 0;
 i = 0;
 index = first;
 do {
  result=CalcPolyVert(position,normal,from,to,direction,
                      line->vertex[2],line->vertex,2,selection->closed==0);
  if (result) {
   if(selection->closed==1){
    if(index==0 || index==last)ioEdge=1;else ioEdge=0;
   }
   if(result==1){UPDATE_DIRECTION();}
   if(result==1 || result==3){
    if(index<last){
     if(CalcPolyVert(position,normal,from,to,direction,(line+1)->vertex[2],(line+1)->vertex,2,0)){
      if(collAttr&4){
       if(index+1>=last)return 1;
       UPDATE_DIRECTION();
       CalcPolyVert(position,normal,from,to,direction,(line+2)->vertex[2],(line+2)->vertex,2,0);
       return 1;
      }
      UPDATE_DIRECTION();
      if(CalcPolyVert(position,normal,from,to,direction,line->vertex[2],line->vertex,2,0))return 1;
      return result != 0;
     }
    }else if(selection->closed==0){
     const LineRecord *head = data->lines;
     if(CalcPolyVert(position,normal,from,to,direction,head->vertex[2],head->vertex,2,0))return 1;
    }
   }
   if(result==1 || result==2){
    if(index>0){
     if(!CalcPolyVert(position,normal,from,to,direction,(line-1)->vertex[2],(line-1)->vertex,2,0))return 1;
     if(!(collAttr&4))return 1;
     if(index-1<=0)return 1;
     UPDATE_DIRECTION();
     if(CalcPolyVert(position,normal,from,to,direction,(line-2)->vertex[2],(line-2)->vertex,2,0))return 1;
     return result != 0;
    }else{
     const LineRecord *end;
     if(selection->closed!=0)return 1;
     end = data->lines + total;
     if(CalcPolyVert(position,normal,from,to,direction,end[-1].vertex[2],end[-1].vertex,2,0))return 1;
     return result != 0;
    }
   }
  }
  index++;
  line++;
 } while (++i < count);
 return 0;
}
