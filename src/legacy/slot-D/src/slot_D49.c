extern void NowLoadingSub(const char*,int),fade_start(int,int,int),KPutsVifTrans(void),NowLoading(void),set_user_callback(void(*)(void));
extern int gNLcnt;
extern void (*NowLoadDispFunc)(void);
void NowLoadingStartCharsel(void){NowLoadingSub("\x82\x6d\x82\x6e\x82\x76\x81\x40\x82\x6b\x82\x6e\x82\x60\x82\x63\x82\x68\x82\x6d\x82\x66",9);gNLcnt=0;fade_start(16,0,0);NowLoadDispFunc=KPutsVifTrans;set_user_callback(NowLoading);}
