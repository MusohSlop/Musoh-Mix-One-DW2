typedef struct {int active,unused,x,y,target_x,target_y,dx,dy,duration,tick;} StillAnime;
#include "region.h"
#if DW2_PAL
#define STILL_PAN 200      /* EU: 50 Hz pan, PAL 640x512 screen */
#else
#define STILL_PAN 240
#endif
#if DW2_REGION >= DW2_REGION_EU
#define STILL_SCREEN_H 512
#else
#define STILL_SCREEN_H 448
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: on x86-64 the animations after the eight still pointers' and textures' room (0xb88, JP 0xb98), as StillControl
   and include/053_ending.h have them */
#if DW2_REGION >= DW2_REGION_US
typedef struct {unsigned char pad[__SIZEOF_POINTER__ == 8 ? 2952 : 2920];StillAnime anime[8];} Ending;
#else
typedef struct {unsigned char pad[__SIZEOF_POINTER__ == 8 ? 2968 : 2928];StillAnime anime[8];} Ending;
#endif
#else
#if DW2_REGION >= DW2_REGION_US
typedef struct {unsigned char pad[2920];StillAnime anime[8];} Ending;   /* US: anime at 0xb68 */
#else
typedef struct {unsigned char pad[2928];StillAnime anime[8];} Ending;
#endif
#endif
extern Ending *ecp;
extern int still_wxy[8][2];
void still_anime_set(unsigned int index) {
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
