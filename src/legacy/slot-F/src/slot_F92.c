struct MainData{char pad[0x3e64];int elapsed;};extern struct MainData maindata;extern int TDspMode;extern unsigned TDspTime;
void TDSP_MoveNum(void){int time;if(maindata.elapsed>=360000)TDspMode=0;else if(maindata.elapsed>=342000)TDspMode=1;else if(maindata.elapsed>=324000)TDspMode=2;else TDspMode=3;time=360000-maindata.elapsed;if(time<0)time=0;TDspTime=(unsigned)time>359999?359999:time;}
