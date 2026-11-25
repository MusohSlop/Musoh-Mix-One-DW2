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
struct Header {
 short additionalMipCount,clutCount;
 char pad[12];
 TexInfo textureInfo;
 ImagePacket *images[0];
};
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
    unsigned address = index * sizeof(T) + reinterpret_cast<unsigned>(records);
    return reinterpret_cast<T *>(address);
}

static inline U*Put(U*p,U a){*p++=a;return p;}
static inline U*Put2(U*p,U a){*p=a;return p+1;}
static inline void PutR(U*&p,U a){*p++=a;}
static inline void PairR(U*&p,U a,U b){p[0]=a;p[1]=b;p+=2;}
#define PUT(p,x) ({U*q_=p++;*q_=(x);})
static inline U*Pair3(U*p,U a,U b){U*q=p;p+=2;q[0]=a;q[1]=b;return p;}
#define PUT2(p,x) ({U*q_=p;p=q_+1;*q_=(x);})
static inline U*Put3(U*p,U a){U*q=p+1;*p=a;return q;}
struct Two{U a,b;};
static inline U*Pair(U*p,U a,U b){p[0]=a;p[1]=b;return p+2;}
static inline U*Pair2(U*p,U a,U b){*p++=a;*p++=b;return p;}
U *CTexture::WriteFrameBuffer(U*p,int context,short base,short clut,short frame) {
 ImagePacket *image;
 unsigned a=context*sizeof(RegEnv);
 a+=(unsigned)this;
 a+=16;
 RegEnv *regEnv=(RegEnv*)a;
 regEnv->tex0.fields.TBP0=base;
 regEnv->tex0.fields.CBP=clut;
 if(header->additionalMipCount) {
  const TexInfo *t=GetTexInfo();
  regEnv->mip1=Mip(t->mip.tbp[0]+base,t->mip.tbw[0],t->mip.tbp[1]+base,t->mip.tbw[1],t->mip.tbp[2]+base,t->mip.tbw[2]);
  regEnv->mip2=Mip(t->mip.tbp[3]+base,t->mip.tbw[3],t->mip.tbp[4]+base,t->mip.tbw[4],t->mip.tbp[5]+base,t->mip.tbw[5]);
 }
 env[context].transfer->bitblt.fields.DBP=base;
    p[0]=TransferRefTag;p[1]=(U)env[context].transfer;p+=2;
    p=Put(p,0);p=Put(p,TransferDirectCode);
  image=header->images[0];
    p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p[1]=(U)image;p+=2;
    p=Put2(p,0);p=Put2(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1));
    int i=0;
    if(i<header->additionalMipCount)
 do {
    Transfer *transfer=RecordAt(env[context].transfer, i)+1;short address=base+header->textureInfo.mip.tbp[i];transfer->bitblt.fields.DBP=address;
//@{
p=Pair3(p,TransferRefTag,(U)(RecordAt(env[context].transfer, i)+1)); ||| p[0]=TransferRefTag;p[1]=(U)(RecordAt(env[context].transfer, i)+1);p+=2; ||| p=Put2(p,TransferRefTag);p=Put2(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| p=Put(p,TransferRefTag);p=Put(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| *p++=TransferRefTag;*p++=(U)(RecordAt(env[context].transfer, i)+1); ||| PUT(p,TransferRefTag);*p++=(U)(RecordAt(env[context].transfer, i)+1); ||| PUT(p,TransferRefTag);PUT(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| *p++=TransferRefTag;PUT(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| *p=TransferRefTag;p++;*p=(U)(RecordAt(env[context].transfer, i)+1);p++; ||| PUT2(p,TransferRefTag);PUT2(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| PUT2(p,TransferRefTag);*p++=(U)(RecordAt(env[context].transfer, i)+1); ||| p=Put3(p,TransferRefTag);p=Put3(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| p=Put3(p,TransferRefTag);*p++=(U)(RecordAt(env[context].transfer, i)+1); ||| *p++=TransferRefTag;p=Put3(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| p=Put(p,TransferRefTag);*p++=(U)(RecordAt(env[context].transfer, i)+1); ||| *p++=TransferRefTag;p=Put(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| p=Put2(p,TransferRefTag);*p++=(U)(RecordAt(env[context].transfer, i)+1); ||| *p++=TransferRefTag;p=Put2(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| p=Put(p,TransferRefTag);p=Put2(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| p=Put2(p,TransferRefTag);p=Put(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| p[0]=TransferRefTag;p++;p[0]=(U)(RecordAt(env[context].transfer, i)+1);p++; ||| {U*q=p;p+=2;q[0]=TransferRefTag;q[1]=(U)(RecordAt(env[context].transfer, i)+1);} ||| {U*q=p;*q=TransferRefTag;*++q=(U)(RecordAt(env[context].transfer, i)+1);p=++q;} ||| {U*q=p;*q++=TransferRefTag;*q++=(U)(RecordAt(env[context].transfer, i)+1);p=q;} ||| {U*q=p;p[0]=TransferRefTag;p+=2;q[1]=(U)(RecordAt(env[context].transfer, i)+1);} ||| {U*q=p+1;*p=TransferRefTag;*q=(U)(RecordAt(env[context].transfer, i)+1);p=q+1;} ||| {U*q=p+1;*p++=TransferRefTag;*q=(U)(RecordAt(env[context].transfer, i)+1);p++;} ||| {U*q=p;*q=TransferRefTag;p=q+1;*p++=(U)(RecordAt(env[context].transfer, i)+1);} ||| {U*q=p;p+=2;*q=TransferRefTag;p[-1]=(U)(RecordAt(env[context].transfer, i)+1);} ||| {U*q=p+2;q[-2]=TransferRefTag;q[-1]=(U)(RecordAt(env[context].transfer, i)+1);p=q;} ||| p+=2;p[-2]=TransferRefTag;p[-1]=(U)(RecordAt(env[context].transfer, i)+1); ||| p++;p[-1]=TransferRefTag;p++;p[-1]=(U)(RecordAt(env[context].transfer, i)+1); ||| *p=TransferRefTag;p+=2;p[-1]=(U)(RecordAt(env[context].transfer, i)+1); ||| p[0]=TransferRefTag;{U*q=p+1;p=q+1;*q=(U)(RecordAt(env[context].transfer, i)+1);} ||| PutR(p,TransferRefTag);PutR(p,(U)(RecordAt(env[context].transfer, i)+1)); ||| PairR(p,TransferRefTag,(U)(RecordAt(env[context].transfer, i)+1)); ||| p=Pair(p,TransferRefTag,(U)(RecordAt(env[context].transfer, i)+1)); ||| p=Pair2(p,TransferRefTag,(U)(RecordAt(env[context].transfer, i)+1)); ||| p[0]=TransferRefTag;p+=1;p[0]=(U)(RecordAt(env[context].transfer, i)+1);p+=1; ||| {Two*q=(Two*)p;q->a=TransferRefTag;q->b=(U)(RecordAt(env[context].transfer, i)+1);p=(U*)(q+1);} ||| {Two*q=(Two*)p;p+=2;q->a=TransferRefTag;q->b=(U)(RecordAt(env[context].transfer, i)+1);} ||| ((Two*)p)->a=TransferRefTag;((Two*)p)->b=(U)(RecordAt(env[context].transfer, i)+1);p+=2;
//@}
//@{
p[0]=0;p[1]=TransferDirectCode;p+=2; ||| p=Pair3(p,0,TransferDirectCode); ||| p=Put2(p,0);p=Put2(p,TransferDirectCode); ||| p=Put(p,0);p=Put(p,TransferDirectCode); ||| *p++=0;*p++=TransferDirectCode; ||| PUT(p,0);*p++=TransferDirectCode; ||| PUT(p,0);PUT(p,TransferDirectCode); ||| *p++=0;PUT(p,TransferDirectCode); ||| *p=0;p++;*p=TransferDirectCode;p++; ||| PUT2(p,0);PUT2(p,TransferDirectCode); ||| PUT2(p,0);*p++=TransferDirectCode; ||| p=Put3(p,0);p=Put3(p,TransferDirectCode); ||| p=Put3(p,0);*p++=TransferDirectCode; ||| *p++=0;p=Put3(p,TransferDirectCode); ||| p=Put(p,0);*p++=TransferDirectCode; ||| *p++=0;p=Put(p,TransferDirectCode); ||| p=Put2(p,0);*p++=TransferDirectCode; ||| *p++=0;p=Put2(p,TransferDirectCode); ||| p=Put(p,0);p=Put2(p,TransferDirectCode); ||| p=Put2(p,0);p=Put(p,TransferDirectCode); ||| p[0]=0;p++;p[0]=TransferDirectCode;p++; ||| {U*q=p;p+=2;q[0]=0;q[1]=TransferDirectCode;} ||| {U*q=p;*q=0;*++q=TransferDirectCode;p=++q;} ||| {U*q=p;*q++=0;*q++=TransferDirectCode;p=q;} ||| {U*q=p;p[0]=0;p+=2;q[1]=TransferDirectCode;} ||| {U*q=p+1;*p=0;*q=TransferDirectCode;p=q+1;} ||| {U*q=p+1;*p++=0;*q=TransferDirectCode;p++;} ||| {U*q=p;*q=0;p=q+1;*p++=TransferDirectCode;} ||| {U*q=p;p+=2;*q=0;p[-1]=TransferDirectCode;} ||| {U*q=p+2;q[-2]=0;q[-1]=TransferDirectCode;p=q;} ||| p+=2;p[-2]=0;p[-1]=TransferDirectCode; ||| p++;p[-1]=0;p++;p[-1]=TransferDirectCode; ||| *p=0;p+=2;p[-1]=TransferDirectCode; ||| p[0]=0;{U*q=p+1;p=q+1;*q=TransferDirectCode;} ||| PutR(p,0);PutR(p,TransferDirectCode); ||| PairR(p,0,TransferDirectCode); ||| p=Pair(p,0,TransferDirectCode); ||| p=Pair2(p,0,TransferDirectCode); ||| p[0]=0;p+=1;p[0]=TransferDirectCode;p+=1; ||| {Two*q=(Two*)p;q->a=0;q->b=TransferDirectCode;p=(U*)(q+1);} ||| {Two*q=(Two*)p;p+=2;q->a=0;q->b=TransferDirectCode;} ||| ((Two*)p)->a=0;((Two*)p)->b=TransferDirectCode;p+=2;
//@}
//@{
image=header->images[i+1]; ||| image=header->images[1+i]; ||| {ImagePacket **im=header->images;image=im[i+1];} ||| image=header->images[(short)(i+1)]; ||| image=(&header->images[1])[i]; ||| image=*(header->images+i+1);
//@}
//@{
{U*q=p;p+=2;q[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);q[1]=(U)image;} ||| p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p[1]=(U)image;p+=2; ||| p=Pair3(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1),(U)image); ||| p=Put2(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));p=Put2(p,(U)image); ||| p=Put(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));p=Put(p,(U)image); ||| *p++=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);*p++=(U)image; ||| PUT(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));*p++=(U)image; ||| PUT(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));PUT(p,(U)image); ||| *p++=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);PUT(p,(U)image); ||| *p=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p++;*p=(U)image;p++; ||| PUT2(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));PUT2(p,(U)image); ||| PUT2(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));*p++=(U)image; ||| p=Put3(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));p=Put3(p,(U)image); ||| p=Put3(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));*p++=(U)image; ||| *p++=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p=Put3(p,(U)image); ||| p=Put(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));*p++=(U)image; ||| *p++=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p=Put(p,(U)image); ||| p=Put2(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));*p++=(U)image; ||| *p++=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p=Put2(p,(U)image); ||| p=Put(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));p=Put2(p,(U)image); ||| p=Put2(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));p=Put(p,(U)image); ||| p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p++;p[0]=(U)image;p++; ||| {U*q=p;*q=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);*++q=(U)image;p=++q;} ||| {U*q=p;*q++=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);*q++=(U)image;p=q;} ||| {U*q=p;p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p+=2;q[1]=(U)image;} ||| {U*q=p+1;*p=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);*q=(U)image;p=q+1;} ||| {U*q=p+1;*p++=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);*q=(U)image;p++;} ||| {U*q=p;*q=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p=q+1;*p++=(U)image;} ||| {U*q=p;p+=2;*q=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p[-1]=(U)image;} ||| {U*q=p+2;q[-2]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);q[-1]=(U)image;p=q;} ||| p+=2;p[-2]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p[-1]=(U)image; ||| p++;p[-1]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p++;p[-1]=(U)image; ||| *p=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p+=2;p[-1]=(U)image; ||| p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);{U*q=p+1;p=q+1;*q=(U)image;} ||| PutR(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1));PutR(p,(U)image); ||| PairR(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1),(U)image); ||| p=Pair(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1),(U)image); ||| p=Pair2(p,0x40000000|((image->gifTagLow&GifLoopCountMask)+1),(U)image); ||| p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p+=1;p[0]=(U)image;p+=1; ||| {Two*q=(Two*)p;q->a=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);q->b=(U)image;p=(U*)(q+1);} ||| {Two*q=(Two*)p;p+=2;q->a=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);q->b=(U)image;} ||| ((Two*)p)->a=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);((Two*)p)->b=(U)image;p+=2;
//@}
//@{
PUT(p,0);*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| p[0]=0;p[1]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p+=2; ||| p=Pair3(p,0,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Put2(p,0);p=Put2(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Put(p,0);p=Put(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| *p++=0;*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| PUT(p,0);PUT(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| *p++=0;PUT(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| *p=0;p++;*p=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p++; ||| PUT2(p,0);PUT2(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| PUT2(p,0);*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| p=Put3(p,0);p=Put3(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Put3(p,0);*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| *p++=0;p=Put3(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Put(p,0);*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| *p++=0;p=Put(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Put2(p,0);*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| *p++=0;p=Put2(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Put(p,0);p=Put2(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Put2(p,0);p=Put(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p[0]=0;p++;p[0]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p++; ||| {U*q=p;p+=2;q[0]=0;q[1]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);} ||| {U*q=p;*q=0;*++q=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p=++q;} ||| {U*q=p;*q++=0;*q++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p=q;} ||| {U*q=p;p[0]=0;p+=2;q[1]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);} ||| {U*q=p+1;*p=0;*q=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p=q+1;} ||| {U*q=p+1;*p++=0;*q=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p++;} ||| {U*q=p;*q=0;p=q+1;*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);} ||| {U*q=p;p+=2;*q=0;p[-1]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);} ||| {U*q=p+2;q[-2]=0;q[-1]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p=q;} ||| p+=2;p[-2]=0;p[-1]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| p++;p[-1]=0;p++;p[-1]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| *p=0;p+=2;p[-1]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1); ||| p[0]=0;{U*q=p+1;p=q+1;*q=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);} ||| PutR(p,0);PutR(p,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| PairR(p,0,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Pair(p,0,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p=Pair2(p,0,0x50000000|((image->gifTagLow&GifLoopCountMask)+1)); ||| p[0]=0;p+=1;p[0]=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p+=1; ||| {Two*q=(Two*)p;q->a=0;q->b=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p=(U*)(q+1);} ||| {Two*q=(Two*)p;p+=2;q->a=0;q->b=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);} ||| ((Two*)p)->a=0;((Two*)p)->b=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);p+=2;
//@}
//@{
i++; ||| ++i; ||| i+=1;
//@}
 } while(i<header->additionalMipCount);
 if(header->clutCount) {
  Transfer *transfer=(Transfer*)env[context].clut+frame;
  transfer->bitblt.fields.DBP=clut;
  p[0]=TransferRefTag;p[1]=(U)transfer;p+=2;*p++=0;*p++=TransferDirectCode;
  ImagePacket *image=header->images[(short)(header->additionalMipCount+1)+frame];
  p[0]=0x40000000|((image->gifTagLow&GifLoopCountMask)+1);p[1]=(U)image;p+=2;
  *p++=0;*p++=0x50000000|((image->gifTagLow&GifLoopCountMask)+1);
 }
 return p;
}
