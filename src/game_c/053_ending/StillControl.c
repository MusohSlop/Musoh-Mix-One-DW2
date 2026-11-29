typedef struct {int active,unused,x,y,target_x,target_y,dx,dy,duration,tick;} StillAnime;
typedef unsigned long long u64;
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: the still slots start 4 bytes earlier and the texture words follow the images directly. */
typedef struct {unsigned char pad[2824];void *images[8];u64 textures[8];StillAnime anime[8];} Ending;
#else
typedef struct {unsigned char pad[2828];void *images[8];unsigned char align[4];u64 textures[8];StillAnime anime[8];} Ending;
#endif
extern Ending *ecp;
#if DW2_REGION >= DW2_REGION_EU
/* EU: 50 Hz still schedule (start 67, one still per 150 ticks, 200-tick pan) on the PAL 640x512 screen. */
#define STILL_SCREEN_H 512
#else
#define STILL_SCREEN_H 448
#endif
#if DW2_PAL
#define STILL_START 67
#define STILL_PERIOD 150
#define STILL_PAN 200
#else
#define STILL_START 80
#define STILL_PERIOD 180
#define STILL_PAN 240
#endif
extern int still_wxy[8][2];
static inline void initialize_still(unsigned int index) {
    StillAnime *a;
    if(index>=8)return;
    a=&ecp->anime[index];
    a->active=1;
    a->x=640-still_wxy[index][0];
    a->y=(index&1)?STILL_SCREEN_H-still_wxy[index][1]:0;
    a->target_x=160;
    a->target_y=STILL_SCREEN_H/2-still_wxy[index][1]/2;
    a->duration=STILL_PAN;
    a->dx=0;
    a->dy=0;
    a->tick=0;
}

extern u64 load_tim2(void *,int,int,int,int,int);
extern void still_gtmake(int);
void StillControl(int frame,int tick) {
    int index;
    if(tick<STILL_START)return;
    if(tick>STILL_START+8*STILL_PERIOD)return;
    index=(tick-STILL_START)/STILL_PERIOD;
    if(index<8 && (tick-STILL_START)%STILL_PERIOD==0) {
        ecp->textures[index]=load_tim2(ecp->images[index],0,0,index%2,0,1);
        still_gtmake(index);
        initialize_still(index);
    }
}
