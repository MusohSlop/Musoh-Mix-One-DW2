typedef struct {int active,unused,x,y,target_x,target_y,dx,dy,duration,tick;} StillAnime;
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
typedef struct {unsigned char pad[2920];StillAnime anime[8];} Ending;   /* US: anime at 0xb68 */
#else
typedef struct {unsigned char pad[2928];StillAnime anime[8];} Ending;
#endif
extern Ending *ecp;
extern int still_wxy[8][2];
void still_anime_set(unsigned int index) {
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
