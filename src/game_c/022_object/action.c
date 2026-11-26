#include "region.h"
typedef unsigned long long u64;
typedef struct Owner {char pad[16];short max;char pad2[10];unsigned char inactive;} Owner;
typedef struct Model {char pad[36];u64 *flags;char pad2[24];float rotation[4],position[4];char pad3[240];float x,unused,z;} Model;
typedef struct Player {char pad[18];short stock;char pad2[4];short mapx,mapz;int aiming;Owner*owner;Model*model;} Player;
#if DW2_REGION >= DW2_REGION_US
extern struct {char pad[0x3e9e];unsigned short cheat;} maindata;
#else
extern struct {char pad[0x3e9c];int cheat;} maindata;
#endif
extern u64 pad_tr;extern int gGameMode;
extern void IncreaseSpecialPower(Owner*,int),ChangeHP(Owner*,int),player_algo(Owner*),get_pad_data(Player*),BowAiming(Player*),renew_frame(Owner*),GetItem(Player*),player_move(float*,float*);
extern int fptosi(float);
void action(Player*p){Model*m=p->model;float scale;
 if(maindata.cheat&&(pad_tr&4)){IncreaseSpecialPower(p->owner,p->owner->max);ChangeHP(p->owner,p->owner->max);p->stock=99;}
 if(gGameMode&8)player_algo(p->owner);
 else{get_pad_data(p);if((*m->flags&0x80000100ULL)==0x80000000ULL)BowAiming(p);else p->aiming=0;}
 renew_frame(p->owner);if(!p->owner->inactive)GetItem(p);
 if(!(gGameMode&8))player_move(m->position,m->rotation);
 scale=5000.0f;
 p->mapx=fptosi((float)fptosi(m->x)/scale);
 p->mapz=fptosi((float)fptosi(m->z)/scale);
}
