/* briefing.c: set_j_gun */
typedef struct {int handles[50],used[50];} FontSlots;
extern void KWindowSetCentering(int);
extern void KWindowPos(int,int);
extern void KWindowSize(int,int);
extern void KWindowMojiSize(int);
extern int KPuts(const char *);
static inline int reserve_font(FontSlots *slots) {
    int i,result=-1;
    for(i=0;i<50;++i)if(!slots->used[i]) {result=i;slots->used[i]=1;break;}
    return result;
}
static inline int set_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int center) {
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

extern void g_kWindowCol(int,int);
static __inline__ int set_font_col(FontSlots *slots,const char *text,const short *rect,int center) {
    g_kWindowCol(rect[4],rect[5]);
    return set_font(slots,text,rect[0],rect[1],rect[2],rect[3],center);
}

typedef unsigned char u8;
typedef struct MainData {
    u8 pad0[0x3e90];
    u8 character;               /* 0x3e90 */
    u8 stage;                   /* 0x3e91 */
    u8 pad3e92[6];
    int versus;                 /* 0x3e98 */
} MainData;
typedef struct BriefingBuf {
    u8 pad0[0x3ec0];
    FontSlots font;             /* 0x3ec0 */
} BriefingBuf;

extern BriefingBuf *brbuf;
extern MainData maindata;
extern const char *bf_guntaiC[][2];
extern short bf_j_xy[][6];
extern void KWindowPutType(int);

static __inline__ const char *army_name(int side) {
    int army, stage, chara;
    const char *name;
    stage = maindata.stage;
    chara = maindata.character;
    if (maindata.versus != 1)
        army = side;
    else
        army = side ^ 1;
    name = bf_guntaiC[stage][army];
    if (maindata.versus == 0 && stage < 7 && stage >= 4 && army == 0 && chara == 15)
        name = "\x91\xb7\x8c\x98\x1b" "F3\x8c" "R";
    return name;
}

void set_j_gun(int side) {
    int pos;

    KWindowPutType(2);
    pos = side == 0 ? 4 : 5;
    set_font_col(&brbuf->font, army_name(side), bf_j_xy[pos], 1);
    KWindowPutType(0);
}
