#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,weapon,p4[13];unsigned short timer;unsigned char p5[60]; void *dw2_p70;unsigned int*status;unsigned char p6[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_p6_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p6_8c_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_dw2_p6_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_dw2_p6_8c_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p6_8c_1a0[68];unsigned int state;}Unit;
#else
typedef struct Unit{unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,weapon,p4[13];unsigned short timer;unsigned char p5[0x40];unsigned int*status;unsigned char p6[0x16c];unsigned int state;}Unit;
#endif
extern int rand(void),check_jump_attack(void*,Unit*,Unit*);
extern unsigned char battle_percentage[2][10][9];extern unsigned short available_flag[2][8];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: AGGRESSIVE AI: the unit is asked as if of type 3 (0x236008) */
static __inline__ int mounted(Unit*u){if(!u->active||MOD_AI_TYPE(u->type)!=6)return 0;return 1;}
#else
static __inline__ int mounted(Unit*u){if(!u->active||u->type!=6)return 0;return 1;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: AGGRESSIVE AI: the unit is asked as if of type 3 (0x23603c), and attacks whatever the target does (0x236050) */
void battle_algo_unit_range1(void*g,Unit*u,Unit*t){int special,allowed,skill,weapon,n,r;special=mounted(u);skill=u->skill;weapon=u->weapon;allowed=1;if(*t->status&0x2000)allowed=0;else if(MOD_AI_TYPE(u->type)>=4&&(*t->status&0x800))allowed=0;if(allowed||MOD_ON(AGGRESSIVE_AI)){r=rand()%100;if(available_flag[special][weapon]&0x10)n=battle_percentage[special][skill][0];else n=battle_percentage[special][skill][0]+battle_percentage[special][skill][1];if(r<=n){u->flags|=0x10;return;}if(available_flag[special][weapon]&0x10)n+=battle_percentage[special][skill][1];if(r<=n){u->flags|=0x20;return;}n+=battle_percentage[special][skill][2];if(r>n&&(available_flag[special][weapon]&0x100)){u->flags|=0x40;return;}}u->state|=0x14000;u->flags&=~2;u->timer=80;}
#else
void battle_algo_unit_range1(void*g,Unit*u,Unit*t){int special,allowed,skill,weapon,n,r;special=mounted(u);skill=u->skill;weapon=u->weapon;allowed=1;if(*t->status&0x2000)allowed=0;else if(u->type>=4&&(*t->status&0x800))allowed=0;if(allowed){r=rand()%100;if(available_flag[special][weapon]&0x10)n=battle_percentage[special][skill][0];else n=battle_percentage[special][skill][0]+battle_percentage[special][skill][1];if(r<=n){u->flags|=0x10;return;}if(available_flag[special][weapon]&0x10)n+=battle_percentage[special][skill][1];if(r<=n){u->flags|=0x20;return;}n+=battle_percentage[special][skill][2];if(r>n&&(available_flag[special][weapon]&0x100)){u->flags|=0x40;return;}}u->state|=0x14000;u->flags&=~2;u->timer=80;}
#endif
