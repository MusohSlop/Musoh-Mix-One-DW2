#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#include "dw2_prompts_draw.h"
#endif
extern "C" {
#if DW2_REGION >= DW2_REGION_US
/* US: rewritten for proportional ASCII (no kanji font, no glyph cell table). PutKanji opens the
   string entry and the current sprite at the pen position, then KMakeSp builds the glyph packet. */
#include "044_kanji.h"
extern void KMakeSp(unsigned int handle, int mode, int c);

void PutKanji(unsigned int code, unsigned int handle, int mode)
{
    if (!kc.entry[handle].active) {
        kc.entry[handle].active = kc.put_mode;
        kc.entry[handle].pad = 0;
        kc.entry[handle].start = kc.sp_enabled;
        kc.entry[handle].end = kc.sp_enabled;
        kc.entry[handle].unk10 = kc.x;
        kc.entry[handle].unk14 = kc.y;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        dw2_prompts_centred[handle & 255] = kc.centering != 0;
        dw2_prompts_beside[handle & 255] = 0;
#endif
    }
    if (!kc.sprite[kc.sp_enabled].used) {
        kc.sprite[kc.sp_enabled].used = 1;
        KspbufSelect(0, kc.sp_enabled);
        kc.sprite[kc.sp_enabled].pad[2] = kc.frame_color;
        kc.sprite[kc.sp_enabled].first = kc.offset_x;
        kc.sprite[kc.sp_enabled].last = kc.offset_y;
        kc.sprite[kc.sp_enabled].unk18 = kc.moji_w;
        kc.sprite[kc.sp_enabled].unk1c = kc.glyph_h;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    dw2_prompts_cell[kc.sprite[kc.sp_enabled].pad[1] & 2047] = (unsigned short)code;
#endif
    KMakeSp(handle, mode, code);
}
#else
typedef unsigned long long U64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
#endif
typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct Glyph{unsigned int active,pad[2],color,first,last;}Glyph;
typedef struct State{unsigned char p[0x12de0];unsigned int mode,active;unsigned char p1[0x2c];unsigned int color;unsigned char p2[0x10];unsigned int next;unsigned char p3[0x10];unsigned int limit;unsigned char p4[0x40];Entry entry[256];Glyph glyph[256];unsigned char p5[0x410];unsigned int used[1805];unsigned int current;}State;
typedef struct __attribute__((aligned(16))) Image{U64 data[12];}Image;
typedef struct Texture{unsigned char p[0x40];U64 tex0;}Texture;
extern State kc;extern unsigned int knjfont[1252];extern unsigned char*KanjiFont;extern Texture*gulTexData;
extern void*KspbufSelect(unsigned int,unsigned int);extern void FlushCache(int),KMakeSp(unsigned int,unsigned int,unsigned int);extern int sceGsSetDefLoadImage(Image*,short,short,short,short,short,short,short),sceGsExecLoadImage(Image*,void*);
static __inline__ unsigned int find_kanji(unsigned int code){unsigned int low,high,mid;if(code<knjfont[0]||code>knjfont[1251])return 0;low=0;high=1252;for(;;){if(high<low){mid=0;break;}mid=(low+high)/2;if(code==knjfont[mid])break;if(code>knjfont[mid])low=mid+1;else high=mid-1;}return mid;}
static __inline__ unsigned int find_slot(void){unsigned int i;for(i=kc.next;i<kc.limit;i++)if(!kc.used[i])return i;return 0;}
static __inline__ void font_cell(unsigned int slot,unsigned int&column,unsigned int&row){column=slot%42;row=slot/42;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
unsigned int PutKanji(unsigned int code,unsigned int line,unsigned int slot,unsigned int color){unsigned int row,column,id;unsigned char*data;Image image;if(!kc.entry[line].active){kc.entry[line].active=kc.active;kc.entry[line].pad=0;kc.entry[line].start=kc.current;kc.entry[line].end=kc.current;dw2_prompts_centred[line&255]=*(unsigned int*)kc.p1!=0;dw2_prompts_beside[line&255]=0;}dw2_prompts_cell[slot&2047]=(unsigned short)code;if(!kc.glyph[kc.current].active){kc.glyph[kc.current].active=1;KspbufSelect(0,kc.current);kc.glyph[kc.current].color=kc.color;kc.glyph[kc.current].first=slot;kc.glyph[kc.current].last=slot;}kc.glyph[kc.current].last=slot;kc.used[slot]=1;font_cell(slot,column,row);id=find_kanji(code);data=KanjiFont+id*288;FlushCache(0);r_image_load_init(&image,(short)(gulTexData->tex0>>6),16,20,(short)(column*24),(short)(row*24),24,24);
#else
unsigned int PutKanji(unsigned int code,unsigned int line,unsigned int slot,unsigned int color){unsigned int row,column,id;unsigned char*data;Image image;if(!kc.entry[line].active){kc.entry[line].active=kc.active;kc.entry[line].pad=0;kc.entry[line].start=kc.current;kc.entry[line].end=kc.current;}if(!kc.glyph[kc.current].active){kc.glyph[kc.current].active=1;KspbufSelect(0,kc.current);kc.glyph[kc.current].color=kc.color;kc.glyph[kc.current].first=slot;kc.glyph[kc.current].last=slot;}kc.glyph[kc.current].last=slot;kc.used[slot]=1;font_cell(slot,column,row);id=find_kanji(code);data=KanjiFont+id*288;FlushCache(0);sceGsSetDefLoadImage(&image,(short)(gulTexData->tex0>>6),16,20,(short)(column*24),(short)(row*24),24,24);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
DW2_TEXTURE_LOAD((short)(gulTexData->tex0>>6),16,20,(short)(column*24),(short)(row*24),24,24,data);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
FlushCache(0);r_image_load(&image,data);if(kc.mode==1)KMakeSp(line,color,1);if(kc.mode==2)return(slot+1)%kc.limit;return find_slot();}
#else
FlushCache(0);sceGsExecLoadImage(&image,data);if(kc.mode==1)KMakeSp(line,color,1);if(kc.mode==2)return(slot+1)%kc.limit;return find_slot();}
#endif
#endif
}
