typedef struct Unit{unsigned char pad[0x14];unsigned char active;unsigned char pad2[6];unsigned char kind,flag1,flag2;unsigned char pad3[0x82];float pos[4];unsigned char pad4[0x130];unsigned char hidden;unsigned char pad5[0x6f];}Unit;
typedef struct Group{Unit unit[9];unsigned char side,pad;short index;unsigned short disabled;unsigned char tail[10];}Group;
extern Group*unit_group;
extern int bInViewVolumeXZ(const float*);
extern void SetDispList(Unit*,int);
void algo_disp_check(void){int i,j;Group*g=unit_group;for(i=0;i<145;i++,g++){if(!g->disabled&&g->index<255){Unit*u=g->unit;for(j=0;j<9;j++,u++){if((u->kind!=144||u->active)&&(!u->flag1||u->flag2)&&!u->hidden){int v=bInViewVolumeXZ(u->pos);if(v)SetDispList(u,v);}}}}}
