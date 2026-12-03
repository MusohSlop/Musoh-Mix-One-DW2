struct Thunder19 {unsigned char pad[0x204];int a,b;};
extern struct Thunder19 _sThunderInfo;
extern void *_psSheetObj;
extern unsigned char _byStgEfctSEID,_byStgEfctWindMode,_byStgEfctFireMode;
extern void UnlinkList(void *);
void g_EndStageEffectWeather(void){if(_psSheetObj)UnlinkList(_psSheetObj);_byStgEfctSEID=255;_sThunderInfo.b=0;_byStgEfctWindMode=0;_byStgEfctFireMode=0;_psSheetObj=0;_sThunderInfo.a=0;}
extern int gNLcnt;
extern void fade_start(int,int,int),SyncVSync(void),reset_user_callback(void),wait_vsync(void),KPutsClear(void),KPutsSeatClear(void);
void NowLoadingEnd(void){int i;gNLcnt=0;fade_start(16,0,1);for(i=15;i>=0;i--)SyncVSync();reset_user_callback();wait_vsync();wait_vsync();KPutsClear();KPutsSeatClear();}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Mot19 {unsigned char pad0[928]; void *dw2_p3a0[20]; unsigned char dw2_pad0_3f0[12]; void *dw2_p3fc[2]; unsigned char dw2_pad0_404[4]; void *dw2_p408; unsigned char dw2_pad0_40c[4]; void *dw2_p410; unsigned char dw2_pad0_414[52]; void *dw2_p448[2]; unsigned char dw2_pad0_450[4]; void *dw2_p454; unsigned char dw2_pad0_458[4]; void *dw2_p45c; unsigned char dw2_pad0_460[52]; void *dw2_p494[2]; unsigned char dw2_pad0_49c[4]; void *dw2_p4a0; unsigned char dw2_pad0_4a4[4]; void *dw2_p4a8; unsigned char dw2_pad0_4ac[52]; void *dw2_p4e0[2]; unsigned char dw2_pad0_4e8[4]; void *dw2_p4ec; unsigned char dw2_pad0_4f0[4]; void *dw2_p4f4; unsigned char dw2_pad0_4f8[52]; void *dw2_p52c[2]; unsigned char dw2_pad0_534[4]; void *dw2_p538; unsigned char dw2_pad0_53c[4]; void *dw2_p540; unsigned char dw2_pad0_544[52]; void *dw2_p578[2]; unsigned char dw2_pad0_580[4]; void *dw2_p584; unsigned char dw2_pad0_588[4]; void *dw2_p58c; unsigned char dw2_pad0_590[52]; void *dw2_p5c4[2]; unsigned char dw2_pad0_5cc[4]; void *dw2_p5d0; unsigned char dw2_pad0_5d4[4]; void *dw2_p5d8; unsigned char dw2_pad0_5dc[216]; void *dw2_p6b4; unsigned char dw2_pad0_6b8[64]; void *dw2_p6f8[54]; void *dw2_p7d0; unsigned char dw2_pad0_7d4[4];int name;unsigned char pad1[4];int flag;unsigned char rest[28];};
#else
struct Mot19 {unsigned char pad0[0x7d8];int name;unsigned char pad1[4];int flag;unsigned char rest[28];};
#endif
extern struct Mot19 _sMotEveData;
extern void KPutsFade(int,int,int),KPutsPlconClear(int);
void g_ClearEventName(int mode){if(_sMotEveData.flag){if(mode)KPutsFade(_sMotEveData.name,1,mode);else KPutsPlconClear(_sMotEveData.name);}}
