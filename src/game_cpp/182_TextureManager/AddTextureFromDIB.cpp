typedef unsigned char Byte;typedef unsigned long long U64;
struct RGBA{Byte b,g,r,a;};
class CWinDib{public:int headerSize,width,height;short planes,bits;char headerRest[24];RGBA palette[256];Byte*pixels;int extra;CWinDib();~CWinDib();bool Read(const char*);};
class CTexture{public:struct SRegEnv{char data[112];SRegEnv();};int a,b,c,flags;SRegEnv env[2];CTexture(){a=0;c=0;b=0;flags=0;}~CTexture();};
struct Array{void*items[4096];int count,pad[2];void Add(void*p){items[count++]=p;}};struct Manager{Array textures,files;};
extern "C"{void*memalign(unsigned,unsigned);void Trace__FPCce(const char*,...);int Create__8CTexturePUI80b(CTexture*,void*,bool);}
struct Header{short zero,hasPalette,format,zero2,width,height,imageSize,paletteSize;U64 env[8];void*image,*palette;int pad[2];};
static inline void CopyPalette(Byte*&dst,RGBA*&src){for(int i=7;i>=0;i--){RGBA*p=src++;dst[0]=p->r;dst[1]=p->g;dst[2]=p->b;dst[3]=p->a;dst+=4;}}
static inline void SetEnv(U64*env,U64 tex0){env[0]=97;env[1]=20;env[2]=tex0;env[3]=6;env[4]=0;env[5]=52;env[6]=0;env[7]=54;}
static inline void SetSize(Header*h,int width,int height){h->width=width;h->height=height;}
static inline short TexBufWidth(int w){return w>64?w/64:1;}
extern "C" int AddTextureFromDIB__15CTextureManagerPCc(Manager*s,const char*name){
 CWinDib dib;if(!dib.Read(name))return 0;
 short tbw=TexBufWidth(dib.width);
 short tw=0;
 while(tw<11){if((dib.width>>tw)==2){tw++;break;}tw++;}if(tw>=11)return 0;
 short th=0;while(th<11){if((dib.height>>th)==2){th++;break;}th++;}if(th>=11)return 0;
 int paletteQwords=0,format=0;unsigned imageQwords;
 switch(dib.bits){case 8:paletteQwords=65;format=19;imageQwords=((unsigned)(dib.width*dib.height)>>4);break;case 24:case 32:imageQwords=((unsigned)(dib.width*dib.height)>>2);break;default:return 0;}
 short textureQwords=imageQwords+1;int total=6+textureQwords+paletteQwords;
 Header*h=(Header*)memalign(16,total*16);if(!h){Trace__FPCce("(CTexture::ReadFromDIB) Cannot allocate memory 0x%0x qword.\n",total);return 0;}
 U64 tex0=((U64)th<<30)|((U64)tw<<26)|((U64)tbw<<14)|0x4000000000000000ULL|((U64)format<<20)|0x400000000ULL;
 h->zero=0;h->hasPalette=paletteQwords!=0;h->format=format;h->zero2=0;SetSize(h,dib.width,dib.height);h->imageSize=textureQwords-1;h->paletteSize=paletteQwords-1;
 SetEnv(h->env,tex0);
 U64*image=(U64*)(h+1);h->image=image;h->palette=(Byte*)image+textureQwords*16;image[0]=((textureQwords-1)|0x8000)|0x800000000000000ULL;image[1]=0;
 Byte*dst=(Byte*)(image+2),*src=dib.pixels;int count=dib.width*dib.height;
 switch(dib.bits){case 8:for(int i=count-1;i!=-1;i--)*dst++=*src++;break;case 24:for(int i=count-1;i!=-1;i--){dst[0]=src[2];dst[1]=src[1];dst[2]=src[0];dst[3]=128;src+=3;dst+=4;}break;case 32:for(int i=count-1;i!=-1;i--){dst[0]=src[2];dst[1]=src[1];dst[2]=src[0];dst[3]=src[3];src+=4;dst+=4;}break;}
 if(paletteQwords){U64*pal=(U64*)h->palette;pal[0]=((paletteQwords-1)|0x8000)|0x800000000000000ULL;pal[1]=0;int i;RGBA*p=dib.palette;
  for(i=0;i<256;i++,p++)if(p->a)break;
  if(i>=256){p=dib.palette;for(i=255;i>=0;i--,p++)p->a=128;}
  dst=(Byte*)(pal+2);p=dib.palette;
  for(i=0;i<8;i++){{for(int j=7;j>=0;j--){RGBA*q=p++;dst[0]=q->r;dst[1]=q->g;dst[2]=q->b;dst[3]=q->a;dst+=4;}}dst+=32;{for(int j=7;j>=0;j--){RGBA*q=p++;dst[0]=q->r;dst[1]=q->g;dst[2]=q->b;dst[3]=q->a;dst+=4;}}dst-=64;{for(int j=7;j>=0;j--){RGBA*q=p++;dst[0]=q->r;dst[1]=q->g;dst[2]=q->b;dst[3]=q->a;dst+=4;}}dst+=32;{for(int j=7;j>=0;j--){RGBA*q=p++;dst[0]=q->r;dst[1]=q->g;dst[2]=q->b;dst[3]=q->a;dst+=4;}}}
 }
 s->files.Add(h);
 CTexture*t=new CTexture;if(!t)return 0;if(!Create__8CTexturePUI80b(t,h,false))return 0;s->textures.Add(t);return 1;
}
