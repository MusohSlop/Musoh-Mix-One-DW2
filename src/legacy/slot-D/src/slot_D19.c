struct Thunder19 {unsigned char pad[0x204];int a,b;};
extern struct Thunder19 _sThunderInfo;
extern void *_psSheetObj;
extern unsigned char _byStgEfctSEID,_byStgEfctWindMode,_byStgEfctFireMode;
extern void UnlinkList(void *);
void g_EndStageEffectWeather(void){if(_psSheetObj)UnlinkList(_psSheetObj);_byStgEfctSEID=255;_sThunderInfo.b=0;_byStgEfctWindMode=0;_byStgEfctFireMode=0;_psSheetObj=0;_sThunderInfo.a=0;}
extern int gNLcnt;
extern void fade_start(int,int,int),SyncVSync(void),reset_user_callback(void),wait_vsync(void),KPutsClear(void),KPutsSeatClear(void);
void NowLoadingEnd(void){int i;gNLcnt=0;fade_start(16,0,1);for(i=15;i>=0;i--)SyncVSync();reset_user_callback();wait_vsync();wait_vsync();KPutsClear();KPutsSeatClear();}
struct Mot19 {unsigned char pad0[0x7d8];int name;unsigned char pad1[4];int flag;unsigned char rest[28];};
extern struct Mot19 _sMotEveData;
extern void KPutsFade(int,int,int),KPutsPlconClear(int);
void g_ClearEventName(int mode){if(_sMotEveData.flag){if(mode)KPutsFade(_sMotEveData.name,1,mode);else KPutsPlconClear(_sMotEveData.name);}}
