#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct MotionEventData {
 unsigned char reserved0[928]; void *dw2_p3a0[20]; unsigned char dw2_reserved0_3f0[12]; void *dw2_p3fc[2]; unsigned char dw2_reserved0_404[4]; void *dw2_p408; unsigned char dw2_reserved0_40c[4]; void *dw2_p410; unsigned char dw2_reserved0_414[52]; void *dw2_p448[2]; unsigned char dw2_reserved0_450[4]; void *dw2_p454; unsigned char dw2_reserved0_458[4]; void *dw2_p45c; unsigned char dw2_reserved0_460[52]; void *dw2_p494[2]; unsigned char dw2_reserved0_49c[4]; void *dw2_p4a0; unsigned char dw2_reserved0_4a4[4]; void *dw2_p4a8; unsigned char dw2_reserved0_4ac[52]; void *dw2_p4e0[2]; unsigned char dw2_reserved0_4e8[4]; void *dw2_p4ec; unsigned char dw2_reserved0_4f0[4]; void *dw2_p4f4; unsigned char dw2_reserved0_4f8[52]; void *dw2_p52c[2]; unsigned char dw2_reserved0_534[4]; void *dw2_p538; unsigned char dw2_reserved0_53c[4]; void *dw2_p540; unsigned char dw2_reserved0_544[52]; void *dw2_p578[2]; unsigned char dw2_reserved0_580[4]; void *dw2_p584; unsigned char dw2_reserved0_588[4]; void *dw2_p58c; unsigned char dw2_reserved0_590[52]; void *dw2_p5c4[2]; unsigned char dw2_reserved0_5cc[4]; void *dw2_p5d0; unsigned char dw2_reserved0_5d4[4]; void *dw2_p5d8; unsigned char dw2_reserved0_5dc[216]; void *dw2_p6b4; unsigned char dw2_reserved0_6b8[36];
 int fadeType,fadeFlag,endFlag,finishFlag;
 unsigned char reserved1[12]; void *dw2_p6f8[54]; void *dw2_p7d0; unsigned char dw2_reserved1_7d4[24];
 int cancelFlag;
 unsigned char reserved2[0x10];
};
#else
struct MotionEventData {
 unsigned char reserved0[0x6dc];
 int fadeType,fadeFlag,endFlag,finishFlag;
 unsigned char reserved1[0x100];
 int cancelFlag;
 unsigned char reserved2[0x10];
};
#endif
extern struct MotionEventData _sMotEveData;
extern int _isEventDynamic;
extern unsigned char _byStgEfctFireMode;
struct MotionEventData *g_EventGetManagerPtr(void){return &_sMotEveData;}
void g_EventSaveFadeType(int value){_sMotEveData.fadeType=value;}
int g_EventGetFadeType(void){return _sMotEveData.fadeType;}
void g_EventSetFadeFlag(int value){_sMotEveData.fadeFlag=value;}
int g_EventGetFadeFlag(void){return _sMotEveData.fadeFlag;}
void g_EventSetEndFlag(int value){_sMotEveData.endFlag=value;}
int g_EventGetEndFlag(void){return _sMotEveData.endFlag;}
void g_EventSetFinishFlag(int value){_sMotEveData.finishFlag=value;}
int g_EventGetFinishFlag(void){return _sMotEveData.finishFlag;}
void g_EventSetCancelFlag(int value){_sMotEveData.cancelFlag=value;}
int g_EventGetCancelFlag(void){return _sMotEveData.cancelFlag;}
void g_SetEventStgEfctStat(int value){_isEventDynamic=value;}
int g_IsStgEfctEvent(void){return _isEventDynamic;}
void g_StopStgEfctFire(void){_byStgEfctFireMode=0;}
