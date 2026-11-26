#include "region.h"
#if DW2_REGION >= DW2_REGION_US
typedef struct PrintState {unsigned char pad[0x27224];unsigned int loop;unsigned char tail[0x389b0-0x27228];} PrintState;
extern PrintState kc;
extern void*memset(void*,int,unsigned int);
extern void KPutsInitSub(void*,int);
extern void KPutsStandard(void);
void KPutsInit(void){memset(&kc,0,0x389b0);kc.loop=0x40080;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+0x27140,1);KPutsStandard();}
#else
typedef struct PrintState {unsigned char pad[0x12e38];unsigned int flags,width;unsigned char tail[0xc090];} PrintState;
extern PrintState kc;
extern void*KanjiFont;
extern void*cd_read(char*,int);
extern void*memset(void*,int,unsigned int);
extern void KPutsInitSub(void*,int);
extern void KPutsStandard(void);
void KPutsInit(void){KanjiFont=cd_read("kanji.bin",0);memset(&kc,0,0x1eed0);kc.width=420;kc.flags=0x40100;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+0x12d40,1);KPutsStandard();}
#endif
