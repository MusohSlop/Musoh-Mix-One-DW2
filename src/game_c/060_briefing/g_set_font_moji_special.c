#include "region.h"
#if DW2_REGION >= DW2_REGION_US
typedef struct {int handles[50],used[50];} FontSlots;
extern void KWindowSetCentering(int);
extern void KWindowPos(int,int);
extern void KWindowSize(int,int);
extern void KWindowMojiSize(int size,int pitch);
extern int KPuts(const char *);
static inline int reserve_font(FontSlots *slots) {
    int i,result=-1;
    for(i=0;i<50;++i)if(!slots->used[i]) {result=i;slots->used[i]=1;break;}
    return result;
}
/* US: double-height window box; 16x28 glyph scaled from the height */
int g_set_font_moji_special(FontSlots *slots,const char *text,int x,int y,int width,int height,int center) {
    int index;
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height*2);
    KWindowMojiSize(16*height/28,height);
    slots->handles[index]=KPuts(text);
    return index;
}
#endif
