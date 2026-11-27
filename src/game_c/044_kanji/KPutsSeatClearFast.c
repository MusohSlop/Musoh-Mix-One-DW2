#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
/* EU kc layout: US offset -> EU offset (window/seat +0x21c00, after sprites +0x25800,
   fades/sp_anim +0x25f80, after sp_anim +0x2f580) */
#define KCO(o) ((o)>=0x375a0?(o)+0x2f580:(o)>=0x2caf8?(o)+0x25f80:(o)>=0x2c268?(o)+0x25800:(o)+0x21c00)
#else
#define KCO(o) (o)
#endif
typedef struct SeatEntry {unsigned int state,pad,index,tail;} SeatEntry;
typedef struct SeatAnimation {unsigned int active;unsigned char pad[36];} SeatAnimation;
typedef struct SeatState {unsigned char pad[KCO(0x27228)];SeatEntry seat[4];unsigned char pad2[KCO(0x2c268)-KCO(0x27268)];unsigned int used[(KCO(0x2caf8)-KCO(0x2c268))/4];unsigned int count;SeatAnimation animation[4];} SeatState;
extern SeatState kc;
void KPutsSeatClearFast(void){int i;for(i=0;i<4;i++){if(kc.seat[i].state){kc.animation[i].active=0;kc.seat[i].state=0;kc.used[kc.seat[i].index]=0;}}kc.count=0;}
#else
typedef struct SeatEntry {unsigned int state,pad,index,tail;} SeatEntry;
typedef struct SeatAnimation {unsigned int active;unsigned char pad[36];} SeatAnimation;
typedef struct SeatState {unsigned char pad[0x12e40];SeatEntry seat[4];unsigned char pad2[0x2800];unsigned int used[256];unsigned char pad3[0x1ba0];unsigned int count;SeatAnimation animation[4];} SeatState;
extern SeatState kc;
void KPutsSeatClearFast(void){int i;for(i=0;i<4;i++){if(kc.seat[i].state){kc.animation[i].active=0;kc.seat[i].state=0;kc.used[kc.seat[i].index]=0;}}kc.count=0;}
#endif
