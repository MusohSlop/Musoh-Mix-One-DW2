#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the fire table holds game objects (flags at 0x1c, 0x28 on x86-64: 058_mobcon.h's Gobj), the falls
   and the splash ship are cont-list objects (the callback at 0x64, 0x80 on x86-64: include/dw2_listobj.h); one
   view of each, the function's text as on the PS2 */
struct Effect60 {void *dw2_prev,*dw2_next,*dw2_pobj;unsigned char pad0[0x1c-0xc];unsigned flags;};
struct Cont60 {unsigned char pad0[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad1[0x54];char dw2_pad64[__SIZEOF_POINTER__ == 8 ? 12 : 0];void(*func)(void*);};
extern int g_bEventNow;
extern struct Effect60 *g_pFireGObjTable[192];extern struct Cont60 *g_pFalls,*g_pEvSplashShipObj;
#else
struct Effect60 {unsigned char pad0[0x1c];unsigned flags;unsigned char pad1[0x44];void(*func)(void*);};
extern int g_bEventNow;
extern struct Effect60 *g_pFireGObjTable[192],*g_pFalls,*g_pEvSplashShipObj;
#endif
extern signed char g_cShipIdx[20];
extern void UnlinkFogStage(void),UnlinkList(void*),ExecSplashFalls(void*),ExecEvSplashShip(void*),g_EndStageEffectWeather(void),g_ClearEffectFirePillarAll(void);
void end_effect_data(void){int i;struct Effect60 **p; signed char *ship;g_bEventNow=0;for(i=192,p=g_pFireGObjTable;i>0;i--){struct Effect60 *obj=*p++;if(obj)obj->flags&=0xff7fffffU;}UnlinkFogStage();if(g_pFalls){if(g_pFalls->func==ExecSplashFalls)UnlinkList(g_pFalls);g_pFalls=0;}{int j;for(j=19,ship=g_cShipIdx;j>=0;j--)*ship++=-1;}if(g_pEvSplashShipObj&&g_pEvSplashShipObj->func==ExecEvSplashShip)UnlinkList(g_pEvSplashShipObj);g_pEvSplashShipObj=0;g_EndStageEffectWeather();g_ClearEffectFirePillarAll();}
