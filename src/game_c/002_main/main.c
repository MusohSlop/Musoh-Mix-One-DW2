#include "region.h"
#include "platform.h"
typedef unsigned long long u64;typedef unsigned char u8;
typedef struct Status {u64 data[1012];} Status;
#if DW2_REGION >= DW2_REGION_US
extern Status gstatus,gstatus_init;
extern int gGameMode;
extern struct {u8 pad[0x3e90];u8 character;u8 pad1[3];int mode;u8 pad2[4];unsigned short resume;} maindata;
extern struct {u8 pad[0x12c01];u8 musou_saved;u8 pad1[0x25811-0x12c02];u8 free_saved;} gstatus2;
#else
extern Status gstatus,gstatus_init;
extern int gGameMode;
extern struct {u8 pad[0x3e90];u8 character;u8 pad1[3];int mode;} maindata;
#endif
extern void init_system(void),init_main(void),init_main_reload(int),MusouMCardGameStart(void),iMovieSkipSet(int),get_can_use_demo(int*,int*,int*),char_stage_set_for_demo(int,int,int),init_start_player_data(int),engi_mode_flow(int),free_mode_flow(void),OptionMain(void);
extern int GameMain(void),msPlayMovie(int),StartOpening(int,int),TITLE_Main(int,int),charsel_main(void);
#if DW2_REGION >= DW2_REGION_EU
/* OpeningLogoPlay (its own unit, OpeningLogoPlay.c) is inlined here in the original. */
static inline int OpeningLogoPlay(int mode){
 int result=1;
 if(!mode){iMovieSkipSet(0);result=0;msPlayMovie(0);iMovieSkipSet(0);msPlayMovie(1);}
 else{iMovieSkipSet(1);if(!msPlayMovie(0)){iMovieSkipSet(1);if(!msPlayMovie(1))result=0;}}
 return result;
}
int main(void){
 int state=0,previous=0,skip=0,last=0,first=1;
 init_system();init_main();init_main_reload(0);gstatus=gstatus_init;gstatus2.musou_saved=0;gstatus2.free_saved=0;MusouMCardGameStart();
 for(;;){switch(state){
 case 0:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* (PC) Started by the run before to carry on in the option screen (another text language was chosen on its
     TEXT row: port/include/pc_option_rows.h): no logos; the settings and the game in hand as that run had them;
     straight into the option screen. The title's mode menu follows it as it always does. */
  {extern int dw2_pc_resume(void),dw2_pc_carry(int,int,void*,int);extern unsigned char dw2_gstatus2_bytes[] __asm__("gstatus2");
   if(dw2_pc_resume()){dw2_pc_carry(1,0,&gstatus,sizeof gstatus);dw2_pc_carry(1,1,dw2_gstatus2_bytes,38412*4);first=0;skip=1;last=state;previous=last;init_main_reload(1);state=9;break;}}
#endif
  skip=1;
  if(!OpeningLogoPlay(!first)){iMovieSkipSet(1);if(!msPlayMovie(2)){iMovieSkipSet(1);if(!msPlayMovie(3))skip=0;}}
  first=0;
  last=state;previous=last;state=3;init_main_reload(1);break;
 case 1:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* The attract opening is not in the PC build yet: RunOpening (port/src/opening_stub.c) reports -1, "could not
     start". The PS2 game takes every result but 0 as the player's START and opens the title on its mode menu.
     With no opening to show or skip, the attract cycle goes straight on to what follows the opening: the demo. */
  {int opened=StartOpening(1,7);if(opened==-1){last=state;state=2;break;}skip=opened!=0;last=state;previous=last;state=3;}break;
#else
  skip=StartOpening(1,7)!=0;last=state;previous=last;state=3;break;
#endif
 case 2:{
  int character,stage,mode;gGameMode=8;maindata.resume=0;get_can_use_demo(&character,&stage,&mode);skip=1;
  char_stage_set_for_demo(character,stage,mode);init_start_player_data(maindata.character);GameMain();
  if(gGameMode&128){iMovieSkipSet(1);if(!msPlayMovie(4))skip=0;init_main_reload(1);}
  last=state;gGameMode=0;previous=last;state=3;break;
 }
 case 3:
  state=TITLE_Main(previous,skip);
  if(state==3){state=1;if(last){state=2;if(last!=1)state=0;}}previous=3;break;
 case 4:
  maindata.mode=4;maindata.resume=0;if(charsel_main())engi_mode_flow(0);previous=state;skip=1;state=3;break;
 case 5:
  maindata.mode=4;maindata.resume=0;previous=state;skip=1;engi_mode_flow(1);state=3;break;
 case 6:
  if(gstatus2.musou_saved)maindata.resume=1;else maindata.resume=0;
  maindata.mode=4;previous=state;skip=1;engi_mode_flow(1);state=3;break;
 case 7:
  maindata.mode=7;maindata.resume=0;if(charsel_main()){skip=1;free_mode_flow();}previous=state;skip=1;state=3;break;
 case 8:
  if(gstatus2.free_saved)maindata.resume=1;else maindata.resume=0;
  if(maindata.resume)free_mode_flow();else if(charsel_main())free_mode_flow();
  previous=state;skip=1;state=3;break;
 case 9:
  OptionMain();previous=state;skip=1;state=3;break;
 default:state=0;break;
 }}
}
#elif DW2_REGION >= DW2_REGION_US
int main(void){
 int state=0,previous=0,skip=0,last=0,first=1;
 init_system();init_main();init_main_reload(0);gstatus=gstatus_init;gstatus2.musou_saved=0;gstatus2.free_saved=0;MusouMCardGameStart();
 for(;;){switch(state){
 case 0:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* (PC) Started by the run before to carry on in the option screen (another text language was chosen on its
     TEXT row: port/include/pc_option_rows.h): no logos; the settings and the game in hand as that run had them;
     straight into the option screen. The title's mode menu follows it as it always does. */
  {extern int dw2_pc_resume(void),dw2_pc_carry(int,int,void*,int);extern unsigned char dw2_gstatus2_bytes[] __asm__("gstatus2");
   if(dw2_pc_resume()){dw2_pc_carry(1,0,&gstatus,sizeof gstatus);dw2_pc_carry(1,1,dw2_gstatus2_bytes,38412*4);first=0;skip=1;last=state;previous=last;init_main_reload(1);state=9;break;}}
#endif
  iMovieSkipSet(first^1);skip=1;first=0;
  if(!msPlayMovie(0)){iMovieSkipSet(1);if(!msPlayMovie(1)){iMovieSkipSet(1);if(!msPlayMovie(2))skip=0;}}
  last=state;previous=last;state=3;init_main_reload(1);break;
 case 1:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* The attract opening is not in the PC build yet: RunOpening (port/src/opening_stub.c) reports -1, "could not
     start". The PS2 game takes every result but 0 as the player's START and opens the title on its mode menu.
     With no opening to show or skip, the attract cycle goes straight on to what follows the opening: the demo. */
  {int opened=StartOpening(1,7);if(opened==-1){last=state;state=2;break;}skip=opened!=0;last=state;previous=last;state=3;}break;
#else
  skip=StartOpening(1,7)!=0;last=state;previous=last;state=3;break;
#endif
 case 2:{
  int character,stage,mode;gGameMode=8;maindata.resume=0;get_can_use_demo(&character,&stage,&mode);skip=1;
  char_stage_set_for_demo(character,stage,mode);init_start_player_data(maindata.character);GameMain();
  if(gGameMode&128){iMovieSkipSet(1);if(!msPlayMovie(3))skip=0;init_main_reload(1);}
  last=state;gGameMode=0;previous=last;state=3;break;
 }
 case 3:
  state=TITLE_Main(previous,skip);
  if(state==3){state=1;if(last){state=2;if(last!=1)state=0;}}previous=3;break;
 case 4:
  maindata.mode=4;maindata.resume=0;if(charsel_main())engi_mode_flow(0);previous=state;skip=1;state=3;break;
 case 5:
  maindata.mode=4;maindata.resume=0;previous=state;skip=1;engi_mode_flow(1);state=3;break;
 case 6:
  if(gstatus2.musou_saved)maindata.resume=1;else maindata.resume=0;
  maindata.mode=4;previous=state;skip=1;engi_mode_flow(1);state=3;break;
 case 7:
  maindata.mode=7;maindata.resume=0;if(charsel_main()){skip=1;free_mode_flow();}previous=state;skip=1;state=3;break;
 case 8:
  if(gstatus2.free_saved)maindata.resume=1;else maindata.resume=0;
  if(maindata.resume)free_mode_flow();else if(charsel_main())free_mode_flow();
  previous=state;skip=1;state=3;break;
 case 9:
  OptionMain();previous=state;skip=1;state=3;break;
 default:state=0;break;
 }}
}
#else
int main(void){
 int state=0,previous=0,skip=0,last=0,first=1;
 init_system();init_main();init_main_reload(0);gstatus_init=gstatus;MusouMCardGameStart();
 for(;;){switch(state){
 case 0:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* (PC) Started by the run before to carry on in the option screen (another text language was chosen on its
     TEXT row: port/include/pc_option_rows.h): no logos; the settings and the game in hand as that run had them;
     straight into the option screen. The title's mode menu follows it as it always does. */
  {extern int dw2_pc_resume(void),dw2_pc_carry(int,int,void*,int);
   if(dw2_pc_resume()){dw2_pc_carry(1,0,&gstatus,sizeof gstatus);first=0;skip=1;last=state;previous=last;init_main_reload(1);state=7;break;}}
#endif
  iMovieSkipSet(first^1);skip=1;first=0;
  if(!msPlayMovie(0)){iMovieSkipSet(1);if(!msPlayMovie(1)){iMovieSkipSet(1);if(!msPlayMovie(2))skip=0;}}
  last=state;previous=last;state=3;init_main_reload(1);break;
 case 1:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* The attract opening is not in the PC build yet: RunOpening (port/src/opening_stub.c) reports -1, "could not
     start". The PS2 game takes every result but 0 as the player's START and opens the title on its mode menu.
     With no opening to show or skip, the attract cycle goes straight on to what follows the opening: the demo. */
  {int opened=StartOpening(1,7);if(opened==-1){last=state;state=2;break;}skip=opened!=0;last=state;previous=last;state=3;}break;
#else
  skip=StartOpening(1,7)!=0;last=state;previous=last;state=3;break;
#endif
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
#endif
