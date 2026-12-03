#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_LOOP 0x48e24
#define KC_USED 0x51a68
#define KC_COUNT 0x52a78
#define KC_SIZE 0x67f30
#define KC_WIN 0x48d40
#else
#define KC_LOOP 0x27224
#define KC_USED 0x2c268
#define KC_COUNT 0x2caf8
#define KC_SIZE 0x389b0
#define KC_WIN 0x27140
#endif
typedef struct SeatEntry {unsigned int state,pad,index,tail;} SeatEntry;
typedef struct SeatAnimation {unsigned int active;unsigned char pad[36];} SeatAnimation;
typedef struct SeatState {unsigned char pad[KC_LOOP];unsigned int loop;SeatEntry seat[4];unsigned char pad2[KC_USED-(KC_LOOP+0x44)];unsigned int used[(KC_COUNT-KC_USED)/4];unsigned int count;SeatAnimation animation[4];} SeatState;
extern SeatState kc;
extern void KPutsPlconClear(unsigned int),wait_vsync(void),KPutsInitSub(void*,int),KPutsStandard(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memset(void*,int,__SIZE_TYPE__);
#else
extern void*memset(void*,int,unsigned int);
#endif
static __inline__ void clear_seats(void){int i;for(i=0;i<4;i++){if(kc.seat[i].state){kc.animation[i].active=0;kc.seat[i].state=0;kc.used[kc.seat[i].index]=0;}}kc.count=0;}
void KPutsReStart(int kind){unsigned int i;for(i=0;i<128;i++)KPutsPlconClear(i);clear_seats();wait_vsync();wait_vsync();memset(&kc,0,KC_SIZE);kc.loop=0x40080;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+KC_WIN,1);KPutsStandard();}
#else
typedef struct SeatEntry {unsigned int state,pad,index,tail;} SeatEntry;
typedef struct SeatAnimation {unsigned int active;unsigned char pad[36];} SeatAnimation;
typedef struct SeatState {unsigned char pad[0x12e28];int kind;unsigned char pad4[12];unsigned int flags,width;SeatEntry seat[4];unsigned char pad2[0x2800];unsigned int used[256];unsigned char pad3[0x1ba0];unsigned int count;SeatAnimation animation[4];unsigned char tail[0x780c];} SeatState;
extern SeatState kc;
static __inline__ void clear_seats(void){int i;for(i=0;i<4;i++){if(kc.seat[i].state){kc.animation[i].active=0;kc.seat[i].state=0;kc.used[kc.seat[i].index]=0;}}kc.count=0;}
extern void KPutsClear(void),wait_vsync(void),KPutsInitSub(void*,int),KPutsStandard(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memset(void*,int,__SIZE_TYPE__);
#else
extern void*memset(void*,int,unsigned int);
#endif
void KPutsReStart(int kind){KPutsClear();clear_seats();wait_vsync();wait_vsync();memset(&kc,0,0x1eed0);kc.width=420;kc.flags=0x40100;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+0x12d40,1);KPutsStandard();kc.kind=kind;}
#endif
