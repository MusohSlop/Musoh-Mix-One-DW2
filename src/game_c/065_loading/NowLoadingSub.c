#include "region.h"
extern int loading_width[10],loading_x[10],loading_y[10],loading_size[10],loading_color[10];
extern void KPutsStandard(void);
extern void KWindowSize(int,int),KWindowPos(int,int),KWindowSetCentering(int),KWindowFCol(int);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int,int);   /* SLUS_200.79: (width, height); ASCII glyphs are 16x28 */
#define LOADING_MOJI_SIZE(size) KWindowMojiSize((size)*16/28,size)
#define LOADING_NO_TEXT 128
#else
extern void KWindowMojiSize(int);
#define LOADING_MOJI_SIZE(size) KWindowMojiSize(size)
#define LOADING_NO_TEXT 256
#endif
extern int KPuts(const char *);
extern void KPutsR2L(const char *,int);
extern void KPutsPlAnimeSet2(int,int,int,int,int,int,int,int,int);
int NowLoadingSub(const char *text,int type) {
    int handle=0;
    KPutsStandard();
    KWindowSize(loading_width[type],loading_size[type]);
    KWindowPos(loading_x[type],loading_y[type]);
    KWindowSetCentering(1);LOADING_MOJI_SIZE(loading_size[type]);KWindowFCol(loading_color[type]);
    switch(type) {
    case 8:KPutsR2L(text,LOADING_NO_TEXT);break;
    case 9:
        handle=KPuts(text);
        KPutsPlAnimeSet2(handle,13,240,0,150,225,0,0,0);
        break;
    default:handle=KPuts(text);break;
    }
    return handle;
}
