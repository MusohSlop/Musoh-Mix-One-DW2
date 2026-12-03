#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
struct Def173{unsigned char pad[19],kind;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit173{unsigned char pad0[30],from[2],pad1[16],team,moveMask,pad2[4],flags,pad3[21];DW2_REL32(struct Def173) definition;};
#else
struct Unit173{unsigned char pad0[30],from[2],pad1[16],team,moveMask,pad2[4],flags,pad3[21];struct Def173*definition;};
#endif
struct Player173{unsigned char pad[8];signed char x,y;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
struct Main173{unsigned char pad[0x3e30];int dw2_player_off;};   /* the player's unit: DW2_MAIN_UNIT */
#else
struct Main173{unsigned char pad[0x3e30];struct Player173*player;};
#endif
struct Cell173{unsigned char pad0[8];signed char count[2];unsigned char tail[6];};
extern struct Main173 maindata;
extern struct Cell173 map_info[256];
extern short dir_to_block[9][2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int check_wall_and_breakable(unsigned char*,unsigned char*,int,unsigned char,unsigned char);   /* as defined */
#define check_wall_and_breakable(a,b,c,d,e) (check_wall_and_breakable)(a,b,(unsigned char)(c),d,e)   /* the caller passes a byte */
#else
extern int check_wall_and_breakable(unsigned char*,unsigned char*,unsigned char,unsigned char,int);
#endif
int check_around_field(struct Unit173*p,int group){
 int i,result=0,mode=1;unsigned char point[2];
 if(p->flags&1)mode=2;
 for(i=0;i<9;i++){
  if(p->from[0]+dir_to_block[i][0]<0)continue;
  point[0]=p->from[0]+dir_to_block[i][0];
  if(p->from[1]+dir_to_block[i][1]<0)continue;
  point[1]=p->from[1]+dir_to_block[i][1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(DW2_MAIN_UNIT(struct Player173,maindata.dw2_player_off)->x!=point[0]||DW2_MAIN_UNIT(struct Player173,maindata.dw2_player_off)->y!=point[1])
#else
  if(maindata.player->x!=point[0]||maindata.player->y!=point[1])
#endif
   if(!map_info[point[0]*16+point[1]].count[group])continue;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  {int mask=p->moveMask;if(DW2_REL(p->definition)->kind==3)mask=4;
#else
  {int mask=p->moveMask;if(p->definition->kind==3)mask=4;
#endif
   if(!check_wall_and_breakable(p->from,point,mask,p->flags,mode)){result=1;break;}
  }
 }
 return result;
}
