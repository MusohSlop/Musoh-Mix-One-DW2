#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the splash ship, a cont-list object (include/dw2_listobj.h): its list node's pointers named, its
   data 16-aligned at 0x20, its word at 0x5c (the type here: the splash table's address, the ship model's pointer once it runs: 061_eveffect.h's
   ShipObject) in the pointer's room at 0x70, the callback at 0x80 on x86-64 */
typedef struct {char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned short active,stage;char pad1[72];char dw2_a5c[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1)));void *type;int unknown;char dw2_unknown[__SIZEOF_POINTER__ == 8 ? 4 : 0];void(*exec)();} Effect;
#else
typedef struct {char pad[16];unsigned short active,stage;char pad1[72];int type,unknown;void(*exec)();} Effect;
#endif
typedef struct {char pad[16017];unsigned char stage;} MainData;
extern MainData maindata;
extern Effect *g_pEvSplashShipObj,*getList(int);
extern signed char g_cShipIdx[20];
extern void UnlinkList(Effect*),ExecEvSplashShip();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the type is the event's splash table (g_InitEventData passes its address), kept as a pointer */
void init_splash_ship_table(void *type) {
#else
void init_splash_ship_table(int type) {
#endif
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
