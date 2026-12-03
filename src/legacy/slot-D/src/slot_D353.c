#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
struct Def352{unsigned char pad[20];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit352{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer,hp,current,max;unsigned char team,moveMask,wait,moraleType,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];DW2_REL32(struct Def352) definition;};
#else
struct Unit352{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer,hp,current,max;unsigned char team,moveMask,wait,moraleType,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];struct Def352*definition;};
#endif
struct Cell352{unsigned char departures[2],arrivals[2],pad[4],groups[2],units[2];int mask;};
extern struct Unit352 group_info[2][255];extern struct Cell352 map_info[256];extern unsigned char field_wall_data[33][33],block_data[80][80];
extern int rand(void);extern void get_opposite_player_base_point(struct Unit352*,unsigned char*);
void get_base_point(struct Unit352*p,unsigned char*point){
 unsigned char flags=0;int found,index,i;struct Cell352*old,*dest;
 if(field_wall_data[point[0]*2+1][point[1]*2+1]&4){get_opposite_player_base_point(p,point);return;}
 found=0;index=rand()%25;old=&map_info[p->dest[0]*16+p->dest[1]];dest=&map_info[point[0]*16+point[1]];
 if(p->unknown&&(field_wall_data[p->dest[0]*2+1][p->dest[1]*2+1]&8)){
  flags=group_info[p->team^1][p->targetUnit].flags;
  for(i=0;i<25;i++,index++){
   index%=25;if(((dest->mask>>index)&1)&&p->moveMask!=4)continue;
   if(!(block_data[point[0]*5+index/5][point[1]*5+index%5]&(flags|0x80))){found=1;break;}
  }
 }else{
  for(i=0;i<25;i++,index++){
   index%=25;if(((dest->mask>>index)&1)&&p->moveMask!=4)continue;
   if(!(block_data[point[0]*5+index/5][point[1]*5+index%5]&(p->flags|0x80))){flags=p->flags;found=1;break;}
  }
 }
 if(found){
  if(p->flags&1)old->departures[p->team]--;else if(p->flags&2)old->arrivals[p->team]--;
  old->mask&=(1U<<p->bit)^0x1ffffff;
  if(flags&1)dest->departures[p->team]++;else if(flags&2)dest->arrivals[p->team]++;
  dest->mask|=1<<index;p->dest[0]=point[0];p->dest[1]=point[1];p->bit=index;p->pad0[4]=p->pad0[5];
  p->target[0]=p->dest[0]*5000.0f+(p->bit/5U)*1000.0f+500.0f;
  p->target[1]=p->dest[1]*5000.0f+(p->bit%5U)*1000.0f+500.0f;
 }
}
