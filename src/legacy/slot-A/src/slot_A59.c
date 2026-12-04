typedef unsigned char u8;
typedef unsigned long long u64;
extern u8 ending_gulTexData[96],ending_gulClutData[9472],game_gulTexData[1600],csel_gulTexData[1440],main_gulClutData[23040],*gulTexData,*gulClutData;
extern u8 maindata[];
typedef struct {int prefix,flags;u8 pad[10];short timer,other;u8 pad2[6];int state;u8*info,*motion,*unused,*model;} Player;extern Player gPlayerData;
extern void InitAllObj(void),OpenFobjectFile(int),OpenGobjectFile(int),OpenCobjectFile(int),init_stage_graph_data(void),load_farscene(int),init_farscene(void),load_stage_light(int),init_light_cof(int),InitLight(void);
extern u64 LoadClut0ToAdr(void*,int,int,int,int,int),LoadClut0(void*,int,int,int);
extern u8*get_player_info_adr(void),*SetDispModel(u8*);
extern void init_player_pos(void*,void*),InitAimingTarget(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern float get_height2(void*,void*,int**,int);   /* (the position and normal vectors) */
#else
extern float get_height2(int,int,int**,int);
#endif
void change_gulbufdata(int mode){if(mode==2){gulTexData=ending_gulTexData;gulClutData=ending_gulClutData;}else if(mode==1){gulTexData=game_gulTexData;gulClutData=main_gulClutData;}else{gulTexData=csel_gulTexData;gulClutData=main_gulClutData;}}
void init_stage_data(void){int stage=maindata[0x3e91];InitAllObj();OpenFobjectFile(stage);OpenGobjectFile(stage);OpenCobjectFile(stage);init_stage_graph_data();load_farscene(maindata[0x3e91]);init_farscene();load_stage_light(stage);init_light_cof(15);InitLight();}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
float view_get_height(void*x,void*z){int one=1;int*list=&one;return get_height2(x,z,&list,1);}
#else
float view_get_height(int x,int z){int one=1;int*list=&one;return get_height2(x,z,&list,1);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void init_player(void){Player*d=&gPlayerData;u8*p=get_player_info_adr();d->info=p;d->motion=p+80;init_player_pos(p+(__SIZEOF_POINTER__ == 8 ? 0xc0 : 160),p+(__SIZEOF_POINTER__ == 8 ? 0xb0 : 144));   /* (the unit frame's GsCoord: 64-bit unit+0xb0) */d->timer=20;d->flags=0;d->other=0;d->state=0;d->model=SetDispModel(d->info);InitAimingTarget();}
#else
void init_player(void){Player*d=&gPlayerData;u8*p=get_player_info_adr();d->info=p;d->motion=p+80;init_player_pos(p+160,p+144);d->timer=20;d->flags=0;d->other=0;d->state=0;d->model=SetDispModel(d->info);InitAimingTarget();}
#endif
