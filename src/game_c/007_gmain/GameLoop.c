#include "frame_parity.h"
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* GameLoop (0x20dfa0). Self-contained declarations; TODO move into include/007_gmain.h. */
#include "ee_macros.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_event_view.h"
#endif
/* Europe runs at 50 Hz: frame counts are 5/6 of the 60 Hz values. */
#if DW2_PAL
#define GLOOP_FR(n) ((n) * 5 / 6)
#else
#define GLOOP_FR(n) (n)
#endif
extern int wait_vsync(void);
typedef unsigned int Quad __attribute__((mode(TI)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the player's frame (021_frame.h Frame): angle at 0x64, its vectors from 0x70, pivot at 0x180 */
struct Actor459 {char p0[__SIZEOF_POINTER__ == 8 ? 0x64 : 0x44];float angle;char p1[8];Quad position;char p2[__SIZEOF_POINTER__ == 8 ? 0x100 : 0xf0];Quad previous,base;char p3[0x24];int flags;short state;};
#else
struct Actor459 {char p0[0x44];float angle;char p1[8];Quad position;char p2[0xf0];Quad previous,base;char p3[0x24];int flags;short state;};
#endif
struct Player459 {char p[32];void *unit;struct Actor459 *actor;char tail[8];};
#if DW2_REGION >= DW2_REGION_US
struct Main459 {char p[0x3e64];int time;char p2[0x29];unsigned char side;char p3[0xa];unsigned short continued;};
extern void GameLoopSave(void);
#else
struct Main459 {char p[0x3e64];int time;char p2[0x29];unsigned char side;};
#endif
struct Packet459 {char bytes[32];};
extern struct Player459 gPlayerData;
extern struct Main459 maindata;
extern struct Packet459 gVif1Packet[2];
extern unsigned int gGameMode,gGameModeSet,gGameModeClear;
extern volatile int g_bSoftReset;
extern volatile unsigned long long pad_tr;
extern void g_ClearEventStack(void),start_scienario_set(void),set_cof2light(int),SetDraw(int),msSeOn(unsigned int,unsigned int,unsigned char,unsigned char,unsigned char),fade_start(int,int,int),IntoBriefingPlayer(void),GameBriefingProc(void),ExitBriefingPlayer(void),algo_disp_check(void),CheckDispUnit(void),calc_unit_matrix(void),set_List_control(int),set_camera_player(struct Player459*),SetVibration(int,int,int),SetLight(void),SetView(void),CheckAttack(void),set_effects(void),MoveArrow(void),action(struct Player459*),MoveItem(void),move_comalgo(void),horse_action(void),MobjListCont(void),SetWeaponLocus(void),MKNJ_MoveName(void),EINF_MoveBan(void),IMES_MoveInfo(void),set_minimap(void),set_mainsprt(void),set_situation_disp(void),every_stage_anim_renew(void),dismount_horse(void*),g_WinCamSetBaseDynamic(int,const float*,float*,float*),SetViewBaseMATRIX(const float*,float),SetPlayerMotion(int),ClipDispUnit(void),g_EventSetFadeFlag(int),g_EventSetEndFlag(int),g_EventSaveFadeType(int),GetViewPos(Quad*),draw_stage(Quad*),draw_farscene(void),DrawItem(void),disp_shadows(void),disp_unit(void),DrawArrow(void),draw_stage_transparent(void),fade_set_alpha_fixed(struct Packet459*,int,int),draw_List_control(int),draw_minimap(void),DMES_MoveDrawFont(void),MKNJ_DrawName(void),EINF_DrawBan(void),IMES_DrawInfo(void),draw_mainsprt(void),KPutsVifTrans(void),fade_set_alpha(struct Packet459*,int),SMES_DrawMess(void),g_EventSetCinemaScope(struct Packet459*,int),msSePointEnv(void),kSndWrapFlush(int),SetClearColor(int,int,int);
extern int fade_set_time(void),kSndWrapBGMstatus(void),SMES_MoveMess(int),g_EventGetFadeFlag(void),g_EventGetEndFlag(void),g_EventGetCancelFlag(void);
static __inline__ int Frame(void){return DW2_FRAME_PARITY;}
static __inline__ void Toggle(unsigned int f){if(gGameMode&f)gGameModeClear|=f;else gGameModeSet|=f;}
int GameLoop(void)
{
 float view[4],winBase[4],rotation;
 int winCamera=0,previousStatus=0,timer=0,done;
 g_ClearEventStack();gGameModeSet=0;gGameModeClear=0;
#if DW2_REGION >= DW2_REGION_US
 if(!maindata.continued)
#endif
 start_scienario_set();wait_vsync();set_cof2light(15);SetDraw(1);
 for(;;){
#if DW2_REGION >= DW2_REGION_US
  GameLoopSave();
#endif
  if(g_bSoftReset){gGameMode|=0x200;break;}
  if(gGameMode&0x300)break;
  if(!(gGameMode&0x9fa)){if(gPlayerData.actor->flags&0x80)Toggle(1);}
  if(gGameMode&8){
   if(gGameMode&0xc0){if(fade_set_time())gGameModeSet|=0x100;}
   else if(maindata.time>=GLOOP_FR(3600)||(pad_tr&0x80008)){
    if(pad_tr&0x80008){msSeOn(8,2,112,64,60);gGameModeSet|=0x40;}else gGameModeSet|=0x80;
    fade_start(30,0,1);
   }
  }
  if(gGameMode&1){IntoBriefingPlayer();GameBriefingProc();ExitBriefingPlayer();gGameMode&=~1;}
  if(gGameMode&0x400){
   done=0;timer++;algo_disp_check();CheckDispUnit();calc_unit_matrix();
   if(timer<2)set_List_control(Frame());set_camera_player(&gPlayerData);
   switch(timer){
   case 1:break;
   case 105:SetVibration(1,40,255);SetVibration(0,60,1);done=1;break;
   default:if(timer>=106)done=1;break;
   }
   if(done)gGameModeClear|=0x400;if(done)timer=0;SetLight();SetView();
  }else if(gGameMode&0x1000){
   timer++;algo_disp_check();CheckDispUnit();calc_unit_matrix();set_List_control(Frame());set_camera_player(&gPlayerData);
   done=timer>=31;if(done)gGameModeClear|=0x1000;if(done)timer=0;SetLight();SetView();
  }else if(!(gGameMode&6)||(gGameMode&0x10)){
   CheckAttack();set_effects();MoveArrow();action(&gPlayerData);MoveItem();move_comalgo();horse_action();MobjListCont();set_List_control(Frame());CheckDispUnit();calc_unit_matrix();SetWeaponLocus();MKNJ_MoveName();EINF_MoveBan();IMES_MoveInfo();set_minimap();set_mainsprt();set_situation_disp();SetLight();set_camera_player(&gPlayerData);SetView();every_stage_anim_renew();
   if(gGameMode&0xe0){
    if(!(gGameMode&8)){
     int status=kSndWrapBGMstatus();
     if((previousStatus&status&1)&&(previousStatus&0x20)&&!(status&0x20)){
      if(gGameMode&0xc0){
       struct Actor459*a;
       dismount_horse(gPlayerData.unit);g_WinCamSetBaseDynamic(maindata.side,(const float*)&gPlayerData.actor->position,winBase,&rotation);
       a=gPlayerData.actor;ee_copy16(&a->position,winBase);ee_copy16(&a->previous,winBase);ee_copy16(&a->base,winBase);a->state=0;a->angle=rotation;SetViewBaseMATRIX(winBase,rotation);
       if(gGameMode&0x40)SetPlayerMotion(61);else SetPlayerMotion(57);
      }
      winCamera=1;
     }
     if(winCamera){ClipDispUnit();if((gGameMode&0x10)&&fade_set_time()){Toggle(0x10);Toggle(2);}}
     if(SMES_MoveMess(!status))gGameModeSet|=0x100;previousStatus=status;
    }
   }else if((gGameMode&0x10)&&fade_set_time()){Toggle(0x10);Toggle(2);}
  }else if(gGameMode&2){
   set_minimap();MoveArrow();horse_action();MobjListCont();set_List_control(Frame());
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if (dw2_wide_event(gGameMode, dw2_pc_wide())) {
    /* The director has just set this frame's camera. Release slots
       against that view, then admit the cast before their first draw. */
    SetView();
    CheckDispUnit();
    dw2_event_actors();
    calc_unit_matrix();
   } else
#endif
   {
    CheckDispUnit();calc_unit_matrix();SetView();
   }
   every_stage_anim_renew();
   if(fade_set_time()){
    if(g_EventGetFadeFlag())g_EventSetFadeFlag(0);
    else if(!g_EventGetEndFlag()&&g_EventGetCancelFlag()&&(pad_tr&MOD_PICK(SKIP_WITH_X,8,0x4008))){   /* SKIP WITH X (0x20e810) */
     g_EventSetEndFlag(1);if(!(gGameMode&8))fade_start(40,0,1);g_EventSaveFadeType(0);g_EventSetFadeFlag(1);
    }
   }
  }
  GetViewPos((Quad*)view);draw_stage((Quad*)view);draw_farscene();if(!(gGameMode&2))DrawItem();disp_shadows();disp_unit();DrawArrow();draw_stage_transparent();
  if(gGameMode&0x1400){int f=Frame();fade_set_alpha_fixed(&gVif1Packet[f],f,48);}
  {int *fp=(int*)DW2_FRAME_PARITY_ADDR;
  /* NO HUD (0x2c3234: the cheat points the morale gauge's packet into the player gauge's, and the pictures of
     the battle screen are lost with it): the map and the gauges, counts and clock are not drawn */
  draw_List_control(*fp);if(!MOD_ON(NO_HUD))draw_minimap();DMES_MoveDrawFont();
  if((gGameMode&0x12)!=2){
   MKNJ_DrawName();EINF_DrawBan();IMES_DrawInfo();if(!MOD_ON(NO_HUD))draw_mainsprt();KPutsVifTrans();
   if(gGameMode&0x10){int f=*fp;fade_set_alpha(&gVif1Packet[f],f);}else if(gGameMode&0xe0){if(gGameMode&8){int f=*fp;fade_set_alpha(&gVif1Packet[f],f);}else SMES_DrawMess();}
  }else{
   int f=*fp;g_EventSetCinemaScope(&gVif1Packet[f],f);
   if(g_EventGetEndFlag()){KPutsVifTrans();{int f=*fp;fade_set_alpha(&gVif1Packet[f],f);}}else{{int f=*fp;fade_set_alpha(&gVif1Packet[f],f);}KPutsVifTrans();}
  }
  }
  msSePointEnv();kSndWrapFlush(0);
  gGameMode=(gGameMode|gGameModeSet)&~gGameModeClear;gGameModeSet=0;gGameModeClear=0;wait_vsync();
 }
 SetClearColor(0,0,0);wait_vsync();wait_vsync();return gGameMode&0x100;
}
