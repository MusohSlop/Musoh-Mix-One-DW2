#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define SMES_SEC_STAGE 0xf0a8
#elif DW2_REGION == DW2_REGION_DE
#define SMES_SEC_STAGE 0xefc0
#elif DW2_REGION >= DW2_REGION_EU
#define SMES_SEC_STAGE 0xe17c
#elif DW2_REGION >= DW2_REGION_US
#define SMES_SEC_STAGE 0xe913
#else
#define SMES_SEC_STAGE 0xe9ff
#endif
typedef unsigned long long u64;
struct Main98 {unsigned char pad[0x3e91];unsigned char stage;unsigned char tail[14];};
struct Gul98 {u64 words[4];};
extern struct Main98 maindata;
extern struct Gul98 game_gulTexData[50];
extern u64 SMES_Tex0[8];
extern void *sec_read(int,int);
extern u64 load_tim(void*,unsigned short,int,int,int,int),load_color_to_adr(void*,u64,u64,void*);
extern void free(void*);
static __inline__ void ReadStageTextures(u64 *textures,int stage,struct Gul98 *atlas){int sector=stage*8+SMES_SEC_STAGE;int palette=384,x=64,i;u64 *tex=textures+6;u64 info[2];for(i=1;i>=0;i--,tex++){void *data=sec_read(sector,4);sector+=4;*tex=load_tim(data,x,0,49,0,1);x+=224;*tex=load_color_to_adr(data,atlas[49].words[0]+palette,*tex,info);palette+=64;free(data);}}
void SMES_ReadStageData(void){ReadStageTextures(SMES_Tex0,maindata.stage,game_gulTexData);}
