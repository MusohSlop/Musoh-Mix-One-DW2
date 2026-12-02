#include "frame_parity.h"
typedef struct __attribute__((aligned(8))) Hit{float v[8];}Hit;
typedef struct Chara{Hit hit[9];unsigned char p[16];}Chara;
typedef struct Info{unsigned char p[0x26];unsigned char id;}Info;
typedef struct Attack{unsigned int p;unsigned short flags;unsigned char p1[2],mask;}Attack;
typedef struct Motion{unsigned char p[0x2c];Attack*attack;unsigned char p1[0x120];float pos[4];unsigned char p2[0x20];float ground;}Motion;
typedef struct Weapon{Hit*hit;unsigned int p;int part;unsigned char p2[0xeb4];}Weapon;
typedef struct Matrix{float v[16];}Matrix;typedef struct Part{unsigned char p[0x80];Matrix*matrix[2];unsigned char p1[8];}Part;
typedef struct Unit{unsigned char p[8];Info*info;Part*parts;unsigned char p1[8];Motion*motion;unsigned char p2[0x1244];Weapon weapon[2];}Unit;
extern signed char gHitPartID[];extern Chara gCharaParam[];extern int check_hit_part(Part*,Hit*,float*,float),check_uchiai(Info*,Info*);extern void set_damage0(Info*,Info*,Attack*,float*);
int check_hit(Unit*u,Unit*target){Hit copy;float range=170.0f;float pos[4],scale=1.0f;int hit=0,i;pos[0]=target->motion->pos[0];pos[1]=target->motion->ground;pos[2]=target->motion->pos[2];if(u->motion->attack->flags&0x1000)scale=2.0f;for(i=0;i<2;i++){Hit*h;int part,kind=(u->motion->attack->mask>>(i*4))&15;if(!kind)continue;if(kind==1){int ofs=i*sizeof(Weapon);part=((Weapon*)((char*)u->weapon+ofs))->part;h=((Weapon*)((char*)u->weapon+ofs))->hit;}else{h=&gCharaParam[u->info->id].hit[kind-1];part=gHitPartID[kind-1]+i;}if(!h)continue;copy=*h;copy.v[3]*=scale;if(!check_hit_part(&u->parts[part],&copy,pos,range))continue;if(check_uchiai(u->info,target->info)){hit=2;break;}if(u->motion->attack->flags&0x200){Matrix*m=u->parts[part].matrix[(DW2_FRAME_PARITY)^1];pos[0]=m->v[12];pos[1]=m->v[13];pos[2]=m->v[14];set_damage0(u->info,target->info,u->motion->attack,pos);}else set_damage0(u->info,target->info,u->motion->attack,u->motion->pos);hit=1;break;}return hit;}
