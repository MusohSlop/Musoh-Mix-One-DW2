#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct PadInfo {int unknown0;int actuator_on;int check0,check1;unsigned char unknown_tail[__SIZEOF_POINTER__ == 8 ? 72 : 60];} PadInfo;   /* (64-bit: 0x58 a port, its actuators' data pointers 8 bytes) */
#else
typedef struct PadInfo {int unknown0;int actuator_on;int check0,check1;unsigned char unknown_tail[60];} PadInfo;
#endif
extern PadInfo g_aPadInfo[2];
void SetPadCheckON(void) {unsigned int i;PadInfo *p=g_aPadInfo;for(i=0;i<2;i++,p++){p->check1=1;p->check0=1;}}
