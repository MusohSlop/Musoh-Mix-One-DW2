#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "region.h"
/* Europe runs at 50 Hz: frame counts x5/6. */
#if DW2_PAL
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
struct MainData{char pad[0x3e64];int elapsed;};extern struct MainData maindata;extern int TDspMode;extern unsigned TDspTime;
void TDSP_MoveNum(void){int time;if(maindata.elapsed>=FR(360000))TDspMode=0;else if(maindata.elapsed>=FR(342000))TDspMode=1;else if(maindata.elapsed>=FR(324000))TDspMode=2;else TDspMode=3;
 /* INFINITE TIME LIMIT (0x2c908c, 0x2c909c): the time left is counted from 0x407e40 */
 time=MOD_PICK(INF_TIME,FR(360000),0x407e40)-maindata.elapsed;if(time<0)time=0;TDspTime=(unsigned)time>MOD_PICK(INF_TIME,FR(360000)-1,0x407e3f)?MOD_PICK(INF_TIME,FR(360000)-1,0x407e3f):time;}
