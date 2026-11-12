typedef struct {char pad[16];unsigned short active,stage;char pad1[72];int type,unknown;void(*exec)();} Effect;
typedef struct {char pad[16017];unsigned char stage;} MainData;
extern MainData maindata;
extern Effect *g_pEvSplashShipObj,*getList(int);
extern signed char g_cShipIdx[20];
extern void UnlinkList(Effect*),ExecEvSplashShip();
void init_splash_ship_table(int type) {
 Effect *effect=g_pEvSplashShipObj;int i;signed char *cursor=g_cShipIdx;
 for(i=19;i>=0;i--)*cursor++=-1;
 if(!type) {
  if(effect && effect->exec==ExecEvSplashShip)UnlinkList(effect);
  g_pEvSplashShipObj=0;return;
 }
 if(!effect || effect->exec!=ExecEvSplashShip) {
  effect=getList(4);
  if(!effect){g_pEvSplashShipObj=0;return;}
 }
 effect->type=type;effect->exec=ExecEvSplashShip;effect->active=1;
 g_pEvSplashShipObj=effect;effect->stage=maindata.stage;
}
