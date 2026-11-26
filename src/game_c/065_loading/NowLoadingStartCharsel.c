#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define NOW_LOADING_TEXT "Now Loading"
#else
#define NOW_LOADING_TEXT "\x82\x6d\x82\x6e\x82\x76\x81\x40\x82\x6b\x82\x6e\x82\x60\x82\x63\x82\x68\x82\x6d\x82\x66"
#endif
extern void NowLoadingSub(const char*,int),fade_start(int,int,int),KPutsVifTrans(void),NowLoading(void),set_user_callback(void(*)(void));
extern int gNLcnt;
extern void (*NowLoadDispFunc)(void);
void NowLoadingStartCharsel(void){NowLoadingSub(NOW_LOADING_TEXT,9);gNLcnt=0;fade_start(16,0,0);NowLoadDispFunc=KPutsVifTrans;set_user_callback(NowLoading);}
