struct FileHeader{unsigned short type;unsigned size;unsigned short reserved1,reserved2;unsigned offset;};
struct Dib{unsigned size;int width,height;short planes,depth;unsigned compression,imageSize;int xpixels,ypixels;unsigned colors,important;char palette[1024];char*pixels;int Width(){return width;}int Height(){return height;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {void*memcpy(void*,const void*,__SIZE_TYPE__);char*strcat(char*,const char*);char*strcpy(char*,const char*);void free(void*);void*memalign(unsigned,unsigned);int sceOpen(const char*,int),sceRead(int,void*,int),sceLseek(int,int,int),sceClose(int);void Trace__FPCce(const char*,...);}
#else
extern "C" {void*memcpy(void*,const void*,unsigned);char*strcat(char*,const char*);char*strcpy(char*,const char*);void free(void*);void*memalign(unsigned,unsigned);int sceOpen(const char*,int),sceRead(int,void*,int),sceLseek(int,int,int),sceClose(int);void Trace__FPCce(const char*,...);}
#endif
extern "C" int Write__2FUPCcPCvi(const char*,const void*,int);
static inline void PackHeader(char*out,const FileHeader&h){memcpy(out,&h.type,2);memcpy(out+2,&h.size,4);memcpy(out+6,&h.reserved1,2);memcpy(out+8,&h.reserved2,2);memcpy(out+10,&h.offset,4);}
extern "C" int Write__7CWinDibPCc(Dib*s,const char*name){FileHeader h;h.type=0x4d42;int size=s->Width()*s->Height()*3;h.size=size+54;h.offset=54;h.reserved1=0;h.reserved2=0;char*out=(char*)memalign(16,h.size);PackHeader(out,h);memcpy(out+14,s,40);memcpy(out+54,s->pixels,size);if(!Write__2FUPCcPCvi(name,out,h.size)){Trace__FPCce("(CWinDib::Write) Cannot write file %s.\n",name);free(out);return 0;}free(out);Trace__FPCce("(CWinDib::Write) Write bitmap file %s (%d, %d)\n",name,s->Width(),s->Height());return 1;}
