#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
struct MainData{char pad[0x3e64];int elapsed;};extern struct MainData maindata;extern int TDspMode;extern unsigned TDspTime;
void TDSP_MoveNum(void){int time;if(maindata.elapsed>=360000)TDspMode=0;else if(maindata.elapsed>=342000)TDspMode=1;else if(maindata.elapsed>=324000)TDspMode=2;else TDspMode=3;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* INFINITE TIME LIMIT (0x2c908c, 0x2c909c): the time left is counted from 0x407e40 */
 time=MOD_PICK(INF_TIME,360000,0x407e40)-maindata.elapsed;if(time<0)time=0;TDspTime=(unsigned)time>MOD_PICK(INF_TIME,359999,0x407e3f)?MOD_PICK(INF_TIME,359999,0x407e3f):time;
#else
 time=360000-maindata.elapsed;if(time<0)time=0;TDspTime=(unsigned)time>359999?359999:time;
#endif
}
