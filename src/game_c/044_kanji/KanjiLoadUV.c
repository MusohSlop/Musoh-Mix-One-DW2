typedef unsigned long long u64;
typedef struct LoadImage{u64 words[12];} __attribute__((aligned(16))) LoadImage;
extern void FlushCache(int);
extern int sceGsSetDefLoadImage(LoadImage*,short,short,short,short,short,short,short);
extern int sceGsExecLoadImage(LoadImage*,void*);
extern int sceGsSyncPath(int,unsigned short);
extern unsigned char *KanjiFont;
extern u64 *gulTexData;
extern unsigned int knjfont[1253];
static __inline__ unsigned int FindGlyph(unsigned int code){
 unsigned int low,high,mid;
 if(code<knjfont[0]||code>knjfont[1251])return 0;
 low=0;high=1252;
 while(1){
  if(high<low){mid=0;break;}
  mid=(low+high)>>1;
  if(code==knjfont[mid])break;
  if(knjfont[mid]<code)low=mid+1;
  else high=mid-1;
 }
 return mid;
}
void KanjiLoadUV(char *text,int x,int y){
 LoadImage image;
 while(*text){
  unsigned char first=text[0],second=text[1];
  if((unsigned char)(first+0x80)<0x20 || (unsigned char)(first+0x20)<0x1d){
   unsigned char *glyph=KanjiFont+FindGlyph((first<<8)|second)*288;
   text++;
   FlushCache(0);
   sceGsSetDefLoadImage(&image,(short)(gulTexData[8]>>6),16,20,x,y,24,24);
   FlushCache(0);
   sceGsExecLoadImage(&image,glyph);
   sceGsSyncPath(0,0);
   x+=24;
  }
  text++;
 }
}
