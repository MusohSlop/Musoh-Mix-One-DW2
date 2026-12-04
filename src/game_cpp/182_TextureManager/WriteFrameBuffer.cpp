/* CTexture::WriteFrameBuffer: GS texture and transfer register fields retain
   their native 64-bit layouts; each image DMA reference reloads its qword count. */
typedef unsigned U;typedef unsigned long long Q;
struct GsBitbltbuf {
 Q SBP:14, :2, SBW:6, :2, SPSM:6, :2, DBP:14, :2, DBW:6, :2, DPSM:6, :2;
};
struct GsTex0 {
 Q TBP0:14, TBW:6, PSM:6, TW:4, TH:4, TCC:1, TFX:2, CBP:14, CPSM:4, CSM:1, CSA:5, CLD:3;
};
struct MipLevels {
 union {
  short tbp[6];
  unsigned short offsets[6];
 };
 char pad[4];
 short tbw[6];
 char tail[4];
};
struct TexInfo { char pad[32]; MipLevels mip; };
struct ImagePacket { U gifTagLow; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): an image word of the header stays 4 bytes and keeps the file's quadword offset from the header
   (Create does not relocate it; the readers add the header) */
struct HeaderImages {
 int quadwordOffset[0];
 ImagePacket *operator[](int i) const { return (ImagePacket *)((const char *)this - 0x50 + quadwordOffset[i] * 16); }
};
struct Header {
 short additionalMipCount,clutCount;
 char pad[12];
 TexInfo textureInfo;
 HeaderImages images;
};
typedef char dw2_header_images_at_0x50[__builtin_offsetof(Header, images) == 0x50 ? 1 : -1];
#else
struct Header {
 short additionalMipCount,clutCount;
 char pad[12];
 TexInfo textureInfo;
 ImagePacket *images[0];
};
#endif
struct Transfer {
 Q tag,regs;
 union { Q bits; GsBitbltbuf fields; } bitblt;
 Q addressBitblt,trxpos,addressTrxpos,trxreg,addressTrxreg,trxdir,addressTrxdir;
};
enum {
 GifLoopCountMask = 0x7fff,
 TransferQwc = sizeof(Transfer) / 16,
 TransferRefTag = 0x40000000 | TransferQwc,
 TransferDirectCode = 0x50000000 | TransferQwc
};
struct RegEnv {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));   /* PC: a GIF packet, qword-aligned in 64-bit */
#endif
 Q tag,regs,texflush,addressTexflush,tex1,addressTex1;
 union { Q bits; GsTex0 fields; } tex0;
 Q addressTex0,mip1,addressMip1,mip2,addressMip2;
 Transfer *transfer,*clut; char tail[8];
};
struct CTexture { /* Alias-set retype: the one-member union gives the header pointer alias set 0 so its reloads order after the U packet stores, as under -fno-strict-aliasing */ union { Header *header; }; char pad[8]; int flags; RegEnv env[2]; TexInfo *GetTexInfo(); U *WriteFrameBuffer(U*,int,short,short,short); };
#define Mip(a,b,c,d,e,f) ((Q)(a)|((Q)(b)<<14)|((Q)(c)<<20)|((Q)(d)<<34)|((Q)(e)<<40)|((Q)(f)<<54))

template <class T>
static inline T *RecordAt(T *records, unsigned index)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* (the address not made a number: 64-bit) */
    return reinterpret_cast<T *>(reinterpret_cast<char *>(records) + index * sizeof(T));
#else
    unsigned address = index * sizeof(T) + reinterpret_cast<unsigned>(records);
    return reinterpret_cast<T *>(address);
#endif
}

static inline U*Put(U*p,U a){*p++=a;return p;}
static inline U*Put2(U*p,U a){*p=a;return p+1;}
static inline void PutR(U*&p,U a){*p++=a;}
static inline void PairR(U*&p,U a,U b){p[0]=a;p[1]=b;p+=2;}
#define PUT(p,x) ({U*q_=p++;*q_=(x);})
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
/* (the PC build: each transfer this list makes names its texels for the texture table: port/src/texstore.c) */
static void dw2_list_load(Transfer *t, const ImagePacket *image)
{
 DW2_TEXTURE_SOURCE(t->trxreg, (const char *)image + 16);
}
#include "dw2_draw2d.h"
/* (the PC build: a transfer the list referenced, recorded into the opening's list (port/include/dw2_draw2d.h): its set-up
   (BITBLTBUF, TRXPOS, TRXREG, TRXDIR), then the image's texels after its tag's place, read when played: as many
   quadwords as the transfer's size and format take, which its tag counted on the PS2) */
