#include "044_kanji.h"
extern void KPutsPlconClear(unsigned int);
#if DW2_REGION >= DW2_REGION_US
/* US: rewritten for proportional ASCII. No glyph cell table; PutKanji places one glyph at the pen
   and the pen advances by the glyph width; word wrap (tango_tani_kaigyou) inside the window. */
extern void PutKanji(unsigned int code, unsigned int handle, int mode);
extern int tango_tani_kaigyou(int x, int width, const char *text);
extern unsigned char ToUpper(unsigned char);
extern void KWindowMCol(unsigned int color);
extern void KWindowFCol(unsigned int color);
typedef struct { int u, v, w; } AsciiCell;
extern AsciiCell gAsciiCell[];

static inline int HexDigit(unsigned char c)
{
 int value=c-'0';
 if((unsigned char)value>=10){int upper=ToUpper(c);value=(unsigned char)(upper-'A')<=5?upper-'7':0;}
 return value;
}
static inline void NewLine(void)
{
 kc.offset_x=kc.x;
 kc.offset_y+=kc.moji_h;
}
#if DW2_REGION >= DW2_REGION_EU
/* Europe: 8-bit codes; 32..125 and the accented letters 177..196 (cells 94..113), as in mojidumewx. */
static __inline__ int AsciiValid(unsigned char c)
{
 if ((c >= 32 && c <= 125) || (c >= 177 && c <= 196))
  return 1;
 return 0;
}
static __inline__ int KMojiWidth(short c)
{
 unsigned char ch = c;

 if (AsciiValid(ch)) {
  unsigned char i = ch - 32;
  int cell = i <= 93 ? ch - 32 : ch - 83;
  return gAsciiCell[cell].w * (int)kc.moji_w / 22 + 2;
 }
 return 0;
}
#else
static __inline__ int KMojiWidth(short c)
{
 unsigned char i = c - 32;

 if (i < 96)
  return gAsciiCell[i].w * (int)kc.moji_w / 22 + 2;
 return 0;
}
#endif
static inline unsigned int FindHandle(void){unsigned int i;for(i=0;i<KC_ENTRIES;i++)if(!kc.entry[i].active)return i;return 0;}
int KPutsMain(char *text,int mode,int requested,int wrap)
{
 unsigned int handle;
 unsigned char c,c1,c2;
 const unsigned char *cursor;
 if((unsigned int)requested<KC_ENTRIES){handle=requested;KPutsPlconClear(handle);}
 else handle=FindHandle();
 cursor = (const unsigned char *)text;
 while(*cursor){
  c=cursor[0];c1=cursor[1];c2=cursor[2];
  if(c=='\n')NewLine();
  else if(kc.offset_x>=kc.x+(int)kc.win_w){NewLine();if(wrap)cursor--;else if(c!=' ')cursor--;}
  else if(kc.offset_y>=kc.y+kc.win_h){kc.offset_x=kc.x;kc.offset_y=kc.y;}
  else if(tango_tani_kaigyou(kc.offset_x,kc.x+kc.win_w,(const char *)cursor)){NewLine();if(wrap)cursor--;else if(c!=' ')cursor--;}
  else if(c==0x1b){
   switch(ToUpper(c1)){
   case 'C': {
    int color = HexDigit(c2);

    cursor += 2;
    KWindowMCol(color);
    break;
   }
   case 'B':
    cursor += 2;
    break;
   case 'F': {
    int color = HexDigit(c2);

    cursor += 2;
    KWindowFCol(color);
    break;
   }
   }
  }
#if DW2_REGION >= DW2_REGION_EU
  else if(AsciiValid(c)){PutKanji(c,handle,mode);kc.offset_x+=KMojiWidth(c);}
#else
  else if((unsigned int)(c-32)<96){PutKanji(c,handle,mode);kc.offset_x+=KMojiWidth(c);}
#endif
  cursor++;
 }
 return handle;
}
#else
extern void KMakeSp(unsigned int,int,int);
extern unsigned int PutKanji(unsigned int code, unsigned int handle,
                             unsigned int cell, unsigned int mode);
extern unsigned char ToUpper(unsigned char);
extern void KWindowBCol(unsigned int color);
extern void KWindowMCol(unsigned int color);
extern void KWindowFCol(unsigned int color);

