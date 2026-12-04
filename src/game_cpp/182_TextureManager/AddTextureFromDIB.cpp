/* TextureManager.cpp: build a GS texture and image packets from a DIB. */
typedef unsigned char Byte;
typedef unsigned long U64;
typedef unsigned int UI80 __attribute__((mode(TI)));
struct RGBA{Byte b,g,r,a;};
class CWinDib{public:int headerSize;int width;int height;short planes,bits;char headerRest[24];RGBA palette[256];Byte*pixels;int extra;CWinDib();~CWinDib();bool Read(const char*);};
struct Header;
class CTexture {
public:
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 struct SRegEnv { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));   /* PC: the GIF packet qword-aligned, */
  char data[0x60]; void *dw2_p60[2]; char dw2_tail[8]; SRegEnv(); };                         /* its two transfer pointers typed */
#else
 struct SRegEnv { char data[112]; SRegEnv(); };
#endif
 Header *header;
 int field4, field8;
 unsigned flags;
 SRegEnv env[2];
 CTexture() { header = 0; field8 = 0; field4 = 0; flags = 0; }
 ~CTexture();
 bool Create(UI80 *, bool);
};
namespace CU { template<class T, int N> struct CPtrArray {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 T *items[N]; int count; T **dw2_begin, **dw2_end;   /* PC: begin and end are pointers (the full views name them) */
#else
 T *items[N]; int count, pad[2];
#endif
 void Add(T *p) { items[count++] = p; }
}; }
class CTextureManager { public:
 CU::CPtrArray<CTexture,4096> textures;
 CU::CPtrArray<UI80,4096> files;
 int AddTextureFromDIB(const char *);
};
extern "C" void*memalign(unsigned,unsigned);
void Trace(const char*,...);
union U64Word { U64 d; struct { U64 low : 14, high : 50; } f; };
struct STexInfo {
 U64 tex1, addrTex1;
 U64 tex0; U64 addrTex0;
 U64Word mip1; U64 addrMip1;
 U64Word mip2; U64 addrMip2;
};
/* Each GIF image tag occupies the quadword before its payload. */
struct ImagePacket {
 U64 tag; union { U64 d; int w[2]; } regs;
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): an image word of the header stays 4 bytes and keeps the file's quadword offset from the header
   (Create does not relocate it; the readers add the header) */
union SImageRef { int quadwordOffset; };
#else
union SImageRef { int quadwordOffset; ImagePacket *image; };
#endif
struct Header {
 short additionalMipCount, paletteCount, psm, palettePsm;
 short width, height, imageSize, paletteSize;
 STexInfo texture;
 SImageRef images[4];
};
static inline void SetTag(ImagePacket *p, int size)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 (void)p; (void)size;   /* PC: no tag (the texels' count is the transfer's size: WriteFrameBuffer.cpp, dw2_list_xfer) */
#else
 p->tag = (size | 0x8000) | 0x800000000000000ULL;
 p->regs.d = 0;
#endif
}

