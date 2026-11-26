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
extern int KPutsLeftFadein(const char*,int);
#if DW2_REGION >= DW2_REGION_US
int g_set_font_mojiF(FontSlots *slots,const char *text,int x,int y,int width,int height,int size,int pitch,int center,int fade) {
#else
int g_set_font_mojiF(FontSlots *slots,const char *text,int x,int y,int width,int height,int center,int fade) {
#endif
    int index;
    int *handle,result;
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height);
#if DW2_REGION >= DW2_REGION_US
    KWindowMojiSize(size,pitch);
#else
    KWindowMojiSize(height);
#endif
    handle=&slots->handles[index];
    if(!fade)result=*handle=KPuts(text);
    else result=KPutsLeftFadein(text,fade);
    *handle=result;
    return index;
}
