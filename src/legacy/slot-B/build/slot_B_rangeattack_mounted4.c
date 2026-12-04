#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the battle unit's frame at 0x50 (021_frame.h): motion entry 0x78, controls 0x214 */
typedef struct Unit{unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,p4[14];unsigned short timer;unsigned char p5[__SIZEOF_POINTER__ == 8 ? 0x44 : 0x40];unsigned int*status;unsigned char p6[__SIZEOF_POINTER__ == 8 ? 0x194 : 0x16c];unsigned int state;}Unit;
#else
typedef struct Unit{unsigned char p[0x10];short max,charge;unsigned char active,p1[2],type,p2[9],flags,p3,skill,p4[14];unsigned short timer;unsigned char p5[0x40];unsigned int*status;unsigned char p6[0x16c];unsigned int state;}Unit;
#endif
extern int rand(void),check_jump_attack(void*,Unit*,Unit*);
static __inline__ int cavalry(Unit*u){if(!u->active||u->type!=6)return 0;return 1;}
static __inline__ void wait_mode(Unit*u){u->state|=0x14000;u->flags&=~2;u->timer=80;}
void battle_algo_unit_range1_attack(void*g,Unit*u,Unit*t){int special,allowed;if(u->type<5){u->timer=0;u->flags&=~2;}else{special=cavalry(u);u->flags|=2;u->timer=(15*(10-u->skill)+rand()%40)/(special+1);}allowed=1;if(*t->status&0x2000)allowed=0;else if(u->type>=4&&(*t->status&0x800))allowed=0;if(!allowed){u->flags&=0x8f;wait_mode(u);}else if(u->flags&0x30){if(!check_jump_attack(g,u,t)){if(u->flags&0x10){u->flags&=~0x10;if(!check_jump_attack(g,u,t)&&(*u->status&4))u->state|=0x401;}else{u->flags&=~0x20;if(!check_jump_attack(g,u,t)&&(*u->status&4))u->state|=0x802;}}}else if(u->flags&0x40){u->flags&=~0x40;if((*u->status&4)&&u->charge>=u->max){u->charge=u->max;u->state|=0x1004;}}}
