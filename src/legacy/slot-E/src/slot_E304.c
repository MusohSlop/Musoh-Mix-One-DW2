struct Thunder19 {unsigned char pad[0x204];int a,b;};
extern struct Thunder19 _sThunderInfo;
extern void *_psSheetObj;
extern unsigned char _byStgEfctSEID,_byStgEfctWindMode,_byStgEfctFireMode;
extern void UnlinkList(void *);
void g_EndStageEffectWeather(void){if(_psSheetObj)UnlinkList(_psSheetObj);_byStgEfctSEID=255;_byStgEfctWindMode=0;_byStgEfctFireMode=0;_psSheetObj=0;_sThunderInfo.a=0;_sThunderInfo.b=0;}
