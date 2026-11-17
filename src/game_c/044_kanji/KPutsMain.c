#include "044_kanji.h"
extern void KPutsPlconClear(unsigned int);
extern void KMakeSp(unsigned int,int,int);
extern unsigned int PutKanji(int,unsigned int,unsigned int,int);
extern unsigned char ToUpper(unsigned char);
extern void KWindowBCol(int),KWindowMCol(int),KWindowFCol(int);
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
/* Glyph cell occupancy words begin at kc+0x15a90. */
static inline unsigned int CellUsed(unsigned int i){return *(unsigned int*)((char*)&kc+(i*4+0x15a90));}
static inline unsigned int FirstCell(void){unsigned int i=(unsigned int)kc.sub_table,limit=kc.table_max;for(;i<limit;i++)if(!CellUsed(i))return i;return 0;}
static inline unsigned int FindSpan(char *text){
 unsigned int length=KPutsStrLen(text),i=(unsigned int)kc.sub_table,limit=kc.table_max,run=0,start=i;

 for(;i<limit;i++){
  if(i%42==0)run=0;
  if(!CellUsed(i)){if(run==0){start=i;run=1;}else run++;if(run>=length)return start;}else run=0;
 }
 return (unsigned int)kc.sub_table;
}

static inline unsigned int FindHandle(void){unsigned int i;for(i=0;i<256;i++)if(!kc.entry[i].active)return i;return 0;}
int KPutsMain(char *text,int mode,int requested)
{
 unsigned int handle,first,next,previous;
 unsigned char c,c1,c2;
 if((unsigned int)requested<256){handle=requested;KPutsPlconClear(handle);}
 else handle=FindHandle();
 if(kc.put_type==2)first=FindSpan(text);else first=FirstCell();
 kc.last_x=kc.offset_x;kc.last_y=kc.offset_y;
 next=first;previous=first;
 while(*(unsigned char *)text){
  c=(unsigned char)text[0];c1=(unsigned char)text[1];c2=(unsigned char)text[2];
  if(next-previous>=2||next/42!=previous/42)KMakeSp(handle,mode,0);
  previous=next;
  if(c=='\n'){KMakeSp(handle,mode,0);NewLine();}
  else{
   if((unsigned int)kc.offset_x>=kc.cols){KMakeSp(handle,mode,0);NewLine();}
   if((unsigned int)kc.offset_y>=kc.rows){KMakeSp(handle,mode,0);kc.offset_x=0;kc.offset_y=0;kc.last_x=0;kc.last_y=0;}
   if(c==0x1b){
    switch(ToUpper(c1)){
    case 'B':text+=2;KWindowBCol(HexDigit(c2));break;
    case 'C':KMakeSp(handle,mode,0);text+=2;KWindowMCol(HexDigit(c2));break;
    case 'F':KMakeSp(handle,mode,0);text+=2;KWindowFCol(HexDigit(c2));break;
    }
   }else if(c==' '){next=PutKanji(0x8140,handle,next,mode);kc.offset_x++;}
   else if((unsigned int)(c-'0')<10){next=PutKanji(c+0x821f,handle,next,mode);kc.offset_x++;}
   else if((unsigned char)(c-'A')<58){
    if((unsigned char)(c-'A')<26){next=PutKanji(c+0x821f,handle,previous,mode);kc.offset_x++;}
    else if((unsigned int)(c-'a')<26){next=PutKanji(c+0x8220,handle,previous,mode);kc.offset_x++;}
   }else if((unsigned char)(c+0x80)<32||(unsigned char)(c+0x20)<29){text++;next=PutKanji((c<<8)|c1,handle,next,mode);kc.offset_x++;}
  }
  text++;
 }
 if(kc.sprite[kc.sp_enabled].used)KMakeSp(handle,mode,0);
 return handle;
}
