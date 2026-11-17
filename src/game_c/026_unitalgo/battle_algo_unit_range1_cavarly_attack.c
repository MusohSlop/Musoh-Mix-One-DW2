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
extern int rand(void),check_jump_attack(void*,Unit*,Unit*);
static __inline__ int cavalry_follower(const Unit*u){if(!u->index||u->action!=6)return 0;return 1;}
static __inline__ void wait_mode(Unit*u){u->control|=0x14000;u->flags&=~2;u->timer=80;}
extern unsigned short available_flag[2][8];extern unsigned char battle_percentage[2][10][9];
static inline void SetTimer(int random,unsigned char skill,unsigned short*dst,int special){*dst=(15*(10-skill)+random%40)/(special+1);}
void battle_algo_unit_range1_cavarly_attack(void*g,Unit*u,Unit*t){int special=cavalry_follower(u),skill=u->skill,weapon=u->weapon,allowed,n,r,i;if(u->action<5){u->timer=0;u->flags&=~2;}else{u->flags|=2;SetTimer(rand(),skill,&u->timer,special);}allowed=1;if(*t->motion_flags&0x2000)allowed=0;else if(u->action>=4&&(*t->motion_flags&0x800))allowed=0;if(allowed){n=0;for(i=0;i<4;i++)n+=battle_percentage[special][skill][i];r=0;if(n>0)r=rand()%n;if(available_flag[special][weapon]&0x10)n=battle_percentage[special][skill][0];else n=battle_percentage[special][skill][0]+battle_percentage[special][skill][1];if(r<=n){if(!check_jump_attack(g,u,t)&&(*u->motion_flags&4)){u->control|=0x401;if(!(rand()&1))u->flags|=4;else u->flags&=~4;}return;}if(available_flag[special][weapon]&0x10)n+=battle_percentage[special][skill][1];if(r<=n){if(!check_jump_attack(g,u,t)&&(*u->motion_flags&4))u->control|=0x802;return;}n+=battle_percentage[special][skill][2];if(r>n&&(available_flag[special][weapon]&0x100)){if((*u->motion_flags&4)&&u->charge>=u->max){u->charge=u->max;u->control|=0x1004;}return;}}wait_mode(u);}
