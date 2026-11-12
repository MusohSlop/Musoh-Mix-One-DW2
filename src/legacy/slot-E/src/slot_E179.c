typedef struct {short value,max;} Timer;
typedef struct {char pad[12];short life,old_life,max_life,muso;char pad2[556];Timer timers[3];char tail[4];} Unit;
typedef struct {char pad[408];unsigned short flags;} PlayerState;
typedef struct {char pad[18];short arrows;char pad2[16];PlayerState *state;} PlayerData;
typedef struct {char pad[15920];Unit *player;} MainData;
extern MainData maindata;
extern PlayerData gPlayerData;
extern int GdPlMaxLenNow,GdPlLifeLenNow,GdPlLifeLenTimer,GdPlMusoLenNow,GdPlMusoTimer,GdPlYumiCount,GdPlMusoRGB[4],GdPlTimeLen[3];
void GDISP_MovePlayer(void) {
 Unit *unit=maindata.player;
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
