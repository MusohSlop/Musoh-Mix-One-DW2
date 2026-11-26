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
extern int still_wxy[8][2];
static inline void initialize_still(unsigned int index) {
    StillAnime *a;
    if(index>=8)return;
    a=&ecp->anime[index];
    a->active=1;
    a->x=640-still_wxy[index][0];
    a->y=(index&1)?448-still_wxy[index][1]:0;
    a->target_x=160;
    a->target_y=224-still_wxy[index][1]/2;
    a->duration=240;
    a->dx=0;
    a->dy=0;
    a->tick=0;
}

extern u64 load_tim2(void *,int,int,int,int,int);
extern void still_gtmake(int);
void StillControl(int frame,int tick) {
    int index;
    if(tick<80)return;
    if(tick>1520)return;
    index=(tick-80)/180;
    if(index<8 && (tick-80)%180==0) {
        ecp->textures[index]=load_tim2(ecp->images[index],0,0,index%2,0,1);
        still_gtmake(index);
        initialize_still(index);
    }
}
