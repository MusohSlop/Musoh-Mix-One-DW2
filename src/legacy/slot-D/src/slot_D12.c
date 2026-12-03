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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): cont-list objects (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned at
   0x20 on x86-64 */
/* (the pillar is slot_E230's FireCommand {position[4], objects[2], lifetime}, not a list object: the lifetime is
   _SetEffectFirePillarSheet's int) */
struct PillarObject { float position[4]; void *objects[2]; int sheet; };
extern void _SetEffectFirePillarSheet(struct PillarObject *,int);
struct SplashObject { unsigned char reserved[8]; void *dw2_next, *dw2_prev; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned short timer; };
#else
struct PillarObject { unsigned char reserved[0x18]; void *sheet; };
extern void _SetEffectFirePillarSheet(struct PillarObject *,void *);
struct SplashObject { unsigned char reserved[0x10]; unsigned short timer; };
#endif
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