static void dw2_xfer_late(const void *a)
{
 const Transfer *t = (const Transfer *)a;
 d2_tag(0, 0);
 d2_ads((const d2_u64 *)&t->bitblt, 4);
 d2_tag_end();
}
static unsigned dw2_image_qwc(const Transfer *t)
{
 unsigned w = (unsigned)(t->trxreg & 0xfff), h = (unsigned)(t->trxreg >> 32 & 0xfff);
 switch (t->bitblt.fields.DPSM) {
 case 0x00: case 0x30: return w * h >> 2;
 case 0x01: case 0x31: return w * h * 3 >> 4;
 case 0x02: case 0x0a: case 0x32: case 0x3a: return w * h >> 3;
 case 0x13: case 0x1b: return w * h >> 4;
 case 0x14: case 0x24: case 0x2c: return w * h >> 5;
 }
 return 0;
}
static void dw2_list_xfer(const Transfer *t, const ImagePacket *image)
{
 unsigned n = dw2_image_qwc(t);
 d2_ref(t, TransferQwc);
 d2_late(dw2_xfer_late, t);         /* (the set-up read when the list is played, as the DMA read it) */
 d2_ref(image, n + 1);
 d2_image((const char *)image + 16, n);
}
#endif
U *CTexture::WriteFrameBuffer(U*p,int context,short base,short clut,short frame) {
 ImagePacket *image;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* (an offset inside the object, not the object's address made a number: 64-bit) */
 RegEnv *regEnv=&env[context];     /* (this+16: env[0] on the PS2) */
#else
 unsigned a=context*sizeof(RegEnv);
 a+=(unsigned)this;
 a+=16;
 RegEnv *regEnv=(RegEnv*)a;
#endif
 regEnv->tex0.fields.TBP0=base;
 regEnv->tex0.fields.CBP=clut;
 if(header->additionalMipCount) {
  const TexInfo *t=GetTexInfo();
  regEnv->mip1=Mip(t->mip.tbp[0]+base,t->mip.tbw[0],t->mip.tbp[1]+base,t->mip.tbw[1],t->mip.tbp[2]+base,t->mip.tbw[2]);
  regEnv->mip2=Mip(t->mip.tbp[3]+base,t->mip.tbw[3],t->mip.tbp[4]+base,t->mip.tbw[4],t->mip.tbp[5]+base,t->mip.tbw[5]);
 }
 env[context].transfer->bitblt.fields.DBP=base;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: the transfers the list referenced recorded into the opening's list (dw2_list_xfer); the set-ups' places as
    below */
 d2_list_begin();
 dw2_list_xfer(env[context].transfer, header->images[0]);
 {
  int k;
  Q m=~((Q)0x3fff<<32);
  for (k = 0; k < header->additionalMipCount; k++) {
   Transfer *transfer=RecordAt(env[context].transfer, k)+1;short address=base+header->textureInfo.mip.tbp[k];{Q v=address;v&=0x3fff;transfer->bitblt.bits=(transfer->bitblt.bits&m)|(v<<32);}
   dw2_list_xfer(transfer, header->images[k + 1]);
  }
 }
 if(header->clutCount) {
  Transfer *transfer=(Transfer*)env[context].clut+frame;
  transfer->bitblt.fields.DBP=clut;
  dw2_list_xfer(transfer, header->images[(short)(header->additionalMipCount+1)+frame]);
 }
 d2_list_end(p);
#else
    p[0]=TransferRefTag;p[1]=(U)env[context].transfer;p+=2;
    p=Put(p,0);p=Put(p,TransferDirectCode);
  image=header->images[0];
    p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p[1]=(U)image;p+=2;
    p=Put2(p,0);p=Put2(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1));
    U*r;
 int i=0;
 if(i<header->additionalMipCount) {
 Q m=~((Q)0x3fff<<32);U ref=TransferRefTag;U dir=TransferDirectCode;
 r=p+6;
 do {
    Transfer *transfer=RecordAt(env[context].transfer, i)+1;short address=base+header->textureInfo.mip.tbp[i];{Q v=address;v&=0x3fff;transfer->bitblt.bits=(transfer->bitblt.bits&m)|(v<<32);}
    {U*q=p;*q=ref;*++q=(U)(RecordAt(env[context].transfer, i)+1);p=++q;}
    U*t=p+2;
    t[-2]=0;p++;r[-3]=dir;p++;
    image=header->images[i+1];
    {U*q=p;p+=2;q[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);q[1]=(U)image;}
    *r=0;p++;*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);r=t+10;
  i++;
 } while(i<header->additionalMipCount);
 }
 if(header->clutCount) {
  Transfer *transfer=(Transfer*)env[context].clut+frame;
  transfer->bitblt.fields.DBP=clut;
  p[0]=TransferRefTag;p[1]=(U)transfer;p+=2;*p++=0;*p++=TransferDirectCode;
  ImagePacket *image=header->images[(short)(header->additionalMipCount+1)+frame];
  p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p[1]=(U)image;p+=2;
  *p++=0;*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);
 }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 {
  int k;
  dw2_list_load(env[context].transfer, header->images[0]);
  for (k = 0; k < header->additionalMipCount; k++)
   dw2_list_load(RecordAt(env[context].transfer, k) + 1, header->images[k + 1]);
  if (header->clutCount)
   dw2_list_load((Transfer *)env[context].clut + frame, header->images[(short)(header->additionalMipCount + 1) + frame]);
 }
#endif
 return p;
}
