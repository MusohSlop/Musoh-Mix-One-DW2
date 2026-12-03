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
extern int check_wall_and_breakable(unsigned char*,unsigned char*,int,int,int),check_field_over_unit(struct Unit352*,unsigned char*,int),rand(void);
extern void get_base_point(struct Unit352*,unsigned char*),get_nearest_ud_point(unsigned char*,unsigned char*,int,int),force_move_base(struct Unit352*);
extern short dir_to_block[10][2];
static inline int nearby(struct Unit352*p,unsigned char*point){unsigned char from[2];int dx,dz;from[0]=p->dest[0];from[1]=p->dest[1];dx=abs(from[0]-point[0]);if(dx>=2||abs(from[1]-point[1])>=2)return 1;if(check_field_over_unit(p,point,1))return 1;return 0;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static inline int wall(struct Unit352*p,unsigned char*point,int mask){int type;if(DW2_REL(p->definition)->kind==3)type=4;else type=p->moveMask;return check_wall_and_breakable(p->from,point,type,p->flags,mask);}
#else
static inline int wall(struct Unit352*p,unsigned char*point,int mask){int type;if(p->definition->kind==3)type=4;else type=p->moveMask;return check_wall_and_breakable(p->from,point,type,p->flags,mask);}
#endif
int move_base(struct Unit352*p,unsigned char*target){unsigned char point[2];int found=0,mask=1,i,direction;
 point[0]=p->dest[0];point[1]=p->dest[1];if(p->flags&1)mask=2;
 if(!wall(p,target,mask)&&!nearby(p,target)){found=1;point[0]=target[0];point[1]=target[1];}
 else if(!wall(p,p->from,mask)&&!nearby(p,p->from)){found=1;point[0]=p->from[0];point[1]=p->from[1];}
 else{
  direction=rand()%8;
  for(i=0;i<8;i++,direction++){
   direction%=8;
   if(p->from[0]+dir_to_block[direction][0]<0)continue;
   point[0]=p->from[0]+dir_to_block[direction][0];
   if(p->from[1]+dir_to_block[direction][1]<0)continue;
   point[1]=p->from[1]+dir_to_block[direction][1];
   if(!wall(p,point,mask)&&!nearby(p,point)){found=1;break;}
  }
 }
 if(found){if(point[0]!=p->dest[0]||point[1]!=p->dest[1])get_base_point(p,point);get_nearest_ud_point(p->dest,p->pad1,p->team,p->flags);}
 else force_move_base(p);
 return found;
}
