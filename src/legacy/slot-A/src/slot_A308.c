typedef unsigned long long u64;typedef unsigned char u8;
typedef struct Status {u64 data[1012];} Status;
extern Status gstatus,gstatus_init;
extern int gGameMode;
extern struct {u8 pad[0x3e90];u8 character;u8 pad1[3];int mode;} maindata;
extern void init_system(void),init_main(void),init_main_reload(int),MusouMCardGameStart(void),iMovieSkipSet(int),get_can_use_demo(int*,int*,int*),char_stage_set_for_demo(int,int,int),init_start_player_data(int),engi_mode_flow(int),free_mode_flow(void),OptionMain(void);
extern int GameMain(void),msPlayMovie(int),StartOpening(int,int),TITLE_Main(int,int),charsel_main(void);
int main(void){
 int state=0,previous=0,skip=0,last=0,first=1;
 init_system();init_main();init_main_reload(0);gstatus_init=gstatus;MusouMCardGameStart();
 for(;;){switch(state){
 case 0:
  iMovieSkipSet(first^1);skip=1;first=0;
  if(!msPlayMovie(0)){iMovieSkipSet(1);if(!msPlayMovie(1)){iMovieSkipSet(1);if(!msPlayMovie(2))skip=0;}}
  last=state;previous=last;state=3;init_main_reload(1);break;
 case 1:
  skip=StartOpening(1,7)!=0;last=state;previous=last;state=3;break;
 case 2:{
  int character,stage,mode;gGameMode=8;get_can_use_demo(&character,&stage,&mode);skip=1;
  char_stage_set_for_demo(character,stage,mode);init_start_player_data(maindata.character);GameMain();
  if(gGameMode&128){iMovieSkipSet(1);if(!msPlayMovie(3))skip=0;init_main_reload(1);}
  last=state;gGameMode=0;previous=last;state=3;break;
 }
 case 3:
  state=TITLE_Main(previous,skip);
  if(state==3){state=1;if(last){state=2;if(last!=1)state=0;}}previous=3;break;
 case 4:
  maindata.mode=4;if(charsel_main())engi_mode_flow(0);previous=state;skip=1;state=3;break;
 case 5:
  maindata.mode=4;previous=state;skip=1;engi_mode_flow(1);state=3;break;
 case 6:
  maindata.mode=6;if(charsel_main()){skip=1;free_mode_flow();}previous=state;skip=1;state=3;break;
 case 7:
  OptionMain();previous=state;skip=1;state=3;break;
 default:state=0;break;
 }}
}
