typedef unsigned U;typedef unsigned long long Q;
struct Header{short type,clut;char pad[44];unsigned short offsets[6];char pad2[20];U images[0];};struct TexInfo{char pad[32];short tbp[6];char pad2[4];short width[6];};struct Transfer{Q a,b,bitblt;char tail[56];};struct RegEnv{char pad[48];Q tex0,pad1,mip1,pad2,mip2;char pad3[8];U transfer,clut;char tail[8];};struct Texture{U header;char pad[8];int flags;RegEnv env[2];RegEnv*GetEnv(int i){return env+i;}};
extern "C"{U*WriteFrameBuffer__8CTexturePUiisss(Texture*,U*,int,short,short,short);TexInfo*GetTexInfo__8CTexture(Texture*);void FlushCache(int),sceGsSyncPath(int,int),sceDmaSend(void*,void*);void*sceDmaGetChan(int);}
#define Mip(a,b,c,d,e,f) ((Q)(a)|((Q)(b)<<14)|((Q)(c)<<20)|((Q)(d)<<34)|((Q)(e)<<40)|((Q)(f)<<54))
extern "C" U*WriteFrameBuffer__8CTexturePUiisss(Texture*s,U*p,int context,short base,short clut,short frame) {
 RegEnv *env=s->env+context;
 env->tex0=(env->tex0&~0x3fffULL)|(base&0x3fff);
 env->tex0=(env->tex0&0xfff8001fffffffffULL)|((Q)(clut&0x3fff)<<37);
 if(((Header*)s->header)->type) {
  TexInfo*t=GetTexInfo__8CTexture(s);
  env->mip1=Mip(t->tbp[0]+base,t->width[0],t->tbp[1]+base,t->width[1],t->tbp[2]+base,t->width[2]);
  env->mip2=Mip(t->tbp[3]+base,t->width[3],t->tbp[4]+base,t->width[4],t->tbp[5]+base,t->width[5]);
 }
 ((Transfer*)s->GetEnv(context)->transfer)->bitblt=(((Transfer*)s->GetEnv(context)->transfer)->bitblt&0xffffc000ffffffffULL)|((Q)(base&0x3fff)<<32);
 p[0]=0x40000005;p[1]=s->GetEnv(context)->transfer;p+=2;*p++=0;*p++=0x50000005;
 {
  U*image=(U*)((Header*)s->header)->images[0];
  p[1]=(U)image;p[0]=0x40000000|((image[0]&0x7fff)+1);p+=2;
  *p++=0;*p++=0x50000000|((image[0]&0x7fff)+1);
 }
 for(int i=0;i<((Header*)s->header)->type;i++) {
  Transfer *transfer=(Transfer*)s->GetEnv(context)->transfer+i+1;
  short address=base+((Header*)s->header)->offsets[i];
  transfer->bitblt=(transfer->bitblt&0xffffc000ffffffffULL)|((Q)(address&0x3fff)<<32);
  p[0]=0x40000005;p[1]=(U)((Transfer*)s->GetEnv(context)->transfer+i+1);p+=2;*p++=0;*p++=0x50000005;
  U*image=(U*)((Header*)s->header)->images[i+1];
  p[1]=(U)image;p[0]=0x40000000|((image[0]&0x7fff)+1);p+=2;
  *p++=0;*p++=0x50000000|((image[0]&0x7fff)+1);
 }
 if(((Header*)s->header)->clut) {
  Transfer *transfer=(Transfer*)s->env[context].clut+frame;
  transfer->bitblt=(transfer->bitblt&0xffffc000ffffffffULL)|((Q)(clut&0x3fff)<<32);
  p[0]=0x40000005;p[1]=(U)transfer;p+=2;*p++=0;*p++=0x50000005;
  U*image=(U*)((Header*)s->header)->images[(short)(((Header*)s->header)->type+1)+frame];
  p[1]=(U)image;p[0]=0x40000000|((image[0]&0x7fff)+1);p+=2;
  *p++=0;*p++=0x50000000|((image[0]&0x7fff)+1);
 }
 return p;
}
