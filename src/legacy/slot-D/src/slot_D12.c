extern void NowLoadingEnd(void);
extern void ClearDispUnitAll(void);
extern void PushHorseInfo(void);
extern void PopHorseInfo(void);
extern void IntoBriefingPlayer(void);
extern void ExitBriefingPlayer(void);
extern void UnlinkList(void *);
extern int g_bEventNow;
extern int _bUnlinkPillar;
extern int (*movie_abortfunc)(void);
extern void (*movie_appfunc)(void);
struct PillarObject { unsigned char reserved[0x18]; void *sheet; };
extern void _SetEffectFirePillarSheet(struct PillarObject *,void *);
struct SplashObject { unsigned char reserved[0x10]; unsigned short timer; };
void NowLoadingEndCharsel(void){NowLoadingEnd();}
void InitUnitEvent(void){PushHorseInfo();ClearDispUnitAll();IntoBriefingPlayer();}
void RecoverUnitEvent(void){ClearDispUnitAll();PopHorseInfo();ExitBriefingPlayer();}
void _ControlEffectPaperSoldier(void *object){if(!g_bEventNow)UnlinkList(object);}
void ExecEvSplashShip(struct SplashObject *object){
 if(!g_bEventNow)UnlinkList(object);
 else object->timer++;
}
void g_ClearEffectFirePillarAll(void){_bUnlinkPillar=1;}
void g_SetEffectFirePillar(struct PillarObject *object){
 _bUnlinkPillar=0;_SetEffectFirePillarSheet(object,object->sheet);
}
int msAbortCallback(void){if(movie_abortfunc)return movie_abortfunc();return 0;}
void msFrameCallback(void){if(movie_appfunc)movie_appfunc();}
