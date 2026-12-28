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
#if DW2_REGION >= DW2_REGION_US
static inline int put_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int size,int pitch,int center) {
#else
static inline int put_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int center) {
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

#if DW2_REGION >= DW2_REGION_US
static inline int menu_glyph(int pitch){return 336/pitch;}
#define BRI_MENU_SIZE menu_glyph(28),22,
#define BRI_MENU_X 484
#if DW2_REGION == DW2_REGION_DE
#define BRI_MENU_W 132 /* SLES_500.59: wider German menu words */
#else
#define BRI_MENU_W 120
#endif
#define BRI_MENU_SLIDE 156
#else
#define BRI_MENU_SIZE
#define BRI_MENU_X 528
#define BRI_MENU_W 88
#define BRI_MENU_SLIDE 112
#endif
struct Briefing{char prefix[16064 - BRI_SHIFT + BRI_BASE];FontSlots font;char gap[0x6618+BRI_MID-(16064-BRI_SHIFT+400)];int type,unknown,count,unknown2,open,unknown3,oldopen;char gap2[76];int selection_y,timer;char gap3[56-BRI_MID+BRI_TAIL];int selected[6],previous[6],menu_ids[32];};
extern struct Briefing*brbuf;extern const char**bf_menu[];extern void KWindowPutType(int);extern void KPutsPlconClear(int),g_kWindowCol(int,int);
static inline void clear_font(FontSlots*slots,int index){if((unsigned)index<50&&slots->used[index]>0){KPutsPlconClear(slots->handles[index]);slots->used[index]=0;}}
static inline int interpolate(int t,int scale,int total){return t*scale/total;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "pc_battle_menu.h"

static void pause_clear(int *ids, int count) {
    int i;
    for (i = 0; i < count; ++i) {
        clear_font(&brbuf->font, ids[i]);
        ids[i] = -1;
    }
}

static void pause_line(int *ids, const char *label, int x, int y, int selected) {
    int width = BRI_MENU_W;
#if DW2_REGION >= DW2_REGION_US
    /* Centre the longest label on the original column. */
    x -= (144 - width) / 2;
    width = 144;
#endif
    g_kWindowCol(8, 8);
    ids[0] = put_font(&brbuf->font, label, x, y, width, 22, BRI_MENU_SIZE 1);
    if (selected) {
        brbuf->selection_y = y - 66;
        x -= 2;
        y -= 2;
    }
    g_kWindowCol(15, selected ? 6 : 15);
    ids[1] = put_font(&brbuf->font, label, x, y, width, 22, BRI_MENU_SIZE 1);
}

static void pause_prompt(void) {
    int *ids = brbuf->menu_ids;
    pause_clear(ids, brbuf->count * 2);
    pause_clear(dw2_pause_menu.exit_ids, 2);
    pause_line(ids,     PC_PAUSE_QUESTION, BRI_MENU_X,  66, 0);
    pause_line(ids + 2, PC_PAUSE_SECOND,   BRI_MENU_X,  92, 0);
    pause_line(ids + 4, PC_PAUSE_STAY,     BRI_MENU_X, 162, dw2_pause_menu.prompt == PC_PAUSE_CANCEL);
    pause_line(ids + 6, PC_PAUSE_LEAVE,    BRI_MENU_X, 194, dw2_pause_menu.prompt == PC_PAUSE_CONFIRM);
}

static void pause_exit_row(void) {
    int x, selected;
    pause_clear(dw2_pause_menu.exit_ids, 2);
    if (brbuf->open && !brbuf->timer) return;
    x = (brbuf->open ? 640 : BRI_MENU_X) - interpolate(brbuf->timer, BRI_MENU_SLIDE, 10);
    selected = !brbuf->open && brbuf->selected[0] == PC_PAUSE_EXIT_ROW;
    pause_line(dw2_pause_menu.exit_ids, PC_PAUSE_LABEL, x, 66 + 32 * PC_PAUSE_EXIT_ROW, selected);
}
#endif

void set_menu_moji(void){int i,j,x;short y;if(brbuf->timer<0)brbuf->timer++;else if(brbuf->timer>0)brbuf->timer--;BRI_PUT_TYPE(2);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
if (brbuf->type == 1 && dw2_pause_menu.prompt != PC_PAUSE_NORMAL) {
    pause_prompt();
    BRI_PUT_TYPE(0);
    return;
}
#endif
for(i=0;i<brbuf->count;i++){y=i*32+66;j=interpolate(brbuf->timer,BRI_MENU_SLIDE,10);if(brbuf->selected[0]==i){x=BRI_MENU_X;if(brbuf->open==0){if(brbuf->timer<0)y+=interpolate(i,brbuf->timer*32,10);}else{y=brbuf->timer?(short)(interpolate(i,brbuf->timer*32,10)+66):66;}brbuf->selection_y=y-66;}else{if(brbuf->open==0){if(brbuf->timer)x=BRI_MENU_X-j;else x=BRI_MENU_X;}else{if(brbuf->timer)x=640-j;else x=640;}}
j=i*2;clear_font(&brbuf->font,brbuf->menu_ids[j]);clear_font(&brbuf->font,brbuf->menu_ids[j+1]);g_kWindowCol(8,8);brbuf->menu_ids[j]=put_font(&brbuf->font,bf_menu[brbuf->type][i],x,y,BRI_MENU_W,22,BRI_MENU_SIZE 1);if(brbuf->selected[0]==i){g_kWindowCol(15,6);brbuf->menu_ids[j+1]=put_font(&brbuf->font,bf_menu[brbuf->type][i],x-2,y-2,BRI_MENU_W,22,BRI_MENU_SIZE 1);}else{g_kWindowCol(15,15);brbuf->menu_ids[j+1]=put_font(&brbuf->font,bf_menu[brbuf->type][i],x,y,BRI_MENU_W,22,BRI_MENU_SIZE 1);}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
if (brbuf->type == 1) pause_exit_row();
#endif
BRI_PUT_TYPE(0);brbuf->previous[brbuf->oldopen]=brbuf->selected[brbuf->oldopen];brbuf->oldopen=brbuf->open;}
