/* briefing.c: set_j_syo */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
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

typedef unsigned char u8;
typedef struct GroupDef { u8 pad0[10]; u8 chara; } GroupDef;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct GroupInfo { u8 pad0[76]; DW2_REL32(GroupDef) def; } GroupInfo;
#else
typedef struct GroupInfo { u8 pad0[76]; GroupDef *def; } GroupInfo;
#endif
typedef struct General { u8 pad0[0x258]; int group; u8 pad25c[0x290 - 0x25c]; } General;
typedef struct MainData { General general[2][12]; } MainData;
typedef struct BriefingBuf {
    u8 pad0[0x3ec0 - BRI_SHIFT + BRI_BASE];
    FontSlots font;             /* 0x3ec0 */
    u8 pad4050[0x66a8 + BRI_TAIL - (0x4050 - BRI_SHIFT)];
    int leader[2];              /* 0x66a8 */
} BriefingBuf;

extern BriefingBuf *brbuf;
extern MainData maindata;
extern GroupInfo group_info[2][255];
extern const char *chara_name[];
extern short bf_j_xy[][BRI_XY_W];
extern void KWindowPutType(int);

void set_j_syo(int side)
{
    BriefingBuf *buf;
    int group;
    const char *name;

    BRI_PUT_TYPE(2);
    buf = brbuf;
    group = (&maindata.general[0][0] + buf->leader[side] + side * 12)->group;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    name = chara_name[DW2_REL((&group_info[0][0] + group + side * 255)->def)->chara];
#else
    name = chara_name[(&group_info[0][0] + group + side * 255)->def->chara];
#endif
    set_font_col(&buf->font, name, bf_j_xy[6], 1);
    BRI_PUT_TYPE(0);
}
