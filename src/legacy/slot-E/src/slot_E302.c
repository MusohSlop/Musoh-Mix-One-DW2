struct Effect60 {unsigned char pad0[0x1c];unsigned flags;unsigned char pad1[0x44];void(*func)(void*);};
extern int g_bEventNow;
extern struct Effect60 *g_pFireGObjTable[192],*g_pFalls,*g_pEvSplashShipObj;
extern signed char g_cShipIdx[20];
extern void UnlinkFogStage(void),UnlinkList(void*),ExecSplashFalls(void*),ExecEvSplashShip(void*),g_EndStageEffectWeather(void),g_ClearEffectFirePillarAll(void);
void end_effect_data(void){int i;struct Effect60 **p; signed char *ship;g_bEventNow=0;for(i=192,p=g_pFireGObjTable;i>0;i--){struct Effect60 *obj=*p++;if(obj)obj->flags&=0xff7fffffU;}UnlinkFogStage();if(g_pFalls){if(g_pFalls->func==ExecSplashFalls)UnlinkList(g_pFalls);g_pFalls=0;}{int j;for(j=19,ship=g_cShipIdx;j>=0;j--)*ship++=-1;}if(g_pEvSplashShipObj&&g_pEvSplashShipObj->func==ExecEvSplashShip)UnlinkList(g_pEvSplashShipObj);g_pEvSplashShipObj=0;g_EndStageEffectWeather();g_ClearEffectFirePillarAll();}
