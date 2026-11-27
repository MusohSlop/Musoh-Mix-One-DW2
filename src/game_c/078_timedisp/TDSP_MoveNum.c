#include "region.h"
/* Europe runs at 50 Hz: frame counts x5/6. */
#if DW2_REGION >= DW2_REGION_EU
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
struct MainData{char pad[0x3e64];int elapsed;};extern struct MainData maindata;extern int TDspMode;extern unsigned TDspTime;
void TDSP_MoveNum(void){int time;if(maindata.elapsed>=FR(360000))TDspMode=0;else if(maindata.elapsed>=FR(342000))TDspMode=1;else if(maindata.elapsed>=FR(324000))TDspMode=2;else TDspMode=3;time=FR(360000)-maindata.elapsed;if(time<0)time=0;TDspTime=(unsigned)time>FR(360000)-1?FR(360000)-1:time;}
