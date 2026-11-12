extern "C" {
typedef unsigned long long U64;
typedef union Flags{U64 packed;struct{unsigned char p[4],active,side,p1,type;}b;}Flags;
typedef struct Unit{unsigned char p[16];Flags flags;unsigned char targetunit,targetgroup,mode,group,dead,p1[0x2f],mask;}Unit;
typedef struct Units{unsigned char p[0x14d2];short id;unsigned char p1[12];}Units;
typedef struct Group{unsigned char p[0x31],mode,p1,target,p2[0x1c];}Group;
extern unsigned int gGameMode;extern Units*unit_group;extern Group group_info[2][255];
static inline Units& GroupData(int index){return unit_group[index];}
void change_attack_target(Unit*u,Unit*v){if(u->flags.b.side==v->flags.b.side||(gGameMode&0x12)||!(u->mask&v->mask))return;if(!v->dead&&v->group<145){int id=GroupData(v->group).id;if(id<255){Group*g=&group_info[v->flags.b.side][id];if(u->mask&&(g->mode==3||g->mode==4||g->mode==0)){g->mode=2;v->targetgroup=u->group;v->mode=2;g->target=unit_group[u->group].id;}}}if(((gGameMode&8)||(v->flags.packed&0xff0000ff00000000ULL))&&!v->dead){v->targetgroup=u->group;v->targetunit=u->flags.b.active;}}

}
