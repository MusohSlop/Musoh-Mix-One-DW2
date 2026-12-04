#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* FAKEMATCH: cc1 carries state across functions in one TU (combine/nonzero-bits bookkeeping), and
   the original's andi 0xff on u->action only appears after the real predecessor battle_algo_unit_range1
   (0x234e08) has been compiled. A renamed static copy of it is compiled first; only the target symbol
   is checked. Main's decision 11-19 23:32Z. */
#define Unit Unit_a
#define cavalry cavalry_a
#define wait_mode wait_mode_a
#define mounted mounted_a
#define check_jump_attack check_jump_attack_a
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,weapon,p4[13];unsigned short timer;unsigned char p5[0x3c]; void *dw2_p70;unsigned int*status; void *dw2_p78, *dw2_p7c, *dw2_p80, *dw2_p84, *dw2_p88; unsigned char dw2_p6_8c[0x158];unsigned int state;}Unit;
#else
typedef struct Unit{unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,weapon,p4[13];unsigned short timer;unsigned char p5[0x40];unsigned int*status;unsigned char p6[0x16c];unsigned int state;}Unit;
#endif
extern int rand(void),check_jump_attack(void*,Unit*,Unit*);
extern unsigned char battle_percentage[2][10][9];extern unsigned short available_flag[2][8];
static __inline__ int mounted(Unit*u){if(!u->active||u->type!=6)return 0;return 1;}
static void cavalry_tu_prelude(void*g,Unit*u,Unit*t){int special,allowed,skill,weapon,n,r;special=mounted(u);skill=u->skill;weapon=u->weapon;allowed=1;if(*t->status&0x2000)allowed=0;else if(u->type>=4&&(*t->status&0x800))allowed=0;if(allowed){r=rand()%100;if(available_flag[special][weapon]&0x10)n=battle_percentage[special][skill][0];else n=battle_percentage[special][skill][0]+battle_percentage[special][skill][1];if(r<=n){u->flags|=0x10;return;}if(available_flag[special][weapon]&0x10)n+=battle_percentage[special][skill][1];if(r<=n){u->flags|=0x20;return;}n+=battle_percentage[special][skill][2];if(r>n&&(available_flag[special][weapon]&0x100)){u->flags|=0x40;return;}}u->state|=0x14000;u->flags&=~2;u->timer=80;}

#undef Unit
#undef cavalry
#undef wait_mode
#undef mounted
#undef check_jump_attack
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define JUMP_ATTACK(g,u,t) 0 /* US: no check_jump_attack (the function is gone) */
#else
#define JUMP_ATTACK(g,u,t) check_jump_attack(g,u,t)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad00[0x10];
    short max, charge;
    unsigned char index, pad15[2], action;
    unsigned char pad18[9], flags, pad22, skill, weapon, pad25[13];
    unsigned short timer;
    unsigned char pad34[60]; void *dw2_p70;
    unsigned int *motion_flags;
    unsigned char pad78[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_pad78_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad78_8c_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_dw2_pad78_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_dw2_pad78_8c_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad78_8c_1a0[68];
    unsigned int control;
    unsigned char pad1e8[20]; void *dw2_p1fc; unsigned char dw2_pad1e8_200[28]; void *dw2_p21c; unsigned char dw2_pad1e8_220[48];
} Unit;
#else
typedef struct Unit {
    unsigned char pad00[0x10];
    short max, charge;
    unsigned char index, pad15[2], action;
    unsigned char pad18[9], flags, pad22, skill, weapon, pad25[13];
    unsigned short timer;
    unsigned char pad34[0x40];
    unsigned int *motion_flags;
    unsigned char pad78[0x16c];
    unsigned int control;
    unsigned char pad1e8[0x68];
} Unit;
#endif
extern int rand(void),check_jump_attack(void*,Unit*,Unit*);
static __inline__ int cavalry_follower(const Unit*u){if(!u->index||MOD_AI_TYPE(u->action)!=6)return 0;return 1;}
static __inline__ void wait_mode(Unit*u){u->control|=0x14000;u->flags&=~2;u->timer=80;}
extern unsigned short available_flag[2][8];extern unsigned char battle_percentage[2][10][9];
static inline void SetTimer(int random,unsigned char skill,unsigned short*dst,int special){*dst=(15*(10-skill)+random%40)/(special+1);}
void battle_algo_unit_range1_cavarly_attack(void*g,Unit*u,Unit*t){int special=cavalry_follower(u),skill=u->skill,weapon=u->weapon,allowed,n,r,i;if(MOD_AI_TYPE(u->action)<5){u->timer=0;u->flags&=~2;}else{u->flags|=2;SetTimer(rand(),skill,&u->timer,special);}allowed=1;if(*t->motion_flags&0x2000)allowed=0;else if(MOD_AI_TYPE(u->action)>=4&&(*t->motion_flags&0x800))allowed=0;if(allowed){n=0;for(i=0;i<4;i++)n+=battle_percentage[special][skill][i];r=0;if(n>0)r=rand()%n;if(available_flag[special][weapon]&0x10)n=battle_percentage[special][skill][0];else n=battle_percentage[special][skill][0]+battle_percentage[special][skill][1];if(r<=n){if(!JUMP_ATTACK(g,u,t)&&(*u->motion_flags&4)){u->control|=0x401;if(!(rand()&1))u->flags|=4;else u->flags&=~4;}return;}if(available_flag[special][weapon]&0x10)n+=battle_percentage[special][skill][1];if(r<=n){if(!JUMP_ATTACK(g,u,t)&&(*u->motion_flags&4))u->control|=0x802;return;}n+=battle_percentage[special][skill][2];if(r>n&&(available_flag[special][weapon]&0x100)){if((*u->motion_flags&4)&&u->charge>=u->max){u->charge=u->max;u->control|=0x1004;}return;}}wait_mode(u);}
