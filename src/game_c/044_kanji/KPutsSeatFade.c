#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
/* EU kc layout: US offset -> EU offset (window/seat +0x21c00, after sprites +0x25800,
   fades/sp_anim +0x25f80, after sp_anim +0x2f580) */
#define KCO(o) ((o)>=0x375a0?(o)+0x2f580:(o)>=0x2caf8?(o)+0x25f80:(o)>=0x2c268?(o)+0x25800:(o)+0x21c00)
#else
#define KCO(o) (o)
#endif
typedef struct SeatState {int active;int unknown;int index;int unknown1;} SeatState;
typedef struct FadeState {int active,direction,start,end,clear;int unknown[3];int time,counter;} FadeState;
typedef struct WindowSeats {unsigned char unknown[KCO(0x27228)];SeatState seats[4];unsigned char unknown2[KCO(0x2cafc)-KCO(0x27268)];FadeState fades[4];} WindowSeats;
extern WindowSeats kc;
extern volatile int gResV_div;
extern int KPutsSeatSub(int,int,int,int,unsigned int,int);
void KPutsSeatFade(int seat,int direction,int time){if(direction){FadeState *p=&kc.fades[seat];p->active=1;p->direction=1;p->start=48;p->end=0;p->clear=0;p->time=time;p->counter=0;}else{FadeState *p=&kc.fades[seat];p->active=1;p->direction=0;p->start=0;p->end=48;p->clear=0;p->time=time;p->counter=0;}}
#else
typedef struct SeatState {int active;int unknown;int index;int unknown1;} SeatState;
typedef struct FadeState {int active,direction,start,end,clear;int unknown[3];int time,counter;} FadeState;
typedef struct WindowSeats {unsigned char unknown[0x12e1c];unsigned int char_height;unsigned char unknown1[0x20];SeatState seats[4];unsigned char unknown2[0x47a4];FadeState fades[4];} WindowSeats;
extern WindowSeats kc;
extern volatile int gResV_div;
extern int KPutsSeatSub(int,int,int,int,unsigned int,int);
void KPutsSeatFade(int seat,int direction,int time){if(direction){FadeState *p=&kc.fades[seat];p->active=1;p->direction=1;p->start=48;p->end=0;p->clear=0;p->time=time;p->counter=0;}else{FadeState *p=&kc.fades[seat];p->active=1;p->direction=0;p->start=0;p->end=48;p->clear=0;p->time=time;p->counter=0;}}
#endif
