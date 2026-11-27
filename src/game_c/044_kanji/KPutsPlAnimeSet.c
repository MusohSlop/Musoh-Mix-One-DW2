typedef unsigned int U;
typedef struct {int active,mode;char parameters[24];int time,counter;} Animation;
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: 128 24-byte lines at 0x27268; the string animations at 0x375a0. */
#define ANIME_IDS 128
#if DW2_REGION >= DW2_REGION_EU
#define KC_LINES 0x48e68
#define KC_GAP 0x1d0b8
#else
#define KC_LINES 0x27268
#define KC_GAP 0xf738
#endif
typedef struct {U active,reserved,first,last,unk10,unk14;} Line;
typedef struct {char prefix[KC_LINES];Line lines[128];char gap[KC_GAP];Animation animation[256];} TextState;
#else
#define ANIME_IDS 256
typedef struct {U active,reserved,first,last;} Line;
typedef struct {char prefix[0x12e80];Line lines[256];char gap[0x8848];Animation animation[256];} TextState;
#endif
extern TextState kc;
extern void KPutsLoopPlConvert(U,int),KPutsSpAnimeSet(U,int,int,int,int,int,int,int,int);
void KPutsPlAnimeSet(U index,U mode,int time){
 Animation *animation;U sprite;
 if(index>=ANIME_IDS||!kc.lines[index].active)return;
 animation=&kc.animation[index];
 switch(mode){
 case 6:KPutsLoopPlConvert(index,time);break;
 case 1:case 2:case 4:case 5:case 7:case 8:case 9:case 11:case 12:case 14:
  for(sprite=kc.lines[index].first;sprite<=kc.lines[index].last;sprite++)
   KPutsSpAnimeSet(sprite,mode,time,0,0,0,0,0,0);
  break;
 case 3:
  animation->mode=mode;animation->active=1;
  animation->time=time;animation->counter=0;
  break;
 }
}
