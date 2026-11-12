typedef struct {char pad[14];unsigned char flags,commander,pad16[3],kind,pad20[12];} Def;
typedef struct {char pad[30];unsigned char x,y,pad32[6],flags,pad39[5];short total;char pad46[2];unsigned char side,pad49[3],index,pad53[4],hidden,army,pad59[17];Def *definition;} Group;
typedef struct {unsigned short units[200];unsigned char unitflags[200];int group,count,pointer,length;char pad[24];int total;char pad644[12];} Army;
typedef struct {Army armies[2][12];char pad[0x3e38-24*656];unsigned char player;char pad1[7];int counts[2];char pad2[0x3e91-0x3e48];unsigned char stage;} Main;
extern Main maindata;extern Group group_info[2][255];extern Def group_def_data[2][255];
extern unsigned char field_wall_data[33][33],scenario_data[8][272];
extern struct {char pad[60];void *scenario;char rest[16];} algo_buff;
extern void read_data(void),default_data_revision(void),set_player_num(void),init_maindata_for_algo(void),init_player_for_algo(unsigned char*),init_army_data(int,int,int),init_maindata_unit_cnt(int,int),init_map_info(void),scenario_apear_army(int,int);
extern int get_army_id(int,int);
static inline Group *get_group(int side,int index){return (Group*)((char*)group_info+(side*sizeof(group_info[0])+index*sizeof(Group)));}
static inline Army *get_army(int side,int index){return (Army*)((char*)&maindata+(side*sizeof(maindata.armies[0])+index*sizeof(Army)));}
static inline void reset_player_army(void){int player=maindata.player,j;Army *a=&maindata.armies[0][11];a->group=player;for(j=0;j<200;j++){a->unitflags[j]=0;a->units[j]=0;}a->pointer=0;a->length=360000;}
void set_army_data(void) {
 unsigned char pos[2],army;int side,index;Group *g,*leader;Def *d;Army *a;int count;
 algo_buff.scenario=scenario_data[maindata.stage];read_data();default_data_revision();set_player_num();init_maindata_for_algo();init_player_for_algo(pos);
 g=group_info[0];d=group_def_data[0];
 for(side=0;side<2;side++) {
  army=0;
  for(index=0;index<255;index++,g++,d++) {
   g->side=side;g->index=index;g->definition=d;g->flags=d->flags;
   if(side==0 && index==maindata.player)g->hidden=0;
   else if(!g->flags || d->kind==1 || d->kind==2 || d->kind==4)g->hidden=1;
   else if(field_wall_data[g->x*2+1][g->y*2+1]&4)g->hidden=1;
   else g->hidden=0;
   if(d->commander==index){g->army=army;init_army_data(side,army,index);army++;}
  }
 }
 reset_player_army();
 g=group_info[0];
 for(side=0;side<2;side++) {
  for(index=0;index<255;index++,g++) {
   int commander=g->definition->commander;int army_id,total;
   leader=get_group(side,commander);
   if(leader->definition->commander==commander)army_id=leader->army;
   else army_id=get_army_id(side,leader->definition->commander);
   g->army=army_id;total=g->total;get_army(side,g->army)->total+=total;
   get_army(side,g->army)->count++;
  }
 }
 g=group_info[0];
 for(side=0;side<2;side++) {
  count=maindata.counts[side];
  for(index=0;index<255;index++,g++)if(!g->hidden)count+=g->flags;
  init_maindata_unit_cnt(side,count);
 }
 init_map_info();g=&group_info[0][maindata.player];if(g->definition->kind==2)scenario_apear_army(0,g->army);
}
