#include "region.h"
/* France and Germany: the disc data after the European files starts 0xf2c / 0xe44 sectors later. */
#if DW2_REGION == DW2_REGION_FR
#define FRDE_SEC(n) ((n) + 0xf2c)
#elif DW2_REGION == DW2_REGION_DE
#define FRDE_SEC(n) ((n) + 0xe44)
#else
#define FRDE_SEC(n) (n)
#endif
#if DW2_REGION >= DW2_REGION_EU
extern unsigned long long *gulTexData;
extern unsigned long long KanjiTex0;
extern void*sec_read(int,int);
extern unsigned long long load_tim_to_adr(void*,unsigned long long,int,int);
extern void free(void*);
void KPutsTexPalInit(void){void*data=sec_read(FRDE_SEC(0xe92d),33);KanjiTex0=load_tim_to_adr(data,gulTexData[8],280,0);free(data);}
#elif DW2_REGION >= DW2_REGION_US
extern unsigned long long *gulTexData;
extern void*sec_read(int,int);
extern void load_tim_to_adr(void*,unsigned long long,int,int);
extern void free(void*);
void KPutsTexPalInit(void){void*data=sec_read(0xf0c4,65);load_tim_to_adr(data,gulTexData[8],280,0);free(data);}
#else
extern unsigned long long *gulTexData,*gulClutData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*cd_read(char*,void*);   /* PC (64-bit): the second parameter is where the size goes (0: not wanted; slot_A333) */
#else
extern void*cd_read(char*,int);
#endif
extern void load_color(void*,int,unsigned long long);
extern void free(void*);
void KPutsTexPalInit(void){void*data=cd_read("knjpal.clt",0);unsigned long long tex=(((gulTexData[8]>>6)|0x80100006a9440000ULL)&0xfff8001fffffffffULL)|((gulClutData[0x460]>>6)<<37);load_color(data,280,tex);free(data);}
#endif
