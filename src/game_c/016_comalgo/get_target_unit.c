#include "ee_macros.h"
#include "016_comalgo.h"

typedef unsigned char U8;
typedef unsigned short U16;

extern U8 field_wall_data[33][33];
extern int fptosi(float), abs(int);
extern int check_wall_and_breakable(U8 *from, U8 *to, int mode, U8 flags, U8 break_flags);
extern int search_target_point(float *position, U8 *cell, ComVec *out,
                               U16 history[2], U16 *index, int collision);
extern int search_around_ud_target(float *position, void *out, U8 flags,
                                   U16 *index, U16 history[2], int mode, int collision);

static __inline__ int close382(ComVec*p,U16 idx){float d[2];int result=0;d[0]=map_target_data[idx].x*100-p->f[0];d[1]=map_target_data[idx].y*100-p->f[2];if(d[0]*d[0]+d[1]*d[1]<2500.0f)result=1;return result;}
static __inline__ int valid_previous(ComVec *p,U16 index,ComVec *previous,int collision)
{
 ComVec temp;
 temp.f[0]=map_target_data[index].x*100;
 temp.f[2]=map_target_data[index].y*100;
 if(CollisionDetectUnitLine(p->f,temp.f,0)&collision)return 0;
 sdk_copy16(previous,&temp);
 return 1;
}
void get_target_unit(ComVec*p,ComVec*target,ComVec*out,U8 flags,U16*index,U16*history,U8 mask,int mode){
 U8 from[2],dest[2],hybrid[2];ComVec previous;int collision=22,found=0,invalid,fromZ;
 if(flags==1)collision=38;
 if(!(CollisionDetectUnitLine(p->f,target->f,0)&collision)){sdk_copy16(out,target);found=1;}
 if(!found){
  invalid=1;
  if(*index!=640&&valid_previous(p,*index,&previous,collision))invalid=0;
  if(!invalid){if(!close382(p,*index)){sdk_copy16(out,&previous);found=1;}else{history[1]=history[0];history[0]=*index;*index=640;}}
  if(!found){
   from[0]=fptosi(p->f[0])/5000;fromZ=fptosi(p->f[2])/5000;from[1]=fromZ;dest[0]=fptosi(target->f[0])/5000;dest[1]=fptosi(target->f[2])/5000;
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
     if(search_around_ud_target(p->f,out,flags,index,history,mode,collision))return;
     {found=0;if(search_target_point(p->f,from,out,history,index,collision))found=1;}
     if(found)return;
     if(from[0]!=dest[0]||from[1]!=dest[1]){found=0;if(search_target_point(p->f,dest,out,history,index,collision))found=1;}
    }else {found=0;if(search_target_point(p->f,from,out,history,index,collision))found=1;}
   }else{
    if((from[0]!=dest[0]||from[1]!=dest[1])&&search_target_point(p->f,dest,out,history,index,collision))found=1;
    else {found=0;if(search_target_point(p->f,from,out,history,index,collision))found=1;}
   }
   if(!found){
    if(search_around_ud_target(p->f,out,flags,index,history,mode,collision))return;
    sdk_copy16(out,target);
    if(*index!=640){history[1]=640;*index=640;}else{*index=640;history[0]=*index;history[1]=*index;}
   }
  }
 }
}
