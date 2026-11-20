/* TextureManager.cpp: build a GS texture and image packets from a DIB. */
typedef unsigned char Byte;
typedef unsigned long U64;
typedef unsigned int UI80 __attribute__((mode(TI)));
struct RGBA{Byte b,g,r,a;};
/* Alias-set retype: one-member unions give the DIB field loads alias set 0, so they order against the header stores as under -fno-strict-aliasing */ class CWinDib{public:int headerSize;union{int width;};union{int height;};short planes,bits;char headerRest[24];RGBA palette[256];Byte*pixels;int extra;CWinDib();~CWinDib();bool Read(const char*);};
struct Header;
class CTexture {
public:
 struct SRegEnv { char data[112]; SRegEnv(); };
 Header *header;
 int field4, field8;
 unsigned flags;
 SRegEnv env[2];
 CTexture() { header = 0; field8 = 0; field4 = 0; flags = 0; }
 ~CTexture();
 bool Create(UI80 *, bool);
};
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
struct STexInfo {
 U64 tex1, addrTex1;
 U64 tex0, addrTex0;
 U64 mip1, addrMip1;
 U64 mip2, addrMip2;
};
/* Each GIF image tag occupies the quadword before its payload. */
struct ImagePacket {
 U64 tag, regs;
};
struct Header {
 short additionalMipCount, paletteCount, psm, palettePsm;
 short width, height, imageSize, paletteSize;
 STexInfo texture;
 ImagePacket *image, *palette;
 int pad[2];
};
static inline void SetEnv(STexInfo *texture, U64 tex0)
{
 texture->addrTex1 = 20;
 texture->tex0 = tex0;
 texture->addrTex0 = 6;
 texture->mip1 = 0;
 texture->addrMip1 = 52;
 texture->mip2 = 0;
 texture->addrMip2 = 54;
}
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
 short textureQwords=imageQwords+1;int headerQwords=paletteQwords+sizeof(Header)/16;int total=textureQwords+headerQwords;
 Header*h=(Header*)memalign(16,total*16);if(!h){Trace("(CTexture::ReadFromDIB) Cannot allocate memory 0x%0x qword.\n",total);return 0;}
 ImagePacket *image = reinterpret_cast<ImagePacket *>(h + 1);
 const U64 buffer = ((U64)tbw << 14) | 0x4000000000000000UL;
 image->regs = 0;
 h->texture.tex1 = 97;
 ImagePacket *paletteImage = image + textureQwords;
 const U64 dimensions = ((U64)th << 30) | ((U64)tw << 26);
 const U64 mode = ((U64)format << 20) | 0x400000000UL;
 h->paletteCount = paletteQwords != 0;
 const int width = dib.width, height = dib.height;
 h->palettePsm=0;
 const U64 tex0 = (buffer | dimensions) | mode;
 const int palettePayload = paletteQwords - 1;
 h->palette = paletteImage;
 SetSize(h,width,height);
 SetEnv(&h->texture,tex0);
 h->image = image;
 h->paletteSize = palettePayload;
 h->additionalMipCount=0;
 const int texturePayload = textureQwords - 1;
 image->tag = (texturePayload | 0x8000) | 0x800000000000000ULL;
 h->imageSize = texturePayload;
 h->psm=format;
 Byte*dst=(Byte*)(image+1),*src=dib.pixels;int count=dib.width*dib.height;
 switch(dib.bits){
 case 8:
  while (--count != -1) *dst++=*src++;
  break;
 case 24:
  if (--count != -1){
  Byte *blue=dst+2, *alpha=dst+3;
  do {
   Byte *const pixel = alpha - 3;
   pixel[0]=src[2];
   pixel[1]=src[1];
   *blue=src[0];
   blue = reinterpret_cast<Byte *>(reinterpret_cast<unsigned int>(blue) + 4);
   src+=3;
   *alpha=128;
   alpha = reinterpret_cast<Byte *>(reinterpret_cast<unsigned int>(alpha) + 4);
  } while (--count != -1);
  }
  break;
 case 32:
  if (--count != -1){
  Byte *alpha=dst+3, *blue=dst+2;
  do {
   Byte *const pixel = alpha - 3;
   pixel[0]=src[2];
   pixel[1]=src[1];
   *blue=src[0];
   blue = reinterpret_cast<Byte *>(reinterpret_cast<unsigned int>(blue) + 4);
   Byte alpha_value=src[3];
   src+=4;
   *alpha=alpha_value;
   alpha = reinterpret_cast<Byte *>(reinterpret_cast<unsigned int>(alpha) + 4);
  } while (--count != -1);
  }
  break;
 }
 if(paletteQwords){
  ImagePacket *pal = h->palette;
  pal->tag = (palettePayload | 0x8000) | 0x800000000000000ULL;
  pal->regs = 0;
  int i;
  RGBA *alpha = dib.palette;
  const RGBA *scan = alpha;
  for(i=0;i<256;i++,scan++)
   if(scan->a)break;
  if(i>=256){
   for(i=255;i>=0;i--,alpha++)
    alpha->a=128;
  }
  Byte *output=(Byte *)(pal+1);
  const RGBA *entry=dib.palette;
  for (int block = 0; block < 8; block++) {
   for (int j = 7; j >= 0; j--) {
    const RGBA *q = entry++;
    output[0] = q->r;
    output[1] = q->g;
    output[2] = q->b;
    output[3] = q->a;
    output += 4;
   }
   output += 32;
   for (int j = 7; j >= 0; j--) {
    const RGBA *q = entry++;
    output[0] = q->r;
    output[1] = q->g;
    output[2] = q->b;
    output[3] = q->a;
    output += 4;
   }
   output -= 64;
   for (int j = 7; j >= 0; j--) {
    const RGBA *q = entry++;
    output[0] = q->r;
    output[1] = q->g;
    output[2] = q->b;
    output[3] = q->a;
    output += 4;
   }
   output += 32;
   for (int j = 7; j >= 0; j--) {
    const RGBA *q = entry++;
    output[0] = q->r;
    output[1] = q->g;
    output[2] = q->b;
    output[3] = q->a;
    output += 4;
   }
  }
 }
 files.Add((UI80 *)h);
 CTexture*t=new CTexture;if(!t)return 0;if(!t->Create((UI80 *)h,false))return 0;textures.Add(t);return 1;
}
