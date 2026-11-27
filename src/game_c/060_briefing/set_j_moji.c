#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
typedef struct {int handles[50],used[50];} FontSlots;
extern void KWindowSetCentering(int);
extern void KWindowPos(int,int);
extern void KWindowSize(int,int);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int size, int pitch);
#else
extern void KWindowMojiSize(int);
#endif
extern int KPuts(const char *);
static inline int reserve_font(FontSlots *slots) {
    int i,result=-1;
    for(i=0;i<50;++i)if(!slots->used[i]) {result=i;slots->used[i]=1;break;}
    return result;
}
static inline int set_font(FontSlots *slots,const char *text,const short *rect,int center) {
    int x=rect[0],y=rect[1],width=rect[2],height=rect[3];
#if DW2_REGION >= DW2_REGION_US
    int size=rect[6],pitch=rect[7];
#endif
    int index;
    int *handle;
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
    *handle=KPuts(text);
    return index;
}

extern void g_kWindowCol(int,int);
static __inline__ int set_font_col(FontSlots *slots,const char *text,const short *rect,int center) {
    g_kWindowCol(rect[4],rect[5]);
    return set_font(slots,text,rect,center);
}

typedef struct {char pad[16064 - BRI_SHIFT + BRI_BASE];FontSlots fonts;} Briefing;
extern Briefing *brbuf;
extern const char *bf_moji[4];
extern short bf_j_xy[15][BRI_XY_W];
extern void KWindowPutType(int);
void set_j_moji(void) {
    BRI_PUT_TYPE(2);
    set_font_col(&brbuf->fonts,bf_moji[0],bf_j_xy[0],0);
    set_font_col(&brbuf->fonts,bf_moji[1],bf_j_xy[1],0);
    set_font_col(&brbuf->fonts,bf_moji[2],bf_j_xy[2],0);
    set_font_col(&brbuf->fonts,bf_moji[3],bf_j_xy[3],0);
    BRI_PUT_TYPE(0);
}
