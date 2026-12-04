#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: check_jump_attack is gone; the jump test is inline (no turn or move toward the target) and
   the 0x30 attack-flag test before it is dropped. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,weapon,p4[13];unsigned short timer;unsigned char p5[60]; void *dw2_p70;unsigned int*status;unsigned char p6[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_p6_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p6_8c_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_dw2_p6_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_dw2_p6_8c_90_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4];unsigned char p7[0x30],effects,p8[3];unsigned int state;}Unit;
#else
typedef struct Unit{unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,weapon,p4[13];unsigned short timer;unsigned char p5[0x40];unsigned int*status;unsigned char p6[0x1a0-0x78];float pos[4];unsigned char p7[0x30],effects,p8[3];unsigned int state;}Unit;
#endif
extern int rand(void);extern unsigned short available_flag[2][8];
static __inline__ int cavalry(Unit*u){if(!u->active||MOD_AI_TYPE(u->type)!=6)return 0;return 1;}
static __inline__ void wait_mode(Unit*u){u->state|=0x14000;u->flags&=~2;u->timer=80;}
static __inline__ int jump_attack(Unit*u,Unit*t){int mode=cavalry(u),result=0;if(u->effects&&!(*t->status&0x2020)&&u->pos[1]-t->pos[1]>=80.0f&&(available_flag[mode][u->weapon]&0x400))result=1;return result;}
void battle_algo_unit_range1_attack(void*g,Unit*u,Unit*t){int special,allowed;if(MOD_AI_TYPE(u->type)<5){u->timer=0;u->flags&=~2;}else{special=cavalry(u);u->flags|=2;u->timer=(15*(10-u->skill)+rand()%40)/(special+1);}allowed=1;if(*t->status&0x2000)allowed=0;else if(MOD_AI_TYPE(u->type)>=4&&(*t->status&0x800))allowed=0;if(!allowed){u->flags&=0x8f;wait_mode(u);}else if(jump_attack(u,t)){u->flags&=0x8f;if(*u->status&8)u->state|=0x8020;}else if(u->flags&0x10){u->flags&=~0x10;if(*u->status&4)u->state|=0x401;}else if(u->flags&0x20){u->flags&=~0x20;if(*u->status&4)u->state|=0x802;}else if(u->flags&0x40){u->flags&=~0x40;if((*u->status&4)&&u->charge>=u->max){u->charge=u->max;u->state|=0x1004;}}}
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,p4[14];unsigned short timer;unsigned char p5[60]; void *dw2_p70;unsigned int*status;unsigned char p6[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_p6_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p6_8c_90[128]; void *dw2_p110[3]; unsigned char dw2_p6_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p6_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p6_1a0[68];unsigned int state;}Unit;
#else
typedef struct Unit{unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,p4[14];unsigned short timer;unsigned char p5[0x40];unsigned int*status;unsigned char p6[0x16c];unsigned int state;}Unit;
#endif
extern int rand(void),check_jump_attack(void*,Unit*,Unit*);
static __inline__ int cavalry(Unit*u){if(!u->active||MOD_AI_TYPE(u->type)!=6)return 0;return 1;}
static __inline__ void wait_mode(Unit*u){u->state|=0x14000;u->flags&=~2;u->timer=80;}
void battle_algo_unit_range1_attack(void*g,Unit*u,Unit*t){int special,allowed;if(MOD_AI_TYPE(u->type)<5){u->timer=0;u->flags&=~2;}else{special=cavalry(u);u->flags|=2;u->timer=(15*(10-u->skill)+rand()%40)/(special+1);}allowed=1;if(*t->status&0x2000)allowed=0;else if(MOD_AI_TYPE(u->type)>=4&&(*t->status&0x800))allowed=0;if(!allowed){u->flags&=0x8f;wait_mode(u);}else if(u->flags&0x30){if(!check_jump_attack(g,u,t)){if(u->flags&0x10){u->flags&=~0x10;if(!check_jump_attack(g,u,t)&&(*u->status&4))u->state|=0x401;}else{u->flags&=~0x20;if(!check_jump_attack(g,u,t)&&(*u->status&4))u->state|=0x802;}}}else if(u->flags&0x40){u->flags&=~0x40;if((*u->status&4)&&u->charge>=u->max){u->charge=u->max;u->state|=0x1004;}}}
#endif
