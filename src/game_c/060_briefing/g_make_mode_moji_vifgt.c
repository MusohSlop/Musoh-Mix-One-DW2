#include "region.h"
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
#if DW2_REGION == DW2_REGION_DE
#define BRI_MODE_PITCH 16
#else
#define BRI_MODE_PITCH 20
#endif
#if DW2_REGION >= DW2_REGION_US
#define BRI_MODE_VS 7
#else
#define BRI_MODE_VS 6
#endif
typedef unsigned long long u64;
typedef struct {char header[32];u64 texture,registers;char rest[96];} FontPacket;
extern int OFontSize[3];extern u64 (*gulClutData)[4];
extern int g_strlen2(const char*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void FlushCache(int);extern int OMakeMsgVifgt(int,void*,unsigned int,int,int,int);   /* as defined */
#define OMakeMsgVifgt(c,p,s,f,x,y) (OMakeMsgVifgt)((unsigned char)(c),p,s,f,x,y)   /* the caller passes a byte */
#else
extern void FlushCache(int),OMakeMsgVifgt(unsigned char,void*,int,int,int,int);
#endif
#if DW2_REGION == DW2_REGION_DE
/* SLES_500.59: twelve 16x20 cells (German mode names are longer; 060_briefing.h BRI_MODE_GLYPHS) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int OMakeMsgVifgt2(int,void*,unsigned int,unsigned int,int,int,int);   /* as defined */
#define OMakeMsgVifgt2(c, p, w, h, f, x, y) (OMakeMsgVifgt2)((unsigned char)(c), p, w, h, f, x, y)   /* the callers pass a byte */
#else
extern void OMakeMsgVifgt2(unsigned char,void*,int,int,int,int,int);
#endif
#define BRI_MOJI(ch,packet,font,x,y) OMakeMsgVifgt2(ch,packet,16,20,font,x,y)
#define BRI_MOJI_PITCH(font) 16
#elif DW2_REGION >= DW2_REGION_EU
/* SLES_500.57: 20x20 cells through OMakeMsgVifgt2 (width, height, font, x, y) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int OMakeMsgVifgt2(int,void*,unsigned int,unsigned int,int,int,int);   /* as defined */
#define OMakeMsgVifgt2(c, p, w, h, f, x, y) (OMakeMsgVifgt2)((unsigned char)(c), p, w, h, f, x, y)   /* the callers pass a byte */
#else
extern void OMakeMsgVifgt2(unsigned char,void*,int,int,int,int,int);
#endif
#define BRI_MOJI(ch,packet,font,x,y) OMakeMsgVifgt2(ch,packet,20,20,font,x,y)
#define BRI_MOJI_PITCH(font) 20
#else
#define BRI_MOJI(ch,packet,font,x,y) OMakeMsgVifgt(ch,packet,OFontSize[font],font,x,y)
#define BRI_MOJI_PITCH(font) OFontSize[font]
#endif
static __inline__ void make_moji(u64 *packet,int font,int x,int y,const char *text,int count,u64 palette) {
    int i,length;char ch;
    length=g_strlen2(text);
    for(i=0;i<count;i++) {
        if(i<length)ch=*text++;else ch=32;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
        BRI_MOJI(ch,packet,font,x,y);
        packet[5]=860;
        packet[4]=(packet[4]&0xfff8001fffffffffULL)|((gulClutData[(int)palette][0]>>6)<<37);
        x+=BRI_MOJI_PITCH(font);packet+=18;
    }
}

typedef struct {char pad[16020];int game_mode;} MainData;
extern MainData maindata;
extern char *mode_moji[];
void g_make_mode_moji_vifgt(u64 *packet) {
    const char *text;
    int mode=maindata.game_mode==BRI_MODE_VS;
    int x=624-g_strlen2(mode_moji[mode])*BRI_MODE_PITCH;
    text=mode_moji[mode];
    make_moji(packet,1,x,20,text,BRI_MODE_GLYPHS,81);
}
