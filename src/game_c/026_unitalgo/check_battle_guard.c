#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define GUARD_STEP 1 /* US: counter step 1 of the guard motion */
#else
#define GUARD_STEP 2
#endif
typedef unsigned long long U64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[16];short max,energy;unsigned char active,p1[2],type,p2[9],flags,p3,level,range;unsigned char p4[13];short counter;unsigned char p5[0x1c];float frame;unsigned char p6[28]; void *dw2_p70;unsigned int*motionflags;unsigned char p7[0]; void *dw2_p78;U64*motiondata;unsigned char p8[0]; void *dw2_p80; void *dw2_p84; void *dw2_p88;short motion;unsigned char p9[2]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p9_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_p9_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p9_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p9_1a0[68];unsigned int state;}Unit;
#else
typedef struct Unit{unsigned char p[16];short max,energy;unsigned char active,p1[2],type,p2[9],flags,p3,level,range;unsigned char p4[13];short counter;unsigned char p5[0x1c];float frame;unsigned char p6[0x20];unsigned int*motionflags;unsigned char p7[4];U64*motiondata;unsigned char p8[12];short motion;unsigned char p9[0x156];unsigned int state;}Unit;
#endif
extern unsigned short available_flag[2][8];extern unsigned char battle_percentage[2][10][9];extern int rand(void),fptosi(float);
static __inline__ int cavalry_unit(Unit*u){if(!u->active||MOD_AI_TYPE(u->type)!=6)return 0;return 1;}
int check_battle_guard(void*unused,Unit*u,Unit*enemy){int guard=0,cavalry;cavalry=cavalry_unit(u);if(available_flag[cavalry][u->range]&0x800){if(u->flags&8){if(enemy->motion>=128)guard=1;else{u->flags&=~8;if(MOD_AI_TYPE(u->type)<5){u->counter=0;u->flags&=~2;}else{u->flags|=2;u->counter=(15*(10-u->level)+rand()%40)/(cavalry+1);}}}else if(enemy->motion>=128&&fptosi(enemy->frame)/8==0&&rand()%100<=battle_percentage[cavalry][u->level][5]){u->state|=0x4000;u->flags|=8;guard=1;}if(guard){unsigned int f;if(!(*u->motionflags&0x10)||fptosi(u->frame)/8!=GUARD_STEP||rand()%100>battle_percentage[cavalry][u->level][4])goto clear;f=*enemy->motionflags;if(f&0x08000000)goto clear;if(enemy->motion==128||enemy->motion==133||enemy->motion==129||enemy->motion==134||enemy->motion==130)goto clear;if(f&0x2000){if(MOD_AI_TYPE(u->type)>=4)goto clear;if(enemy->motion<128||(*enemy->motiondata&0x1800000000ULL)!=0x800000000ULL)goto clear;}if(rand()%100<=battle_percentage[cavalry][u->level][3]&&u->energy>=u->max){u->energy=u->max;u->state|=0x1004;}else u->state|=0x401;goto done;clear:u->state=0;}}done:return guard;}
