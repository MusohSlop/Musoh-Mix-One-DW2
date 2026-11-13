typedef unsigned long long U64;
typedef struct {float x,y,z,w;} Vec;
typedef struct {char prefix[32];Vec position;char pad48[16];Vec minimum,maximum;} Collision;
typedef struct {char prefix[336];Vec position;} Model;
typedef struct {char prefix[12];short hp;} Unit;
typedef struct {char pad0[8];Unit*unit;char pad12[12];Model*model;char pad28[10];signed char active;char pad39[8633];} Display;
typedef struct {Collision*object;char pad4[2];unsigned char state;char pad7[57];} Fragment;
typedef struct Moving Moving;struct Moving{char pad0[68];Moving*next;Collision*object;int pad76;U64 flags;};
typedef struct {char prefix[16017];unsigned char stage;char tail[14];} Main;
typedef struct {char prefix[28];int damage;} Attack;
extern Main maindata;extern Display*gDData;extern Fragment*pFragRockHead;extern int fragRockNum;extern Moving*pMobjHead;extern Attack gAtkDataFallen;
extern int CheckMobjEventFlag(int);extern void set_damage2(Unit*,Unit*,Attack*);
static inline float Magnitude(float v){union{float f;unsigned u;}x;x.f=v;x.u&=0x7fffffffU;return x.f;}
static inline int Hit(Collision*o,Model*m){float width=(o->maximum.x+50.0f-o->minimum.x)*0.5f;float height=(o->maximum.y+170.0f-o->minimum.y)*0.5f;return Magnitude(o->position.x-m->position.x)<width&&Magnitude(o->position.z-m->position.z)<width&&Magnitude(o->position.y-m->position.y)<height;}
void CheckHitFallenObject(void){Display*d;int n;if(maindata.stage==0){if(!CheckMobjEventFlag(6))return;}else if(maindata.stage==7){if(!CheckMobjEventFlag(6)&&!CheckMobjEventFlag(7))return;}else if(maindata.stage==2){if(!CheckMobjEventFlag(21))return;}else return;
 d=gDData;for(n=0;n<27;n++,d++){if(d->active){Fragment*f=pFragRockHead;int i;Moving*m;for(i=0;i<fragRockNum;i++,f++){if(f->state==2){Collision*o=f->object;Model*m=d->model;float width=(o->maximum.x+50.0f-o->minimum.x)*0.5f,height=(o->maximum.y+170.0f-o->minimum.y)*0.5f;if(Magnitude(o->position.x-m->position.x)<width&&Magnitude(o->position.z-m->position.z)<width&&Magnitude(o->position.y-m->position.y)<height){int hp=d->unit->hp;int amount=hp/2;gAtkDataFallen.damage=amount<hp-1?amount:hp-1;set_damage2(d->unit,d->unit,&gAtkDataFallen);f->state=3;break;}}}
 for(m=pMobjHead;m;m=m->next){if((m->flags&(0xffffULL<<40))==(0x8140ULL<<34)){Collision*o=m->object;Model*model=d->model;float width=(o->maximum.x+50.0f-o->minimum.x)*0.5f,height=(o->maximum.y+170.0f-o->minimum.y)*0.5f;if(Magnitude(o->position.x-model->position.x)<width&&Magnitude(o->position.z-model->position.z)<width&&Magnitude(o->position.y-model->position.y)<height){int hp=d->unit->hp;int amount=hp*3/4;gAtkDataFallen.damage=amount<hp-1?amount:hp-1;set_damage2(d->unit,d->unit,&gAtkDataFallen);break;}}}}}
}