static inline int HexDigit(unsigned char c)
{
 int value=c-'0';
 if((unsigned char)value>=10){int upper=ToUpper(c);value=(unsigned char)(upper-'A')<=5?upper-'7':0;}
 return value;
}
static inline void NewLine(void)
{
 kc.offset_x=0;
 kc.offset_y++;
 kc.last_x=0;
 kc.last_y=kc.offset_y;
}
enum { GLYPH_ATLAS_COLUMNS = 42, GLYPH_ATLAS_CELLS = 1764 };

typedef struct GlyphCellContext {
    unsigned char prefix[0x12e28];
    unsigned int start_cell;
    unsigned char gap[0x15a90 - 0x12e2c];
    unsigned int used[GLYPH_ATLAS_CELLS];
} GlyphCellContext;

static inline unsigned int CellUsed(unsigned int i)
{
    return ((GlyphCellContext *)&kc)->used[i];
}

static inline unsigned int FirstCell(void)
{
    unsigned int i = ((GlyphCellContext *)&kc)->start_cell, limit = kc.table_max;

    for (; i < limit; i++)
        if (!CellUsed(i))
            return i;
    return 0;
}

static inline unsigned int FindSpan(char *text){
 unsigned int length=KPutsStrLen(text),i=((GlyphCellContext *)&kc)->start_cell,limit=kc.table_max,run=0,start=i;

 if (i < limit) {
  const unsigned int end = limit;
  do {
   if(i%GLYPH_ATLAS_COLUMNS==0)run=0;
   if(!CellUsed(i)){if(run==0){start=i;run=1;}else run++;if(run>=length)return start;}else run=0;
  } while (++i < end);
 }
 return ((GlyphCellContext *)&kc)->start_cell;
}

static inline unsigned int FindHandle(void){unsigned int i;for(i=0;i<256;i++)if(!kc.entry[i].active)return i;return 0;}
int KPutsMain(char *text,int mode,int requested)
{
 unsigned int handle,next,previous;
 unsigned char c,c1,c2;
 const unsigned char *cursor;
 if((unsigned int)requested<256){handle=requested;KPutsPlconClear(handle);}
 else handle=FindHandle();
 if(kc.put_type==2)previous=FindSpan(text);else previous=FirstCell();
 kc.last_x=kc.offset_x;kc.last_y=kc.offset_y;
 next=previous;
 cursor = (const unsigned char *)text;
 while(*cursor){
  c=cursor[0];c1=cursor[1];c2=cursor[2];
  if(next-previous>=2||next/GLYPH_ATLAS_COLUMNS!=previous/GLYPH_ATLAS_COLUMNS)KMakeSp(handle,mode,0);
  previous=next;
  if(c=='\n'){KMakeSp(handle,mode,0);NewLine();}
  else{
   if((unsigned int)kc.offset_x>=kc.cols){KMakeSp(handle,mode,0);NewLine();}
   if((unsigned int)kc.offset_y>=kc.rows){KMakeSp(handle,mode,0);kc.offset_x=0;kc.offset_y=0;kc.last_x=0;kc.last_y=0;}
   if(c==0x1b){
    switch(ToUpper(c1)){
    case 'C': {
     int color;

     KMakeSp(handle, mode, 0);
     color = HexDigit(c2);
     cursor += 2;
     KWindowMCol(color);
     break;
    }
    case 'F': {
     int color;

     KMakeSp(handle, mode, 0);
     color = HexDigit(c2);
     cursor += 2;
     KWindowFCol(color);
     break;
    }
    case 'B': {
     int color = HexDigit(c2);

     cursor += 2;
     KWindowBCol(color);
     break;
    }
    }
   }else if(c==' '){next=PutKanji(0x8140,handle,next,mode);kc.offset_x++;}
   else if((unsigned int)(c-'0')<10){next=PutKanji(c+0x821f,handle,next,mode);kc.offset_x++;}
   else if ((unsigned char)(c - 'A') < 58) {
    unsigned int glyph;

    if ((unsigned char)(c - 'A') < 26)
     glyph = c + 0x821f;
    else if ((unsigned int)(c - 'a') < 26)
     glyph = c + 0x8220;
    else
     goto advance;
    next = PutKanji(glyph, handle, previous, mode);
    kc.offset_x++;
   }else if((unsigned char)(c+0x80)<32||(unsigned char)(c+0x20)<29){cursor++;next=PutKanji((c<<8)|c1,handle,next,mode);kc.offset_x++;}
  }
advance:
  cursor++;
 }
 if(kc.sprite[kc.sp_enabled].used)KMakeSp(handle,mode,0);
 return handle;
}
#endif
