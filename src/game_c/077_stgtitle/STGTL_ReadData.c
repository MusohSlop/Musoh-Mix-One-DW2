#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define STGTL_SEC_BG 0xf1b8
#define STGTL_SEC_FONT 0xf0e8
#define STGTL_BG_TEX 47
#define STGTL_BG_CLUT 1
#elif DW2_REGION == DW2_REGION_DE
#define STGTL_SEC_BG 0xf0d0
#define STGTL_SEC_FONT 0xf000
#define STGTL_BG_TEX 47
#define STGTL_BG_CLUT 1
#elif DW2_REGION >= DW2_REGION_EU
#define STGTL_SEC_BG 0xe28c
#define STGTL_SEC_FONT 0xe1bc
#define STGTL_BG_TEX 47
#define STGTL_BG_CLUT 1
#elif DW2_REGION >= DW2_REGION_US
#define STGTL_SEC_BG 0xea23
#define STGTL_SEC_FONT 0xe953
#else
#define STGTL_SEC_BG 0xeb0f
#define STGTL_SEC_FONT 0xea3f
#endif
#ifndef STGTL_BG_TEX
#define STGTL_BG_TEX 44
#define STGTL_BG_CLUT 48
#endif
typedef unsigned long long u64;
struct Gul109 {u64 words[4];};
extern struct Gul109 game_gulTexData[50];
extern u64 STGTL_BgTex0,STGTL_FontTex0[2];
extern void *sec_read(int,int);
extern void free(void*);
extern u64 load_tim(void*,unsigned short,unsigned short,int,int,int);
extern u64 load_tim_to_adr(void*,u64,int,int);
extern u64 load_color_to_adr(void*,u64,u64,u64*);
void STGTL_ReadData(int stage){
 void *data;u64 info[2];int sector;
 data=sec_read(STGTL_SEC_BG,33);
 STGTL_BgTex0=load_tim_to_adr(data,game_gulTexData[STGTL_BG_TEX].words[0],0,1);
 STGTL_BgTex0=load_color_to_adr(data,game_gulTexData[STGTL_BG_CLUT].words[0],STGTL_BgTex0,info);
 free(data);
 sector=stage*26;
 data=sec_read(STGTL_SEC_FONT+sector,17);sector+=17;
 STGTL_FontTex0[0]=load_tim(data,0,64,49,0,1);
 STGTL_FontTex0[0]=load_color_to_adr(data,game_gulTexData[49].words[0],STGTL_FontTex0[0],info);
 free(data);
 data=sec_read(STGTL_SEC_FONT+sector,9);
 STGTL_FontTex0[1]=load_tim(data,0,192,49,0,1);
 STGTL_FontTex0[1]=load_color_to_adr(data,game_gulTexData[49].words[0]+64,STGTL_FontTex0[1],info);
 free(data);
}
