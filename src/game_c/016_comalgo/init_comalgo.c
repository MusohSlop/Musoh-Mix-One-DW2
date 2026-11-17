typedef unsigned char u8;typedef unsigned short u16;
typedef struct Def {u16 x,z;u8 direction,dest,pad6[2];u16 hp;u8 character,state,pad12[2],units,leader,category,pad17,type,behavior,pad20,target,pad22[10];}Def;
typedef struct Group {float x,z,oldx,oldz,targetx,targetz,angle;u8 direction,pad29,from[2],near[2],dest[2],oldDest[2],units,pad39;short timer,hp,current,max;u8 side,move,wait,killer,index,slot,flags,field,target,inactive,army,kills;short timer2,totalKills;int score;short a44,a46,a48;u8 a4a,level;Def*def;}Group;
typedef struct Unit {u8 pad[5330];short index,enabled;u8 end[10];}Unit;
typedef struct Army {short members[200];u8 modes[200];int leader,count,unknown,initial;u8 pad[24];int hp;u8 end[12];}Army;
typedef struct Main {Army army[2][12];u8 pad[176];Unit*player;u8 pad1[4],playerIndex,pad2[7];int unitCounts[2];u8 pad3[73],stage,pad4[15];}Main;
typedef struct Algo {u8 p0[2],f2,f3;int f4;u8 p8[4],f12,f13,f14,p15,states[44];void*scenario;int bgm;u8 rest[12];}Algo;
typedef struct UnitData {u8 p[6],level;}UnitData;
extern Unit*unit_group;extern Algo algo_buff;extern Main maindata;extern u8 scenario_data[8][272];extern Def group_def_data[2][255];extern Group group_info[2][255];extern UnitData unit_data_table[256];extern u8 field_wall_data[33][33];
extern void*memalign(int,int);extern int NowBgmVolumGet(void),fptosi(float);extern void env_sound_set(int),read_data(void),default_data_revision(void),set_player_num(void),srand(unsigned),init_map_info(void),init_maindata_for_algo(void),init_player_for_algo(u8*),base_field_calc(Group*,float*),init_army_data(int,int,int),set_map_info(void),change_map_info_status(void),set_to_unit_group(Group*,Unit*,int),calc_mutual_dist(int),get_next_field(Group*),init_maindata_unit_cnt(int,int),scenario_open_door_init(void),calc_total_morale(void),scenario_apear_army(int,int,int);
extern void get_nearest_ud_point(u8 *from, u8 *to, int side, u8 flags);
extern int get_army_id(int,int),check_player_around(Group*);
static inline float NormalAngle(float a){if(a>3.1415927410125732f)a-=6.2831854820251465f;else if(a<=-3.1415927410125732f)a+=6.2831854820251465f;return a;}
static inline void InitializeGroup(Group*g,int side,int i,float x,float z){g->field=0;g->move=0;g->side=side;g->index=i;g->kills=0;g->totalKills=0;g->score=0;
   g->targetx = g->x = g->oldx = x;
   g->targetz = g->z = g->oldz = z;
   g->target=255;g->timer2=240;}
