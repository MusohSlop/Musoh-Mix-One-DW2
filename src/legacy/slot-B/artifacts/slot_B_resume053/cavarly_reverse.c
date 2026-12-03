#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[0x14];unsigned char active,pad2[2],state;unsigned char pad3[9];unsigned char flags;unsigned char pad4,skill;unsigned char pad5[14];short timer;unsigned char tail[60]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_tail_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_8c_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_dw2_tail_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_dw2_tail_8c_90_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4];}Unit;
#else
typedef struct Unit{unsigned char pad[0x14];unsigned char active,pad2[2],state;unsigned char pad3[9];unsigned char flags;unsigned char pad4,skill;unsigned char pad5[14];short timer;unsigned char tail[0x16c];float pos[4];}Unit;
#endif
extern int rand(void);extern void rotate_to_target_cavarly(Unit*,float*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: AGGRESSIVE AI: the unit is asked as if of type 3 (0x236744) */
static __inline__ int is_cavarly(Unit*u){if(!u->active||MOD_AI_TYPE(u->state)!=6)return 0;return 1;}
#else
static __inline__ int is_cavarly(Unit*u){if(!u->active||u->state!=6)return 0;return 1;}
#endif
static inline void SetTimer(int random,unsigned char skill,short*dst,int special){*dst=(15*(10-skill)+random%40)/(special+1);}
void battle_algo_unit_range_over_cavarly(void*unused,Unit*u,Unit*target){int special=is_cavarly(u);u->flags|=1;if((u->flags&1)||!(rand()&1))rotate_to_target_cavarly(u,target->pos);else{u->flags|=2;SetTimer(rand(),u->skill,&u->timer,special);}}
