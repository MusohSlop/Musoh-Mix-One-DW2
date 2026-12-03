#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
struct Def179{unsigned char pad0[16],type,pad1[2],kind;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit179{unsigned char pad0[30],from[2],pad1[2],dest[2],pad2[12],team,moveMask,pad3[4],flags,pad4[21];DW2_REL32(struct Def179) definition;};
#else
struct Unit179{unsigned char pad0[30],from[2],pad1[2],dest[2],pad2[12],team,moveMask,pad3[4],flags,pad4[21];struct Def179*definition;};
#endif
struct Player179{unsigned char pad[8];signed char point[2];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
struct Main179{unsigned char pad[0x3e30];int dw2_player_off;};   /* the player's unit: DW2_MAIN_UNIT */
#define D181_PLAYER DW2_MAIN_UNIT(struct Player179,maindata.dw2_player_off)
#else
struct Main179{unsigned char pad[0x3e30];struct Player179*player;};
#endif
struct Cell179{unsigned char pad0[8];signed char count[2];unsigned char tail[6];};
extern struct Main179 maindata;
extern struct Cell179 map_info[256];
extern short dir_to_block[9][2];
extern int check_wall_and_breakable(unsigned char*,void*,int,unsigned char,int);
extern int abs(int);
int check_can_move_base_supgene(struct Unit179*p,int group){
 int result=1,mask,i;unsigned char point[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if((unsigned)(DW2_REL(p->definition)->type-1)<2){
#else
 if((unsigned)(p->definition->type-1)<2){
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  mask=p->moveMask;if(DW2_REL(p->definition)->kind==3)mask=4;
#else
  mask=p->moveMask;if(p->definition->kind==3)mask=4;
#endif
  if(p->team==1){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   int dx=abs(p->dest[0]-D181_PLAYER->point[0]);
   if(dx<2){int dy=abs(p->dest[1]-D181_PLAYER->point[1]);
    if(dy<2&&!check_wall_and_breakable(p->from,D181_PLAYER->point,mask,p->flags,p->flags)){result=0;goto done;}
   }
#else
   int dx=abs(p->dest[0]-maindata.player->point[0]);
   if(dx<2){int dy=abs(p->dest[1]-maindata.player->point[1]);
    if(dy<2&&!check_wall_and_breakable(p->from,maindata.player->point,mask,p->flags,p->flags)){result=0;goto done;}
   }
#endif
  }
  for(i=0;i<9;i++){
   if(p->dest[0]+dir_to_block[i][0]<0)continue;
   point[0]=p->dest[0]+dir_to_block[i][0];
   if(p->dest[1]+dir_to_block[i][1]<0)continue;
   point[1]=p->dest[1]+dir_to_block[i][1];
   if(!check_wall_and_breakable(p->dest,point,mask,p->flags,p->flags)&&map_info[point[0]*16+point[1]].count[group]){result=0;break;}
  }
 }
done:
 return result;
}
