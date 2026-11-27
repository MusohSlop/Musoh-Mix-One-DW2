#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
/* EU kc layout: US offset -> EU offset (window/seat +0x21c00, after sprites +0x25800,
   fades/sp_anim +0x25f80, after sp_anim +0x2f580) */
#define KCO(o) ((o)>=0x375a0?(o)+0x2f580:(o)>=0x2caf8?(o)+0x25f80:(o)>=0x2c268?(o)+0x25800:(o)+0x21c00)
#define KW_HMAX 512 /* PAL height */
#else
#define KCO(o) (o)
#define KW_HMAX 448
#endif
typedef struct WindowSizes {unsigned char unknown[KCO(0x271e8)];unsigned int cursor_x,cursor_y;int x,y;unsigned int width,height;int offset_x,offset_y;unsigned int colors[3];unsigned int char_width,glyph_h,char_height;} WindowSizes;
extern WindowSizes kc;
void KWindowSize(unsigned int width,unsigned int height){if(width>640)width=640;if(height>KW_HMAX)height=KW_HMAX;kc.width=width;kc.height=height;kc.cursor_x=0;kc.cursor_y=0;}
void KWindowMojiSize(unsigned int width,unsigned int height){if(!width)width=16;if(!height)height=28;kc.glyph_h=height;kc.char_width=width;kc.char_height=height;}
void KWindowPos(int x,int y){kc.cursor_x=0;kc.cursor_y=0;kc.x=x;kc.y=y;kc.offset_x=x;kc.offset_y=y;}
#else
typedef struct WindowSizes {unsigned char unknown[0x12dec];unsigned int cursor_x,cursor_y,width,height,columns,rows;int offset_x,offset_y;unsigned int colors[3];unsigned int char_width,char_height;unsigned char unknown1[12];int x,y;} WindowSizes;
extern WindowSizes kc;
extern int gResV_div;
void KWindowSize(unsigned int width,unsigned int height){kc.width=width<641?width:640;kc.height=height<449?height:448;kc.columns=kc.width/kc.char_width;kc.rows=kc.height/kc.char_height;kc.cursor_x=0;kc.cursor_y=0;kc.offset_x=0;kc.offset_y=0;}
void KWindowMojiSize(unsigned int size){if(!size)size=24;kc.char_width=size;kc.char_height=size;kc.columns=kc.width/size;kc.rows=kc.height/size;}
void KWindowPos(int x,int y){kc.x=x;kc.y=y/gResV_div;kc.cursor_x=0;kc.cursor_y=0;kc.offset_x=0;kc.offset_y=0;}
#endif
