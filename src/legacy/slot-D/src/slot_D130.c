typedef unsigned long long u64;
struct Vram130{u64 words[4];};
extern struct Vram130 *gulClutData;
extern unsigned char CharBuff[2][12816];
extern u64 read_mainsprt(void);
extern void init_spritex_with_tag(void*,void*,u64,int,int),init_dprint(int);
void load_font_file(void){
 u64 tex=read_mainsprt();
 tex=(tex&0xfff8001fffffffffULL)|((gulClutData[83].words[0]>>6)<<37);
 init_spritex_with_tag(CharBuff[0],CharBuff[0]+16,tex,200,0);
 init_spritex_with_tag(CharBuff[1],CharBuff[1]+16,tex,200,0);
 init_dprint(0);
}
