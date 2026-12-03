#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
struct Def424{unsigned short x,y,pad4,pad6,hp;unsigned char leader,kind,pad12[4],rank,pad17,character,pad19[13];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit424{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];DW2_REL32(struct Def424) definition;};
#else
struct Unit424{float pos[2],prev[2],target[2];unsigned char pad0[6],from[2],pad1[2],dest[2],pad2[2],units,bit;unsigned short timer;short hp,current,max;unsigned char team,moveMask,wait,killer,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;unsigned short timer2,totalKills;int score;unsigned char pad5[8];struct Def424*definition;};
#endif
struct Cell424{signed char departures[2],arrivals[2],limits[3],pad,groups[2],units[2];int mask;};
extern struct Unit424 group_info[2][255];extern struct Cell424 map_info[256];
int check_field_over_unit(struct Unit424*p,unsigned char*point,int check)
{
 int result=0,count,limit;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(p->moveMask!=4&&DW2_REL(p->definition)->rank){
#else
 if(p->moveMask!=4&&p->definition->rank){
#endif
 if(check){
  if(p->flags&1){count=map_info[point[0]*16+point[1]].departures[0]+map_info[point[0]*16+point[1]].departures[1];limit=map_info[point[0]*16+point[1]].limits[0];}
  else {count=map_info[point[0]*16+point[1]].arrivals[0]+map_info[point[0]*16+point[1]].arrivals[1];limit=map_info[point[0]*16+point[1]].limits[1];}
  if(p->dest[0]!=point[0]||p->dest[1]!=point[1]){
   if(p->from[0]!=point[0]||p->from[1]!=point[1]){
    if(limit<count+1||map_info[point[0]*16+point[1]].limits[2]<count+1||map_info[point[0]*16+point[1]].units[p->team]+p->units>27||map_info[point[0]*16+point[1]].units[0]+map_info[point[0]*16+point[1]].units[1]+p->units>36)result=1;
   }else{
    if(limit<count+1||map_info[point[0]*16+point[1]].limits[2]<count+1||map_info[point[0]*16+point[1]].units[p->team]>27||map_info[point[0]*16+point[1]].units[0]+map_info[point[0]*16+point[1]].units[1]>36)result=1;
   }
  }else{
   if(limit<count||map_info[point[0]*16+point[1]].limits[2]<count)result=1;
   else if(p->from[0]!=point[0]||p->from[1]!=point[1]){
    if(map_info[point[0]*16+point[1]].units[p->team]+p->units>27||map_info[point[0]*16+point[1]].units[0]+map_info[point[0]*16+point[1]].units[1]+p->units>36)result=1;
   }else{
    if(map_info[point[0]*16+point[1]].units[p->team]>27||map_info[point[0]*16+point[1]].units[0]+map_info[point[0]*16+point[1]].units[1]>36)result=1;
   }
  }
 }
 if(!result&&(p->from[0]!=point[0]||p->from[1]!=point[1])){
  if((map_info[point[0]*16+point[1]].units[p->team]+p->units>27&&p->moveMask!=3)||map_info[point[0]*16+point[1]].units[0]+map_info[point[0]*16+point[1]].units[1]+p->units>36)result=1;
 }
 }
 return result;
}
