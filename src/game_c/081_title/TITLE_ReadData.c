#include "region.h"
/* US (SLUS_200.79): other sectors, the palettes move from game_gulTexData[RD_PAL] to [18] and a sixth
 * texture (TitleCont2Tex0, sector 0xe5c7) is read into [17]. */
/* EU (SLES_500.57): other sectors again, and the start plate is 17 sectors long. */
#if DW2_REGION >= DW2_REGION_EU
#define RD_SEC(jp, us, eu) DW2_FRDE_SECTOR(eu)
#define RD_PAL 18
#define RD_START_LEN 17
#elif DW2_REGION >= DW2_REGION_US
#define RD_SEC(jp, us, eu) (us)
#define RD_PAL 18
#define RD_START_LEN 7
#else
#define RD_SEC(jp, us, eu) (jp)
#define RD_PAL 17
#define RD_START_LEN 7
#endif
typedef unsigned long long u64;
extern u64 TitleBaseTex0;
extern u64 TitleContTex0;
extern u64 TitleModeTex0;
extern u64 TitleStartTex0;
extern u64 TitleBgTex0;
struct Gul109 {u64 words[4];};
#if DW2_REGION >= DW2_REGION_US
extern u64 TitleCont2Tex0;     /* US only: second continue plate */
#endif
extern struct Gul109 game_gulTexData[50];

extern void *sec_read(int,int);
extern void free(void*);
extern u64 load_tim(void*,unsigned short,unsigned short,int,int,int);
extern u64 load_tim_to_adr(void*,u64,int,int);
extern u64 load_color_to_adr(void*,u64,u64,u64*);
void TITLE_ReadData(void){
 void *data;u64 info[2];
data=sec_read(RD_SEC(58889,0xe50c,0xdd6b),141);
TitleBgTex0=load_tim_to_adr(data,game_gulTexData[8].words[0],0,1);
TitleBgTex0=load_color_to_adr(data,game_gulTexData[RD_PAL].words[0]+0,TitleBgTex0,info);
free(data);
data=sec_read(RD_SEC(59030,0xe599,0xddf8),RD_START_LEN);
TitleStartTex0=load_tim_to_adr(data,game_gulTexData[13].words[0],0,1);
TitleStartTex0=load_color_to_adr(data,game_gulTexData[RD_PAL].words[0]+128,TitleStartTex0,info);
free(data);
data=sec_read(RD_SEC(59037,0xe5a0,0xde09),19);
TitleModeTex0=load_tim_to_adr(data,game_gulTexData[14].words[0],0,1);
TitleModeTex0=load_color_to_adr(data,game_gulTexData[RD_PAL].words[0]+256,TitleModeTex0,info);
free(data);
data=sec_read(RD_SEC(59056,0xe5b3,0xde1c),13);
TitleContTex0=load_tim_to_adr(data,game_gulTexData[15].words[0],0,1);
TitleContTex0=load_color_to_adr(data,game_gulTexData[RD_PAL].words[0]+384,TitleContTex0,info);
free(data);
data=sec_read(RD_SEC(59069,0xe5c0,0xde29),7);
TitleBaseTex0=load_tim_to_adr(data,game_gulTexData[16].words[0],0,1);
TitleBaseTex0=load_color_to_adr(data,game_gulTexData[RD_PAL].words[0]+512,TitleBaseTex0,info);
free(data);
#if DW2_REGION >= DW2_REGION_US
data=sec_read(RD_SEC(0,0xe5c7,0xde30),13);
TitleCont2Tex0=load_tim_to_adr(data,game_gulTexData[17].words[0],0,1);
TitleCont2Tex0=load_color_to_adr(data,game_gulTexData[RD_PAL].words[0]+640,TitleCont2Tex0,info);
free(data);
#endif
}
