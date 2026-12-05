#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_LOOP 0x48e24
#define KC_SIZE 0x67f30
#define KC_WIN 0x48d40
#else
#define KC_LOOP 0x27224
#define KC_SIZE 0x389b0
#define KC_WIN 0x27140
#endif
typedef struct PrintState {unsigned char pad[KC_LOOP];unsigned int loop;unsigned char tail[KC_SIZE-(KC_LOOP+4)];} PrintState;
extern PrintState kc;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memset(void*,int,__SIZE_TYPE__);
#else
extern void*memset(void*,int,unsigned int);
#endif
extern void KPutsInitSub(void*,int);
extern void KPutsStandard(void);
void KPutsInit(void){memset(&kc,0,KC_SIZE);kc.loop=0x40080;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+KC_WIN,1);KPutsStandard();}
#else
typedef struct PrintState {unsigned char pad[0x12e38];unsigned int flags,width;unsigned char tail[0xc090];} PrintState;
extern PrintState kc;
extern void*KanjiFont;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*cd_read(char*,void*);   /* PC (64-bit): the second parameter is where the size goes (0: not wanted; slot_A333) */
#else
extern void*cd_read(char*,int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memset(void*,int,__SIZE_TYPE__);
#else
extern void*memset(void*,int,unsigned int);
#endif
extern void KPutsInitSub(void*,int);
extern void KPutsStandard(void);
void KPutsInit(void){KanjiFont=cd_read("kanji.bin",0);memset(&kc,0,0x1eed0);kc.width=420;kc.flags=0x40100;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+0x12d40,1);KPutsStandard();}
#endif
