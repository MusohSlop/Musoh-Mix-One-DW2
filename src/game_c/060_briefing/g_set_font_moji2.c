#include "region.h"
typedef struct {int handles[50],used[50];} FontSlots;
extern void KWindowSetCentering(int);
extern void KWindowPos(int,int);
extern void KWindowSize(int,int);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int size,int pitch);
#else
extern void KWindowMojiSize(int);
#endif
extern int KPuts(const char *);
static inline int reserve_font(FontSlots *slots) {
    int i,result=-1;
    for(i=0;i<50;++i)if(!slots->used[i]) {result=i;slots->used[i]=1;break;}
    return result;
}
#if DW2_REGION >= DW2_REGION_US
/* US: 16x28 ASCII glyph, width scaled from the height */
int g_set_font_moji2(FontSlots *slots,const char *text,const short *rect,int center) {
    int x=rect[0],y=rect[1],width=rect[2],height=rect[3];
    int index;
    int *handle;
    int size=16*height/28;
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height);
    KWindowMojiSize(size,height);
    handle=&slots->handles[index];
    *handle=KPuts(text);
    return index;
}
#else
int g_set_font_moji2(FontSlots *slots,const char *text,const short *rect,int center) {
    int x=rect[0],y=rect[1],width=rect[2],height=rect[3];
    int index;
    int *handle;
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height);
    KWindowMojiSize(height);
    handle=&slots->handles[index];
    *handle=KPuts(text);
    return index;
}
#endif