static inline void MakePoint(float x,float z,u8*point){point[0]=fptosi(x)/5000;point[1]=fptosi(z)/5000;}
/* Use 32-bit EE addresses to keep the record scan linear across both rows. */
static inline void *AdvanceRecord(void *record, unsigned int size){
 return (void *)((unsigned int)record + size);
}
void init_comalgo(void){
 int side,i,j;u8 army;Group*g;Def*d;float position[2];u8 point[2];u8 playerPoint[2];
 unit_group=memalign(16,774880);
 algo_buff.f13=0;algo_buff.f3=0;algo_buff.f2=0;algo_buff.scenario=scenario_data[maindata.stage];algo_buff.f12=0;algo_buff.f4=0;algo_buff.f14=0;
 algo_buff.bgm=NowBgmVolumGet();env_sound_set(1);
 {u8*p=&algo_buff.states[43];for(side=43;side>=0;side--)*p--=0;}
 read_data();default_data_revision();set_player_num();srand(*(volatile unsigned*)0x10000800);init_map_info();
 {Unit*u=unit_group;int k;for(k=144;k>=0;k--,u++){u->index=255;u->enabled=1;}}
 init_maindata_for_algo();maindata.player=&unit_group[144];init_player_for_algo(playerPoint);
 g=&group_info[0][0];d=&group_def_data[0][0];
 for(side=0;side<2;side++){
  army=0;
  for(i=0;i<255;i++,
      g=AdvanceRecord(g,sizeof(*g)),d=AdvanceRecord(d,sizeof(*d))){
   g->def=d;
   position[0]=(float)d->x*100.0f;position[1]=(float)d->z*100.0f;
   MakePoint(position[0],position[1],point);
   InitializeGroup(g,side,i,(float)d->x*100.0f,(float)d->z*100.0f);
   base_field_calc(g,&g->x);
   g->from[0]=g->dest[0];g->from[1]=g->dest[1];g->oldDest[0]=g->dest[0];g->oldDest[1]=g->dest[1];
   g->angle=NormalAngle((float)d->direction*45.0f*3.1415927410125732f/180.0f);
   g->direction=d->direction;g->timer=0;g->a4a=0;g->a48=640;g->a46=640;g->a44=640;
   g->level=unit_data_table[d->character].level;g->units=d->units;g->hp=d->hp;
   g->max=g->current=d->hp+((d->hp*2)/3)*(d->units-1);
   if(side==0&&i==maindata.playerIndex){g->inactive=0;g->slot=144;g->wait=1;}
   else {
    g->slot=145;
    if(!d->dest){d->dest=(g->from[0]<<4)|g->from[1];g->wait=1;}
    else if((d->dest>>4)==g->from[0]&&(d->dest&15)==g->from[1])g->wait=1;else g->wait=0;
    if(d->type!=3&&d->target==maindata.playerIndex)d->target=0;
    if(!g->units||d->behavior==1||d->behavior==2||d->behavior==4)g->inactive=1;
    else if(field_wall_data[g->from[0]*2+1][g->from[1]*2+1]&4)g->inactive=1;else g->inactive=0;
   }
   if(d->leader==i){g->army=army;init_army_data(side,army,i);army++;}
  }
 }
 {Army*a;int k;maindata.army[0][11].leader=maindata.playerIndex;a=&maindata.army[0][11];
 for(k=0;k<200;k++){a->modes[k]=0;a->members[k]=0;}
 a->initial=360000;a->unknown=0;}
 g=&group_info[0][0];
 for(side=0;side<2;side++)for(i=254;i>=0;i--,g=AdvanceRecord(g,sizeof(*g))){
  int leader_offset = g->def->leader * (int)sizeof(Group);
  int side_offset = side * (int)sizeof(group_info[0]);
  Group *leader = (Group *)((u8 *)&group_info + (leader_offset + side_offset));
  g->army=leader->def->leader==g->def->leader?leader->army:get_army_id(side,leader->def->leader);
  {
   int army_side_offset = side * (int)sizeof(maindata.army[0]);
   int army_offset = g->army * (int)sizeof(Army);
   Army *roster = (Army *)((u8 *)&maindata + (army_offset + army_side_offset));
   roster->hp += g->current;
   army_offset = g->army * (int)sizeof(Army);
   roster = (Army *)((u8 *)&maindata + (army_offset + army_side_offset));
   roster->count++;
  }
 }
 set_map_info();change_map_info_status();g=&group_info[0][0];
 for(side=0;side<2;side++)for(i=0;i<255;i++,g=AdvanceRecord(g,sizeof(*g))){
  if(!g->inactive){g->near[1]=0;g->near[0]=0;get_nearest_ud_point(g->dest,g->near,side,g->flags);}
  if(side==0&&i==maindata.playerIndex){g->slot=144;set_to_unit_group(g,&unit_group[144],1);}
  else if(!g->inactive&&check_player_around(g)){
   unsigned offset;
   for (j = 0, offset = 0; j < 144; j++, offset += sizeof(*unit_group)) {
    if (((Unit *)((u8 *)unit_group + offset))->index == 255) {
     g->slot = j;
     set_to_unit_group(g, (Unit *)((u8 *)unit_group + offset), 1);
     break;
    }
   }
  }
 }
 calc_mutual_dist(1);g=&group_info[0][0];
 for(side=1;side>=0;side--)for(i=254;i>=0;i--,g=AdvanceRecord(g,sizeof(*g))){
  if(!g->inactive){int t=g->def->type;if(!((t==2||t==5||t==7||t==4||t==8)&&g->wait&&g->move!=4))get_next_field(g);}
 }
 g=&group_info[0][0];for(side=0;side<2;side++){
  int n=maindata.unitCounts[side];
  for(i=254;i>=0;i--,g=AdvanceRecord(g,sizeof(*g)))if(!g->inactive)n+=g->units;
  init_maindata_unit_cnt(side,n);
 }
 scenario_open_door_init();g=&group_info[0][maindata.playerIndex];g->def->state=254;calc_total_morale();g=&group_info[0][maindata.playerIndex];if(g->def->behavior==2)scenario_apear_army(0,g->army,2);
}
