#include "ee_macros.h"
typedef unsigned char U8;typedef unsigned short U16;typedef unsigned int Quad382 __attribute__((mode(TI)));
struct Vec382{float v[4];};
extern U16 map_target_data[640][2];extern U8 field_wall_data[33][33];
extern int CollisionDetectUnitLine(struct Vec382*,struct Vec382*,int),fptosi(float),abs(int);
extern int check_wall_and_breakable(U8*,U8*,int,int,int);
extern int search_target_point(struct Vec382*,U8*,struct Vec382*,U16*,U16*,int),search_around_ud_target(struct Vec382*,struct Vec382*,int,U16*,U16*,int,int);
static __inline__ int close382(struct Vec382*p,U16 idx){float d[2];int result=0;d[0]=map_target_data[idx][0]*100-p->v[0];d[1]=map_target_data[idx][1]*100-p->v[2];if(d[0]*d[0]+d[1]*d[1]<2500.0f)result=1;return result;}
static __inline__ int valid_previous(struct Vec382 *p,U16 index,struct Vec382 *previous,int collision)
{
 struct Vec382 temp;
 temp.v[0]=map_target_data[index][0]*100;
 temp.v[2]=map_target_data[index][1]*100;
 if(CollisionDetectUnitLine(p,&temp,0)&collision)return 0;
 sdk_copy16(previous,&temp);
 return 1;
}
void get_target_unit(struct Vec382*p,struct Vec382*target,struct Vec382*out,U8 flags,U16*index,U16*history,U8 mask,int mode){
 U8 from[2],dest[2],hybrid[2];struct Vec382 previous;int collision=22,found=0,invalid,fromZ;
 if(flags==1)collision=38;
 if(!(CollisionDetectUnitLine(p,target,0)&collision)){sdk_copy16(out,target);found=1;}
 if(!found){
  invalid=1;
  if(*index!=640&&valid_previous(p,*index,&previous,collision))invalid=0;
  if(!invalid){if(!close382(p,*index)){sdk_copy16(out,&previous);found=1;}else{history[1]=history[0];history[0]=*index;*index=640;}}
  if(!found){
   from[0]=fptosi(p->v[0])/5000;fromZ=fptosi(p->v[2])/5000;from[1]=fromZ;dest[0]=fptosi(target->v[0])/5000;dest[1]=fptosi(target->v[2])/5000;
   {int difference=dest[1]-from[1];if(difference<0)difference=-difference;
   if(dest[0]!=from[0]&&difference!=0){
    hybrid[0]=dest[0];hybrid[1]=fromZ;
    if(check_wall_and_breakable(from,hybrid,mode,flags,mask)||check_wall_and_breakable(hybrid,dest,mode,flags,mask)){
     hybrid[0]=from[0];hybrid[1]=dest[1];
     if(!check_wall_and_breakable(from,hybrid,mode,flags,mask)&&!check_wall_and_breakable(hybrid,dest,mode,flags,mask)){dest[0]=hybrid[0];dest[1]=hybrid[1];}
    }else{dest[0]=hybrid[0];dest[1]=hybrid[1];}
   }
   }
   if(!(flags&mask)){
    if(!(field_wall_data[from[0]*2+1][from[1]*2+1]&8)){
     if(search_around_ud_target(p,out,flags,index,history,mode,collision))return;
     {found=0;if(search_target_point(p,from,out,history,index,collision))found=1;}
     if(found)return;
     if(from[0]!=dest[0]||from[1]!=dest[1]){found=0;if(search_target_point(p,dest,out,history,index,collision))found=1;}
    }else {found=0;if(search_target_point(p,from,out,history,index,collision))found=1;}
   }else{
    if((from[0]!=dest[0]||from[1]!=dest[1])&&search_target_point(p,dest,out,history,index,collision))found=1;
    else {found=0;if(search_target_point(p,from,out,history,index,collision))found=1;}
   }
   if(!found){
    if(search_around_ud_target(p,out,flags,index,history,mode,collision))return;
    sdk_copy16(out,target);
    if(*index!=640){history[1]=640;*index=640;}else{*index=640;history[0]=*index;history[1]=*index;}
   }
  }
 }
}
