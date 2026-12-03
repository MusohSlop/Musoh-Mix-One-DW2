/* briefing.c: g_make_moji_vifgt2 (SLES_500.57 only): a glyph row through OMakeMsgVifgt2 with its
   own cell width and height, the European counterpart of the US make_moji loop */
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
typedef unsigned long long u64;
extern u64 (*gulClutData)[4];
extern int g_strlen2(const char *);
extern void FlushCache(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int OMakeMsgVifgt2(int, void *, unsigned int,unsigned int,int,int,int);   /* as defined */
#define OMakeMsgVifgt2(c, p, w, h, f, x, y) (OMakeMsgVifgt2)((unsigned char)(c), p, w, h, f, x, y)   /* the callers pass a byte */
#else
extern void OMakeMsgVifgt2(unsigned char, void *, int, int, int, int, int);
#endif

void g_make_moji_vifgt2(u64 *packet, int font, int x, int y, int w, int h, const char *text, int count, u64 palette)
{
    int i, length;
    char ch;

    length = g_strlen2(text);
    for (i = 0; i < count; i++) {
        if (i < length) ch = *text++; else ch = 32;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
        OMakeMsgVifgt2(ch, packet, w, h, font, x, y);
        packet[5] = 860;
        packet[4] = (packet[4] & 0xfff8001fffffffffULL) | ((gulClutData[(int)palette][0] >> 6) << 37);
        x += w;
        packet += 18;
    }
}
#endif
