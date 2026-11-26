#include "region.h"
#if DW2_REGION >= DW2_REGION_US
extern void KWindowCentering(char *);
extern int KPutsMain(char *,int,int,int);
int KPuts(char *text){KWindowCentering(text);return KPutsMain(text,0,128,0);}
#else
extern void KWindowCentering(char *);
extern int KPutsMain(char *,int,int);
int KPuts(char *text){KWindowCentering(text);return KPutsMain(text,0,256);}
#endif
