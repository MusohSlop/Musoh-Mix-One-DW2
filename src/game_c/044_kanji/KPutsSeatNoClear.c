#include "region.h"
#if DW2_REGION >= DW2_REGION_US
typedef struct SeatState {int active;int unknown;int index;int unknown1;} SeatState;
typedef struct FadeState {int active,direction,start,end,clear;int unknown[3];int time,counter;} FadeState;
typedef struct WindowSeats {unsigned char unknown[0x27228];SeatState seats[4];unsigned char unknown2[0x2cafc-0x27268];FadeState fades[4];} WindowSeats;
extern WindowSeats kc;
static inline void set_fade(FadeState*p,int direction,int time,int clear){p->active=1;p->direction=direction;p->start=direction?48:0;p->end=direction?0:48;p->clear=clear;p->time=time;p->counter=0;}
void KPutsSeatNoClear(unsigned int seat){if(seat<4&&kc.seats[seat].active)set_fade(&kc.fades[seat],1,12,1);}
#else
typedef struct SeatState {int active;int unknown;int index;int unknown1;} SeatState;
typedef struct FadeState {int active,direction,start,end,clear;int unknown[3];int time,counter;} FadeState;
typedef struct WindowSeats {unsigned char unknown[0x12e1c];unsigned int char_height;unsigned char unknown1[0x20];SeatState seats[4];unsigned char unknown2[0x47a4];FadeState fades[4];} WindowSeats;
extern WindowSeats kc;
static inline void set_fade(FadeState*p,int direction,int time,int clear){p->active=1;p->direction=direction;p->start=direction?48:0;p->end=direction?0:48;p->clear=clear;p->time=time;p->counter=0;}
void KPutsSeatNoClear(unsigned int seat){if(seat<4&&kc.seats[seat].active)set_fade(&kc.fades[seat],1,12,1);}
#endif
