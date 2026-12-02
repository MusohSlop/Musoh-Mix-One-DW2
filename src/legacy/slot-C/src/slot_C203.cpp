#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
extern "C" {
typedef unsigned long long U64;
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
unsigned int PutKanji(unsigned int code,unsigned int line,unsigned int slot,unsigned int color){unsigned int row,column,id;unsigned char*data;Image image;if(!kc.entry[line].active){kc.entry[line].active=kc.active;kc.entry[line].pad=0;kc.entry[line].start=kc.current;kc.entry[line].end=kc.current;}if(!kc.glyph[kc.current].active){kc.glyph[kc.current].active=1;KspbufSelect(0,kc.current);kc.glyph[kc.current].color=kc.color;kc.glyph[kc.current].first=slot;kc.glyph[kc.current].last=slot;}kc.glyph[kc.current].last=slot;kc.used[slot]=1;font_cell(slot,column,row);id=find_kanji(code);data=KanjiFont+id*288;FlushCache(0);r_image_load_init(&image,(short)(gulTexData->tex0>>6),16,20,(short)(column*24),(short)(row*24),24,24);FlushCache(0);r_image_load(&image,data);if(kc.mode==1)KMakeSp(line,color,1);if(kc.mode==2)return(slot+1)%kc.limit;return find_slot();}
#else
unsigned int PutKanji(unsigned int code,unsigned int line,unsigned int slot,unsigned int color){unsigned int row,column,id;unsigned char*data;Image image;if(!kc.entry[line].active){kc.entry[line].active=kc.active;kc.entry[line].pad=0;kc.entry[line].start=kc.current;kc.entry[line].end=kc.current;}if(!kc.glyph[kc.current].active){kc.glyph[kc.current].active=1;KspbufSelect(0,kc.current);kc.glyph[kc.current].color=kc.color;kc.glyph[kc.current].first=slot;kc.glyph[kc.current].last=slot;}kc.glyph[kc.current].last=slot;kc.used[slot]=1;font_cell(slot,column,row);id=find_kanji(code);data=KanjiFont+id*288;FlushCache(0);sceGsSetDefLoadImage(&image,(short)(gulTexData->tex0>>6),16,20,(short)(column*24),(short)(row*24),24,24);FlushCache(0);sceGsExecLoadImage(&image,data);if(kc.mode==1)KMakeSp(line,color,1);if(kc.mode==2)return(slot+1)%kc.limit;return find_slot();}
#endif

}
