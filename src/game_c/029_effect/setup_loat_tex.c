#include "region.h"
typedef unsigned long long U64;
/* the US disc moves these files 0xe4 sectors down */
/* the European disc 0x797 sectors further down; its first three effect textures take CLUT 576.. (US 688..) */
#if DW2_REGION >= DW2_REGION_EU
#define SEC(s) ((s) - 0xe4 - 0x797)
#define FX_CLUT 576
#elif DW2_REGION >= DW2_REGION_US
#define SEC(s) ((s) - 0xe4)
#define FX_CLUT 688
#else
#define SEC(s) (s)
#define FX_CLUT 688
#endif
typedef struct { U64 base; U64 words[3]; } Clut;
extern Clut *gulClutData;
extern U64 FIRE1_TEX,SMOKE1_TEX,SIBUKI_TEX,HIT_TEX,PART_RED,PART_BLU,PART_GRA,PART_GRE,PART_YEL,CHARGE_TEX,PIYO_TEX,GURD_TEX,HAJI_TEX,ZERI_TEX,RAMPIKA_TEX,RAMWA_Y_TEX,RAMWA_B_TEX,RAMWA_R_TEX,RAMWA_G_TEX,RAMWA_P_TEX,RAMWA_C_TEX,SNOW_TEX,FLARE_TEX,SUN_TEX,HEI_TEX,STAR01_TEX;
extern void *sec_read(int,int);
extern U64 load_tim(void *,int,int,int,int,int),load_tim2(void *,int,int,int,int,int),load_color(void *,int,U64);
extern void free(void *);
#define LOAD(name,sector,count,fn,x,y,page,palette) p=sec_read(SEC(sector),count);name=fn(p,x,y,page,palette,0);free(p)
#define COLOR(name,sector,palette) p=sec_read(SEC(sector),1);name=load_color(p,palette,RAMWA_Y_TEX);free(p)
void setup_loat_tex(void){
 void *p;
 LOAD(FIRE1_TEX,0xec45,17,load_tim2,0,0,46,FX_CLUT);
 LOAD(SMOKE1_TEX,0xec56,17,load_tim2,0,0,47,FX_CLUT + 1);
 LOAD(SIBUKI_TEX,0xec67,9,load_tim2,0,128,44,FX_CLUT + 2);
 LOAD(HIT_TEX,0xec70,5,load_tim,0,0,44,297);
 LOAD(PART_RED,0xec75,1,load_tim,0,0,45,298);
 PART_BLU=(PART_RED&0xfff8001fffffffffULL)|((gulClutData[299].base>>6)<<37);
 PART_GRA=(PART_RED&0xfff8001fffffffffULL)|((gulClutData[300].base>>6)<<37);
 PART_GRE=(PART_RED&0xfff8001fffffffffULL)|((gulClutData[301].base>>6)<<37);
 PART_YEL=(PART_RED&0xfff8001fffffffffULL)|((gulClutData[302].base>>6)<<37);
 LOAD(CHARGE_TEX,0xec76,9,load_tim,0,128,46,303);
 LOAD(PIYO_TEX,0xec7f,1,load_tim,0,32,45,304);
 LOAD(GURD_TEX,0xec80,3,load_tim,0,0,48,261);
 LOAD(HAJI_TEX,0xec83,3,load_tim,64,0,48,262);
 LOAD(ZERI_TEX,0xec86,3,load_tim,192,0,48,263);
 LOAD(RAMPIKA_TEX,0xec89,3,load_tim,0,64,48,264);
 LOAD(RAMWA_Y_TEX,0xec8c,3,load_tim,128,0,48,270);
 COLOR(RAMWA_B_TEX,0xec8f,265);
 COLOR(RAMWA_R_TEX,0xec90,266);
 COLOR(RAMWA_G_TEX,0xec91,267);
 COLOR(RAMWA_P_TEX,0xec92,268);
 COLOR(RAMWA_C_TEX,0xec93,269);
 LOAD(SUN_TEX,0xec9f,3,load_tim,64,64,48,271);
 FLARE_TEX=(HAJI_TEX&0xfff8001fffffffffULL)|((gulClutData[264].base>>6)<<37);
 LOAD(SNOW_TEX,0xec9e,1,load_tim,0,64,45,309);
 LOAD(HEI_TEX,0xec99,3,load_tim,0,128,45,307);
 LOAD(STAR01_TEX,0xec9c,2,load_tim,0,192,45,308);
}
