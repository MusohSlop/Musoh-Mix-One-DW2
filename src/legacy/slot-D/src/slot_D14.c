struct MainDemo { unsigned char reserved[0x3e90]; unsigned char character,stage; unsigned char pad[6]; int mode; unsigned char tail[4]; };
extern struct MainDemo maindata;
extern void KWindowMCol(int);
extern void KWindowFCol(int);
extern int KPutsLoopChk(void);
extern void KPutsLoopClear(void);
extern int KPutsStandard(int);
extern void KWindowPos(int,int);
extern int KPutsLoop(int);
void char_stage_set_for_demo(int character,int stage,int mode){maindata.character=character;maindata.stage=stage;maindata.mode=mode;}
void g_kWindowCol(int main,int frame){KWindowMCol(main);KWindowFCol(frame);}
void g_kPutsLoopClear(void){if(KPutsLoopChk())KPutsLoopClear();}
void g_kPutsLoop(int value){KPutsStandard(value);KWindowPos(608,400);KPutsLoop(value);}
