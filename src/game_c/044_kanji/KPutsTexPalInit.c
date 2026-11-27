#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
extern unsigned long long *gulTexData;
extern unsigned long long KanjiTex0;
extern void*sec_read(int,int);
extern unsigned long long load_tim_to_adr(void*,unsigned long long,int,int);
extern void free(void*);
void KPutsTexPalInit(void){void*data=sec_read(0xe92d,33);KanjiTex0=load_tim_to_adr(data,gulTexData[8],280,0);free(data);}
#elif DW2_REGION >= DW2_REGION_US
extern unsigned long long *gulTexData;
extern void*sec_read(int,int);
extern void load_tim_to_adr(void*,unsigned long long,int,int);
extern void free(void*);
void KPutsTexPalInit(void){void*data=sec_read(0xf0c4,65);load_tim_to_adr(data,gulTexData[8],280,0);free(data);}
#else
extern unsigned long long *gulTexData,*gulClutData;
extern void*cd_read(char*,int);
extern void load_color(void*,int,unsigned long long);
extern void free(void*);
void KPutsTexPalInit(void){void*data=cd_read("knjpal.clt",0);unsigned long long tex=(((gulTexData[8]>>6)|0x80100006a9440000ULL)&0xfff8001fffffffffULL)|((gulClutData[0x460]>>6)<<37);load_color(data,280,tex);free(data);}
#endif
