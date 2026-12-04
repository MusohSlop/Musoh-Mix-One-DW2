#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* SDK-assisted transfer of retained D655; only scalar abs helper changed. */
#include "ee_macros.h"
typedef unsigned int U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the frame at 0x50: its motion pointer at 0x78, controls at 0x214, aim from 0x260 */
typedef struct Unit655{unsigned char pad0[20],active,pad1[2],type,pad2[9],flags,pad3,skill,pad4[14];unsigned short timer;char pad5[12];float heading,pitch;char pad6[__SIZEOF_POINTER__ == 8 ? 48 : 44];U*status;char pad7[__SIZEOF_POINTER__ == 8 ? 404 : 364];U state;char pad8[__SIZEOF_POINTER__ == 8 ? 72 : 56];float aimPitch,aimHeading,pad9[2],targetPitch,targetHeading;}Unit655;
#else
typedef struct Unit655{unsigned char pad0[20],active,pad1[2],type,pad2[9],flags,pad3,skill,pad4[14];unsigned short timer;char pad5[12];float heading,pitch;char pad6[44];U*status;char pad7[364];U state;char pad8[56];float aimPitch,aimHeading,pad9[2],targetPitch,targetHeading;}Unit655;
#endif
extern int rand(void);
void battle_algo_unit_range1_archer(void*context,Unit655*u,Unit655*target){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* BETTER AIMING ARCHERS, AGGRESSIVE AI, VERY HARD (0x236564): the cheat takes out the call of rand, and what
    is divided is what the caller had last, the unit's state word */
 int variation=(MOD_ON(BETTER_ARCHERS)||MOD_ON(AGGRESSIVE_AI)||MOD_ON(VERY_HARD))?(int)u->state%200:rand()%200;int allowed=1;
#else
 int variation=rand()%200;int allowed=1;
#endif
 u->aimPitch=u->pitch;
 u->aimHeading=u->heading+ee_div_s((variation*0.01f-2.0f)*3.1415927410125732f,180.0f);
 if(*target->status&0x2000)allowed=0;else if(MOD_AI_TYPE(u->type)>=4&&(*target->status&0x800))allowed=0;
 if(allowed&&(*u->status&0x4000000)&&sdk_abs(u->targetPitch-u->pitch)<0.0017453293548896909f&&sdk_abs(u->targetHeading-u->heading)<0.0017453293548896909f){
  u->flags|=2;u->timer=(10-u->skill)*30+rand()%60+120;
  if(!u->active||MOD_AI_TYPE(u->type)!=6)u->timer=u->timer*7/10;
  u->state|=0x401;
 }
}
