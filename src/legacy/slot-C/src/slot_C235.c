typedef unsigned int U;
typedef struct {U active,reserved,first,last;} Line;
typedef struct {int active,mode;char parameters[24];int time,counter;} Animation;
typedef struct {char prefix[0x12e80];Line lines[256];char gap[0x8848];Animation animation[256];} TextState;
extern TextState kc;
extern void KPutsLoopPlConvert(U,int),KPutsSpAnimeSet(U,int,int,int,int,int,int,int,int);
void KPutsPlAnimeSet(U index,U mode,int time){
 Animation *animation;U sprite;
 if(index>=256||!kc.lines[index].active)return;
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
