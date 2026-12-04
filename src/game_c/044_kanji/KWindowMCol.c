#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
/* EU kc layout: US offset -> EU offset (window/seat +0x21c00, after sprites +0x25800,
   fades/sp_anim +0x25f80, after sp_anim +0x2f580) */
#define KCO(o) ((o)>=0x375a0?(o)+0x2f580:(o)>=0x2caf8?(o)+0x25f80:(o)>=0x2c268?(o)+0x25800:(o)+0x21c00)
#else
#define KCO(o) (o)
#endif
typedef struct WindowContext {
 unsigned char unknown[KCO(0x271e4)];
 unsigned int centering,field_12dec,field_12df0;
 unsigned char unknown_271f0[0x18];
 unsigned int main_color,background_color,frame_color;
 unsigned int field_27214,field_27218,return_width;
 unsigned int field_27220;
 unsigned int loop_state;
 unsigned char unknown_27228[KCO(0x389a0)-KCO(0x27228)];
 unsigned int mosaic;
} WindowContext;
extern WindowContext kc;
void KWindowMCol(unsigned int color) {kc.main_color=color<17?color:16;}
void KWindowBCol(unsigned int color) {kc.background_color=color<17?color:16;}
void KWindowFCol(unsigned int color) {kc.frame_color=color<17?color:16;}
void KWindowSetCentering(int center) {kc.centering=center;kc.field_12dec=0;kc.field_12df0=0;}
void KWindowSetMozaiku(unsigned int mosaic) {kc.mosaic=mosaic;}
void KWindowSetRetwy(int width) {kc.return_width=width?width:1;}
int KPutsLoopChk(void) {return kc.loop_state!=0x40080;}
#else
typedef struct WindowContext {
 unsigned char unknown[0x12de0];
 unsigned int put_type,field_12de4,centering,field_12dec,field_12df0;
 unsigned char unknown_12df4[16];
 int offset_x,offset_y;
 unsigned int main_color,background_color,frame_color;
 unsigned int field_12e18,return_width;
 unsigned char unknown_12e20[8];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the sub table word is the first glyph cell KPutsMain uses (an int; its callers pass 0 and 11) */
 unsigned int sub_table;
#else
 void *sub_table;
#endif
 unsigned char unknown_12e2c[12];
 unsigned int loop_state,table_max;
 unsigned char unknown_12e40[0xc088];
 unsigned int mosaic;
} WindowContext;
extern WindowContext kc;
void KWindowOffsetPos(int x,int y) {kc.offset_x=x;kc.offset_y=y;}
void KWindowMCol(unsigned int color) {kc.main_color=color<17?color:16;}
void KWindowBCol(unsigned int color) {kc.background_color=color<17?color:16;}
void KWindowFCol(unsigned int color) {kc.frame_color=color<17?color:16;}
void KWindowPutType(unsigned int type) {kc.put_type=type<4?type:3;}
void KWindowSetCentering(int center) {kc.centering=center;kc.field_12dec=0;kc.field_12df0=0;}
void KWindowSetMozaiku(unsigned int mosaic) {kc.mosaic=mosaic;}
void KWindowSetRetwy(int width) {kc.return_width=width?width:1;}
void KPutsTbmaxSet(unsigned int max) {kc.table_max=max<1765?max:1764;}
int KPutsLoopChk(void) {return kc.loop_state!=0x40100;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
void KPutsStbSet(int enabled,int table) {if(enabled)kc.sub_table=table;else kc.sub_table=0;}
#else
void KPutsStbSet(int enabled,void *table) {if(enabled)kc.sub_table=table;else kc.sub_table=0;}
#endif
#endif
