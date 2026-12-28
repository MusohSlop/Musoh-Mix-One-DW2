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

#if DW2_PLATFORM == DW2_PLATFORM_PC
#include "dw2_game_status.h"
extern int dw2_pc_resume(void);
extern int dw2_pc_carry(int op, int slot, void *data, int size);
_Static_assert(sizeof gstatus == DW2_PROFILE_BYTES, "profile size changed");

/* The disc's own card has already been loaded. A language change may
   supply compatible, more recent state from the previous process. */
static int resume_pc_options(void)
{
#if DW2_REGION >= DW2_REGION_US
    extern unsigned char battle[DW2_BATTLE_BYTES] __asm__("gstatus2");
#endif
    if (!dw2_pc_resume())
        return 0;
    dw2_pc_carry(DW2_RESTORE_STATUS, DW2_PROFILE_SLOT, &gstatus, sizeof gstatus);
#if DW2_REGION >= DW2_REGION_US
    dw2_pc_carry(DW2_RESTORE_STATUS, DW2_BATTLE_SLOT, battle, sizeof battle);
#endif
    return 1;
}
#endif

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
  if (resume_pc_options()) {
      first = 0;
      skip = 1;
      last = state;
      previous = last;
      init_main_reload(1);
      state = 9;  /* options */
      break;
  }
#endif
  skip=1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: START skips the Koei and PAL logos on the first boot too, and goes on to the title as it does later */
  if(!OpeningLogoPlay(1)){iMovieSkipSet(1);if(!msPlayMovie(2)){iMovieSkipSet(1);if(!msPlayMovie(3))skip=0;}}
#else
  if(!OpeningLogoPlay(!first)){iMovieSkipSet(1);if(!msPlayMovie(2)){iMovieSkipSet(1);if(!msPlayMovie(3))skip=0;}}
#endif
  first=0;
  last=state;previous=last;state=3;init_main_reload(1);break;
 case 1:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* RunOpening reports -1 when the opening could not start (its buffers, its scene). The PS2 game takes every
     result but 0 as the player's START and opens the title on its mode menu; here an opening that showed
     nothing is not a START: the attract cycle goes on to what follows the opening, the demo. */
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
  if (resume_pc_options()) {
      first = 0;
      skip = 1;
      last = state;
      previous = last;
      init_main_reload(1);
      state = 9;  /* options */
      break;
  }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: START skips the Koei logo on the first boot too, and goes on to the title as it does later */
  iMovieSkipSet(1);skip=1;first=0;
#else
  iMovieSkipSet(first^1);skip=1;first=0;
#endif
  if(!msPlayMovie(0)){iMovieSkipSet(1);if(!msPlayMovie(1)){iMovieSkipSet(1);if(!msPlayMovie(2))skip=0;}}
  last=state;previous=last;state=3;init_main_reload(1);break;
 case 1:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* RunOpening reports -1 when the opening could not start (its buffers, its scene). The PS2 game takes every
     result but 0 as the player's START and opens the title on its mode menu; here an opening that showed
     nothing is not a START: the attract cycle goes on to what follows the opening, the demo. */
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
  if (resume_pc_options()) {
      first = 0;
      skip = 1;
      last = state;
      previous = last;
      init_main_reload(1);
      state = 7;  /* options */
      break;
  }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: START skips the Koei logo on the first boot too, and goes on to the title as it does later */
  iMovieSkipSet(1);skip=1;first=0;
#else
  iMovieSkipSet(first^1);skip=1;first=0;
#endif
  if(!msPlayMovie(0)){iMovieSkipSet(1);if(!msPlayMovie(1)){iMovieSkipSet(1);if(!msPlayMovie(2))skip=0;}}
  last=state;previous=last;state=3;init_main_reload(1);break;
 case 1:
#if DW2_PLATFORM == DW2_PLATFORM_PC
  /* RunOpening reports -1 when the opening could not start (its buffers, its scene). The PS2 game takes every
     result but 0 as the player's START and opens the title on its mode menu; here an opening that showed
     nothing is not a START: the attract cycle goes on to what follows the opening, the demo. */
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
