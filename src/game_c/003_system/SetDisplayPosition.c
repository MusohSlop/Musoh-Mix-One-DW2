#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_DISP_Y0 72
#else
#define DW2_DISP_Y0 50
#endif
#if DW2_REGION >= DW2_REGION_EU
#define DW2_DISP_X0 656
#else
#define DW2_DISP_X0 636
#endif
typedef unsigned int u32;
struct Display {u32 prefix[6];unsigned dx:12,dy:11,magh:4,magv:2,spare:3;u32 tail[3];};
extern struct Display *gpDBuffPtr;
void SetDisplayPosition(int x,int y)
{
    int i;
    struct Display *displays=gpDBuffPtr;
    x=x*4+DW2_DISP_X0;
    y=y/2*2+DW2_DISP_Y0;
    for(i=0;i<2;++i) {
        displays[i].dx=x;
        displays[i].dy=y;
    }
}
