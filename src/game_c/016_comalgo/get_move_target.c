#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
extern int abs(int);
struct Def352{unsigned char pad[17],type,unused,kind;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit352{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer,hp,current,max;unsigned char team,moveMask,wait,moraleType,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];DW2_REL32(struct Def352) definition;};
#else
struct Unit352{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer,hp,current,max;unsigned char team,moveMask,wait,moraleType,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];struct Def352*definition;};
#endif
struct Cell352{unsigned char departures[2],arrivals[2],pad[4],groups[2],units[2];int mask;};
extern int fptosi(float),check_wall_and_breakable(unsigned char*,unsigned char*,int,int,int),check_field_over_unit(struct Unit352*,unsigned char*,int);
static __inline__ int nearby361(struct Unit352*p,unsigned char*point){
 unsigned char from[2];int dx;from[0]=p->from[0];from[1]=p->from[1];
 dx=abs(from[0]-point[0]);
 if(dx>=2||abs(from[1]-point[1])>=2)return 1;
 if(check_field_over_unit(p,point,0))return 1;
 return 0;
}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static inline int wall352(struct Unit352*p,unsigned char*point,int mask){int type;if(DW2_REL(p->definition)->kind==3)type=4;else type=p->moveMask;return check_wall_and_breakable(p->from,point,type,p->flags,mask);}
#else
static inline int wall352(struct Unit352*p,unsigned char*point,int mask){int type;if(p->definition->kind==3)type=4;else type=p->moveMask;return check_wall_and_breakable(p->from,point,type,p->flags,mask);}
#endif
int get_move_target(struct Unit352*p,struct Unit352*target,int unused){
 unsigned char point[2],hybrid[2];int result=1,dx,dz,mask;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if((DW2_REL(p->definition)->type==2||DW2_REL(p->definition)->type==3)&&p->moveMask==1){p->prev[0]=target->pos[0];p->prev[1]=target->pos[1];}
#else
 if((p->definition->type==2||p->definition->type==3)&&p->moveMask==1){p->prev[0]=target->pos[0];p->prev[1]=target->pos[1];}
#endif
 else{
  point[0]=fptosi(target->pos[0])/5000;point[1]=fptosi(target->pos[1])/5000;
  dx=abs(point[0]-p->from[0]);mask=(p->flags&1)?2:1;dz=abs(point[1]-p->from[1]);
  if(dx<2&&dz<2){
   if(wall352(p,point,mask)||nearby361(p,point))result=0;
   else if(dx==0||dz==0){p->prev[0]=target->pos[0];p->prev[1]=target->pos[1];}
   else{
    hybrid[0]=point[0];hybrid[1]=p->from[1];
    if(wall352(p,hybrid,mask)||nearby361(p,hybrid)){
     hybrid[0]=p->from[0];hybrid[1]=point[1];
     if(wall352(p,hybrid,mask)||nearby361(p,hybrid))result=0;
     else{p->prev[0]=p->from[0]*5000.0f+2500.0f;p->prev[1]=point[1]*5000.0f+2500.0f;}
    }else{
     hybrid[0]=p->from[0];hybrid[1]=point[1];
     if(wall352(p,hybrid,mask)||nearby361(p,hybrid)){
      p->prev[0]=point[0]*5000.0f+2500.0f;p->prev[1]=p->from[1]*5000.0f+2500.0f;
     }else{p->prev[0]=target->pos[0];p->prev[1]=target->pos[1];}
    }
   }
  }else{
   if(wall352(p,p->dest,mask)||nearby361(p,p->dest))result=0;
   else{p->prev[0]=p->target[0];p->prev[1]=p->target[1];}
  }
 }
 return result;
}
