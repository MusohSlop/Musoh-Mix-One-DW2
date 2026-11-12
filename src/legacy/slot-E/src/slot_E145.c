typedef unsigned long long u64;
typedef struct {char header[32];u64 texture,registers;char rest[96];} FontPacket;
extern int OFontSize[3];extern u64 (*gulClutData)[4];
extern int g_strlen2(const char*);
extern void FlushCache(int),OMakeMsgVifgt(unsigned char,void*,int,int,int,int);
void g_make_moji_vifgt(u64 *packet,int font,int x,int y,const char *text,int count,u64 palette) {
    int i,length;char ch;
    length=g_strlen2(text);
    for(i=0;i<count;i++) {
        if(i<length)ch=*text++;else ch=32;
        FlushCache(0);
        OMakeMsgVifgt(ch,packet,OFontSize[font],font,x,y);
        packet[5]=860;
        packet[4]=(packet[4]&0xfff8001fffffffffULL)|((gulClutData[(int)palette][0]>>6)<<37);
        x+=OFontSize[font];packet+=18;
    }
}
