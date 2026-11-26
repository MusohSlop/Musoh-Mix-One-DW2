#include "region.h"
#if DW2_REGION >= DW2_REGION_US
typedef struct Fade{int active,direction,start,end,clear,pad[3],time,counter;}Fade;
typedef struct State{unsigned char pad[0x2720c];int alpha;unsigned char pad2[0x2cafc-0x27210];Fade fade[4];}State;
extern State kc;
static __inline__ void setup(int seat,int direction,int time){int alpha=kc.alpha;Fade*p=&kc.fade[seat];if(direction>=0){if(direction<2){p->active=1;p->direction=direction;p->start=direction?48:0;p->end=direction?0:48;p->clear=0;p->time=time;p->counter=0;}else if(direction<4){p->active=1;p->direction=direction;p->start=alpha;p->time=time;p->counter=0;}}}
void KPutsSeatCaution(int seat,int time){setup(seat,time?2:3,time?time:16);}
#else
typedef struct Fade{int active,direction,start,end,clear,pad[3],time,counter;}Fade;
typedef struct State{unsigned char pad[0x12e10];int alpha;unsigned char pad2[0x4810];Fade fade[4];}State;
extern State kc;
static __inline__ void setup(int seat,int direction,int time){int alpha=kc.alpha;Fade*p=&kc.fade[seat];if(direction>=0){if(direction<2){p->active=1;p->direction=direction;p->start=direction?48:0;p->end=direction?0:48;p->clear=0;p->time=time;p->counter=0;}else if(direction<4){p->active=1;p->direction=direction;p->start=alpha;p->time=time;p->counter=0;}}}
void KPutsSeatCaution(int seat,int time){setup(seat,time?2:3,time?time:16);}
#endif