static inline short TexBufWidth(int w){return w>64?w/64:1;}
int CTextureManager::AddTextureFromDIB(const char*name){
 CWinDib dib;if(!dib.Read(name))return 0;
 short tbw=TexBufWidth(dib.width);
 short tw=0;
 while(tw<11){if((dib.width>>tw)==2){tw++;break;}tw++;}if(tw>=11)return 0;
 short th=0;while(th<11){if((dib.height>>th)==2){th++;break;}th++;}if(th>=11)return 0;
 int paletteQwords=0,format=0;unsigned imageQwords;
 switch(dib.bits){case 8:paletteQwords=65;format=19;imageQwords=((unsigned)(dib.width*dib.height)>>4);break;case 24:case 32:imageQwords=((unsigned)(dib.width*dib.height)>>2);break;default:return 0;}
 int n=imageQwords+1;n<<=16;
 /* FAKEMATCH: the empty loop notes make the sign extension a scheduling barrier (memalign argument order). */
 do {} while (0);
 int textureQwords=n>>16;n=paletteQwords+sizeof(Header)/16;int total=textureQwords+n;
 Header*h=(Header*)memalign(16,total*16);if(!h){Trace("(CTexture::ReadFromDIB) Cannot allocate memory 0x%0x qword.\n",total);return 0;}
    const int width = dib.width;
    const int height = dib.height;
    h->additionalMipCount=0;
    h->paletteCount = paletteQwords != 0;
    h->psm=format;
    h->palettePsm=0;
    h->width=width;
    h->height=height;
    h->imageSize = textureQwords - 1;
    const U64 dimensions = ((U64)th << 30) | ((U64)tw << 26);
    h->paletteSize = paletteQwords - 1;
    const U64 buffer = ((U64)tbw << 14) | 0x4000000000000000UL;
    const U64 mode = ((U64)format << 20) | 0x400000000UL;
    const U64 tex0 = (buffer | dimensions) | mode;
    ImagePacket *image = reinterpret_cast<ImagePacket *>(h + 1);
    STexInfo *texture = &h->texture;
    texture->tex1 = 97;
    texture->addrTex1 = 20;
    texture->addrTex0 = 6;
    texture->mip1.d = 0;
    texture->mip2.d = 0;
    texture->tex0 = tex0;
    texture->addrMip1 = 52;
    texture->addrMip2 = 54;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* (PC: no tag: the texels' count is the transfer's size) */
    image->tag = ((textureQwords - 1) | 0x8000) | 0x800000000000000ULL;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    h->images[0].quadwordOffset = image - reinterpret_cast<ImagePacket *>(h);
    h->images[1].quadwordOffset = image + textureQwords - reinterpret_cast<ImagePacket *>(h);
#else
    h->images[0].image = image;
    h->images[1].image = image + textureQwords;
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    image->regs.d = 0;
#endif
    Header *tex = h;
 Byte*dst=(Byte*)(image+1),*src=dib.pixels;int count=dib.width*dib.height;

 switch(dib.bits){
 case 8:
  while (count--) *dst++=*src++;
  break;
 case 24:
  while (count--) {
   *dst++ = src[2];
   *dst++ = src[1];
   *dst++ = src[0];
   *dst++ = 128;
   src += 3;
  }
  break;
 case 32:
  while (count--) {
   *dst++ = src[2];
   *dst++ = src[1];
   *dst++ = src[0];
   *dst++ = src[3];
   src += 4;
  }
  break;
 }

 if(paletteQwords){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
  ImagePacket *pal = reinterpret_cast<ImagePacket *>(tex) + tex->images[1].quadwordOffset;
#else
  ImagePacket *pal = tex->images[1].image;
#endif
  SetTag(pal, paletteQwords - 1);
  int i;
  RGBA *p = dib.palette;
  for(i=0;i<256;i++,p++)
   if(p->a)break;
  if(i>=256){
   p = dib.palette;
   for(i=0;i<256;i++,p++)
    p->a=128;
  }
  Byte *output=(Byte *)(pal+1);
  p = dib.palette;
  for (int block = 0; block < 8; block++) {
   for (int j = 7; j >= 0; j--) {
    const RGBA *q = p++;
    output[0] = q->r;
    output[1] = q->g;
    output[2] = q->b;
    output[3] = q->a;
    output += 4;
   }
   output += 32;
   for (int j = 7; j >= 0; j--) {
    const RGBA *q = p++;
    output[0] = q->r;
    output[1] = q->g;
    output[2] = q->b;
    output[3] = q->a;
    output += 4;
   }
   output -= 64;
   for (int j = 7; j >= 0; j--) {
    const RGBA *q = p++;
    output[0] = q->r;
    output[1] = q->g;
    output[2] = q->b;
    output[3] = q->a;
    output += 4;
   }
   output += 32;
   for (int j = 7; j >= 0; j--) {
    const RGBA *q = p++;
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
