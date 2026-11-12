struct MotionEventData {
 unsigned char reserved0[0x6dc];
 int fadeType,fadeFlag,endFlag,finishFlag;
 unsigned char reserved1[0x100];
 int cancelFlag;
 unsigned char reserved2[0x10];
};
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
