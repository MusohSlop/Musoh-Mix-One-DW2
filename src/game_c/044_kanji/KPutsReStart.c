#include "region.h"
#if DW2_REGION >= DW2_REGION_US
typedef struct SeatEntry {unsigned int state,pad,index,tail;} SeatEntry;
typedef struct SeatAnimation {unsigned int active;unsigned char pad[36];} SeatAnimation;
typedef struct SeatState {unsigned char pad[0x27224];unsigned int loop;SeatEntry seat[4];unsigned char pad2[0x2c268-0x27268];unsigned int used[(0x2caf8-0x2c268)/4];unsigned int count;SeatAnimation animation[4];} SeatState;
extern SeatState kc;
extern void KPutsPlconClear(unsigned int),wait_vsync(void),KPutsInitSub(void*,int),KPutsStandard(void);
extern void*memset(void*,int,unsigned int);
static __inline__ void clear_seats(void){int i;for(i=0;i<4;i++){if(kc.seat[i].state){kc.animation[i].active=0;kc.seat[i].state=0;kc.used[kc.seat[i].index]=0;}}kc.count=0;}
void KPutsReStart(int kind){unsigned int i;for(i=0;i<128;i++)KPutsPlconClear(i);clear_seats();wait_vsync();wait_vsync();memset(&kc,0,0x389b0);kc.loop=0x40080;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+0x27140,1);KPutsStandard();}
#else
typedef struct SeatEntry {unsigned int state,pad,index,tail;} SeatEntry;
typedef struct SeatAnimation {unsigned int active;unsigned char pad[36];} SeatAnimation;
typedef struct SeatState {unsigned char pad[0x12e28];int kind;unsigned char pad4[12];unsigned int flags,width;SeatEntry seat[4];unsigned char pad2[0x2800];unsigned int used[256];unsigned char pad3[0x1ba0];unsigned int count;SeatAnimation animation[4];unsigned char tail[0x780c];} SeatState;
extern SeatState kc;
static __inline__ void clear_seats(void){int i;for(i=0;i<4;i++){if(kc.seat[i].state){kc.animation[i].active=0;kc.seat[i].state=0;kc.used[kc.seat[i].index]=0;}}kc.count=0;}
extern void KPutsClear(void),wait_vsync(void),KPutsInitSub(void*,int),KPutsStandard(void);
extern void*memset(void*,int,unsigned int);
void KPutsReStart(int kind){KPutsClear();clear_seats();wait_vsync();wait_vsync();memset(&kc,0,0x1eed0);kc.width=420;kc.flags=0x40100;KPutsInitSub(&kc,2);KPutsInitSub((unsigned char*)&kc+0xbe0,0);KPutsInitSub((unsigned char*)&kc+0x12d40,1);KPutsStandard();kc.kind=kind;}
#endif
