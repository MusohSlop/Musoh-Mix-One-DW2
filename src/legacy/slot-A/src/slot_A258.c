typedef struct PadInfo {int unknown0;int actuator_on;int check0,check1;unsigned char unknown_tail[60];} PadInfo;
extern PadInfo g_aPadInfo[2];
void SetPadCheckON(void) {unsigned int i;PadInfo *p=g_aPadInfo;for(i=0;i<2;i++,p++){p->check1=1;p->check0=1;}}
