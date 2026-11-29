#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define GOVER_SEC_TEX 0xde42
#define GOVER_PAD_EXIT 0x2008
#elif DW2_REGION >= DW2_REGION_US
#define GOVER_SEC_TEX 0xe5d9
#define GOVER_PAD_EXIT 0x2008
#else
#define GOVER_SEC_TEX 0xe6c9
#define GOVER_PAD_EXIT 0x4008
#endif
// main_callback ISR writes pad_data/pad_tr at 0x201030/0x20103c.
typedef unsigned long long u64;struct Gul{u64 words[4];};struct Tex{int fields[8];};extern struct Gul game_gulTexData[50];extern struct Tex GOverTexInfo;extern char GOver_Pkt[2][224];extern volatile u64 pad_tr;
extern void change_gulbufdata(int),free(void*),GSPRM_InitVif1Code(void*,int),GSPRM_InitSprtPacket(void*,u64,struct Tex*,int),SetClearColor(int,int,int),GOVER_Draw(int),msSeOn(int,int,int,int,int),kSndWrapFlush(int),msSeAllOff(void);extern int wait_vsync(void);extern void*sec_read(int,int);extern u64 load_tim_to_adr(void*,u64,int,int),load_color_to_adr(void*,u64,u64,u64*);
#if DW2_REGION >= DW2_REGION_EU
/* Europe: the texture/packet setup moved to GOVER_Init (EU-only unit); 50 Hz frame counts. */
#if DW2_PAL
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
extern void GOVER_Init(void);
void GOVER_Main(void){GOVER_Init();SetClearColor(0,0,0);{int frame;for(frame=0;frame<=16;frame++){GOVER_Draw(frame*8);wait_vsync();}}msSeOn(2,0,112,64,60);{int frame=0;do{GOVER_Draw(128);frame++;kSndWrapFlush(0);wait_vsync();if(frame>=FR(240))break;}while(frame<=FR(180)||!(pad_tr&GOVER_PAD_EXIT));}{int frame,brightness=128;for(frame=16;frame>=0;frame--){GOVER_Draw(brightness);wait_vsync();brightness-=8;}}SetClearColor(0,0,0);wait_vsync();wait_vsync();msSeAllOff();}
#else
void GOVER_Main(void){int i;void*data;u64 tex,info[2];char*base;change_gulbufdata(1);data=sec_read(GOVER_SEC_TEX,141);tex=load_tim_to_adr(data,game_gulTexData[4].words[0],0,1);tex=load_color_to_adr(data,game_gulTexData[3].words[0],tex,info);free(data);for(i=0;i<2;i++){base=GOver_Pkt[i];GSPRM_InitVif1Code(base,13);GSPRM_InitSprtPacket(base+16,tex,&GOverTexInfo,1);}SetClearColor(0,0,0);{int frame;for(frame=0;frame<=16;frame++){GOVER_Draw(frame*8);wait_vsync();}}msSeOn(2,0,112,64,60);{int frame=0;do{GOVER_Draw(128);frame++;kSndWrapFlush(0);wait_vsync();if(frame>=240)break;}while(frame<=180||!(pad_tr&GOVER_PAD_EXIT));}{int frame,brightness=128;for(frame=16;frame>=0;frame--){GOVER_Draw(brightness);wait_vsync();brightness-=8;}}SetClearColor(0,0,0);wait_vsync();wait_vsync();msSeAllOff();}
#endif
