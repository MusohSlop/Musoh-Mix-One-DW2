typedef struct {short value,max;} Timer;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[12];short life,old_life,max_life,muso;char pad2[92]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; char dw2_pad2_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_pad2_8c_90[128]; void *dw2_p110[3]; char dw2_dw2_dw2_pad2_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_dw2_pad2_8c_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_pad2_8c_1a0[92]; void *dw2_p1fc; char dw2_pad2_200[28]; void *dw2_p21c; char dw2_pad2_220[32];Timer timers[3];char tail[4];} Unit;
#else
typedef struct {char pad[12];short life,old_life,max_life,muso;char pad2[556];Timer timers[3];char tail[4];} Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[__SIZEOF_POINTER__ == 8 ? 0x1c8 : 408];unsigned short flags;} PlayerState;   /* (64-bit: 021_frame.h Frame, input at 0x1c8) */
#else
typedef struct {char pad[408];unsigned short flags;} PlayerState;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[18];short arrows;char pad2[12]; void *dw2_p20;PlayerState *state;} PlayerData;
#else
typedef struct {char pad[18];short arrows;char pad2[16];PlayerState *state;} PlayerData;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct {char pad[15920];int dw2_player_off;} MainData;   /* the player's unit: DW2_MAIN_UNIT */
#else
typedef struct {char pad[15920];Unit *player;} MainData;
#endif
extern MainData maindata;
extern PlayerData gPlayerData;
extern int GdPlMaxLenNow,GdPlLifeLenNow,GdPlLifeLenTimer,GdPlMusoLenNow,GdPlMusoTimer,GdPlYumiCount,GdPlMusoRGB[4],GdPlTimeLen[3];
void GDISP_MovePlayer(void) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 Unit *unit=DW2_MAIN_UNIT(Unit,maindata.dw2_player_off);
#else
 Unit *unit=maindata.player;
#endif
 PlayerData *player=&gPlayerData;
 int maximum=unit->max_life>1?unit->max_life:1,life=unit->life,i,flag=0;
 PlayerState *state;
 if(life>maximum)life=maximum;
 if(life<0)life=0;
 GdPlMaxLenNow=maximum;
 if(GdPlLifeLenNow!=life){GdPlLifeLenTimer+=(GdPlLifeLenNow-life)*2;if(GdPlLifeLenTimer<0)GdPlLifeLenTimer=0;}
 if(GdPlLifeLenTimer>0)GdPlLifeLenTimer--;
 GdPlLifeLenNow=life;
 life=unit->muso;
 if(life>GdPlMaxLenNow)life=GdPlMaxLenNow;
 if(life<0)life=0;
 GdPlMusoLenNow=life;
 GdPlMusoTimer=(GdPlMusoTimer+1)%12;
 if(life==GdPlMaxLenNow) {
  if(GdPlMusoTimer<6)GdPlMusoRGB[1]=64+GdPlMusoTimer*31;
  else GdPlMusoRGB[1]=64+(12-GdPlMusoTimer)*31;
  GdPlMusoRGB[0]=255;GdPlMusoRGB[2]=GdPlMusoRGB[1];
 }else {GdPlMusoRGB[0]=GdPlMusoRGB[1]=GdPlMusoRGB[2]=128;}
 GdPlYumiCount=player->arrows>99?99:player->arrows;
 state=player->state;
 for(i=0;i<3;i++) {
  if(i==0)flag=4;else if(i==1)flag=8;else if(i==2)flag=16;
  if(state->flags&flag) {
   unsigned max=unit->timers[i].max>1?unit->timers[i].max:1,val=unit->timers[i].value;
   if(val>max)val=max;
   GdPlTimeLen[i]=val*56/max;
  }else GdPlTimeLen[i]=0;
 }
}
