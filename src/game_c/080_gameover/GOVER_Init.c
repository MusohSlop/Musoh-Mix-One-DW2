/* GOVER_Init: Europe only (SLES_500.57 0x2ca3f0); split out of GOVER_Main, also sets the sprite's lower-right corner for PAL. */
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#if DW2_REGION == DW2_REGION_FR
#define GOVER_SEC_TEX 0xed6e
#elif DW2_REGION == DW2_REGION_DE
#define GOVER_SEC_TEX 0xec86
#else
#define GOVER_SEC_TEX 0xde42
#endif
typedef unsigned long long u64;struct Gul{u64 words[4];};struct Tex{int fields[8];};extern struct Gul game_gulTexData[50];extern struct Tex GOverTexInfo;extern char GOver_Pkt[2][224];
/* FAKEMATCH: volatile as in the project headers (include/ declares these extern volatile int); gives the full-word loads */
extern volatile int gScreenX,gScreenY,gResV_div;
extern void change_gulbufdata(int),free(void*),GSPRM_InitVif1Code(void*,int),GSPRM_InitSprtPacket(void*,u64,struct Tex*,int);extern void*sec_read(int,int);extern u64 load_tim_to_adr(void*,u64,int,int),load_color_to_adr(void*,u64,u64,u64*);
typedef struct {unsigned char pad[192];unsigned short x,y;int z;} GOverSprt;
void GOVER_Init(void){int i;void*data;u64 tex,info[2];char*base;change_gulbufdata(1);data=sec_read(GOVER_SEC_TEX,141);tex=load_tim_to_adr(data,game_gulTexData[4].words[0],0,1);tex=load_color_to_adr(data,game_gulTexData[3].words[0],tex,info);free(data);for(i=0;i<2;i++){GOverSprt*spr;base=GOver_Pkt[i];GSPRM_InitVif1Code(base,13);GSPRM_InitSprtPacket(base+16,tex,&GOverTexInfo,1);spr=(GOverSprt*)(base+16);spr->x=(gScreenX+640)<<4;spr->y=(gScreenY+512/gResV_div)<<4;spr->z=1;}}
#endif
