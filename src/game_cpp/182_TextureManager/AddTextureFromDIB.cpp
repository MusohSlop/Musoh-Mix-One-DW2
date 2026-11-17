typedef unsigned char Byte;
typedef unsigned long U64;
typedef unsigned int UI80 __attribute__((mode(TI)));
struct RGBA{Byte b,g,r,a;};
class CWinDib{public:int headerSize,width,height;short planes,bits;char headerRest[24];RGBA palette[256];Byte*pixels;int extra;CWinDib();~CWinDib();bool Read(const char*);};
class CTexture{public:struct SRegEnv{char data[112];SRegEnv();};int a,b,c,flags;SRegEnv env[2];CTexture(){a=0;c=0;b=0;flags=0;}~CTexture();int Create(UI80 *,bool);};
namespace CU { template<class T, int N> struct CPtrArray {
 T *items[N]; int count, pad[2];
 void Add(T *p) { items[count++] = p; }
}; }
class CTextureManager { public:
 CU::CPtrArray<CTexture,4096> textures;
 CU::CPtrArray<UI80,4096> files;
 int AddTextureFromDIB(const char *);
};
extern "C" void*memalign(unsigned,unsigned);
void Trace(const char*,...);
struct Header{short zero,hasPalette,format,zero2,width,height,imageSize,paletteSize;U64 env[8];unsigned image,palette;int pad[2];};
static inline void CopyPalette(Byte*&dst,RGBA*&src){for(int i=7;i>=0;i--){RGBA*p=src++;dst[0]=p->r;dst[1]=p->g;dst[2]=p->b;dst[3]=p->a;dst+=4;}}
static inline void SetEnv(U64*env,U64 tex0){env[1]=20;env[2]=tex0;env[3]=6;env[4]=0;env[5]=52;env[6]=0;env[7]=54;}
static inline void SetSize(Header*h,int width,int height){h->width=width;h->height=height;}
static inline short TexBufWidth(int w){return w>64?w/64:1;}
int CTextureManager::AddTextureFromDIB(const char*name){
 CWinDib dib;if(!dib.Read(name))return 0;
 short tbw=TexBufWidth(dib.width);
 short tw=0;
 while(tw<11){if((dib.width>>tw)==2){tw++;break;}tw++;}if(tw>=11)return 0;
 short th=0;while(th<11){if((dib.height>>th)==2){th++;break;}th++;}if(th>=11)return 0;
 int paletteQwords=0,format=0;unsigned imageQwords;
 switch(dib.bits){case 8:paletteQwords=65;format=19;imageQwords=((unsigned)(dib.width*dib.height)>>4);break;case 24:case 32:imageQwords=((unsigned)(dib.width*dib.height)>>2);break;default:return 0;}
 short textureQwords=imageQwords+1;int total=textureQwords+(paletteQwords+sizeof(Header)/16);
 Header*h=(Header*)memalign(16,total*16);if(!h){Trace("(CTexture::ReadFromDIB) Cannot allocate memory 0x%0x qword.\n",total);return 0;}
 U64 dimensions=((U64)th<<30)|((U64)tw<<26);
 U64 buffer=((U64)tbw<<14)|0x4000000000000000UL;
 U64 mode=((U64)format<<20)|0x400000000UL;
 U64 tex0=(buffer|dimensions)|mode;
 h->env[0]=97;
 h->hasPalette=paletteQwords!=0;
 SetSize(h,dib.width,dib.height);
 h->paletteSize=paletteQwords-1;
 h->zero=0;
 h->format=format;
 h->zero2=0;
 h->imageSize=textureQwords-1;
 SetEnv(h->env,tex0);
 U64 *image=(U64 *)(h+1);
 U64 *paletteImage=(U64 *)((Byte *)image+textureQwords*16);
 image[0]=((textureQwords-1)|0x8000)|0x800000000000000ULL;
 h->palette=(unsigned)paletteImage;
 h->image=(unsigned)image;
 image[1]=0;
 Byte*dst=(Byte*)(image+2),*src=dib.pixels;int count=dib.width*dib.height;
 switch(dib.bits){
 case 8:
  for(int i=count-1;i!=-1;i--) *dst++=*src++;
  break;
 case 24:{
  Byte *blue=dst+2, *alpha=dst+3;
  for(int i=count-1;i!=-1;i--){
   alpha[-3]=src[2];
   alpha[-2]=src[1];
   Byte blue_value=src[0];
   src+=3;
   *blue=blue_value;
   *alpha=128;
   blue=(Byte *)((unsigned)blue+4);
   alpha=(Byte *)((unsigned)alpha+4);
  }
  break;}
 case 32:{
  Byte *blue=dst+2, *alpha=dst+3;
  for(int i=count-1;i!=-1;i--){
   alpha[-3]=src[2];
   alpha[-2]=src[1];
   *blue=src[0];
   blue=(Byte *)((unsigned)blue+4);
   Byte alpha_value=src[3];
   src+=4;
   *alpha=alpha_value;
   alpha=(Byte *)((unsigned)alpha+4);
  }
  break;}
 }
 if(paletteQwords){U64*pal=(U64*)h->palette;pal[0]=((paletteQwords-1)|0x8000)|0x800000000000000ULL;pal[1]=0;int i;RGBA*p=dib.palette;
  for(i=0;i<256;i++,p++)if(p->a)break;
  if(i>=256){p=dib.palette;for(i=255;i>=0;i--,p++)p->a=128;}
  dst=(Byte*)(pal+2);p=dib.palette;
  for(i=0;i<8;i++){{for(int j=7;j>=0;j--){RGBA*q=p++;dst[0]=q->r;dst[1]=q->g;dst[2]=q->b;dst[3]=q->a;dst+=4;}}dst+=32;{for(int j=7;j>=0;j--){RGBA*q=p++;dst[0]=q->r;dst[1]=q->g;dst[2]=q->b;dst[3]=q->a;dst+=4;}}dst-=64;{for(int j=7;j>=0;j--){RGBA*q=p++;dst[0]=q->r;dst[1]=q->g;dst[2]=q->b;dst[3]=q->a;dst+=4;}}dst+=32;{for(int j=7;j>=0;j--){RGBA*q=p++;dst[0]=q->r;dst[1]=q->g;dst[2]=q->b;dst[3]=q->a;dst+=4;}}}
 }
 files.Add((UI80 *)h);
 CTexture*t=new CTexture;if(!t)return 0;if(!t->Create((UI80 *)h,false))return 0;textures.Add(t);return 1;
}
