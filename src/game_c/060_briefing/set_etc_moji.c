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

extern int KPutsLeftFadein(const char*,int);
#if DW2_REGION >= DW2_REGION_US
static inline int put_fade(FontSlots *slots,const char *text,int x,int y,int width,int height,int size,int pitch,int center,int fade) {
#else
static inline int put_fade(FontSlots *slots,const char *text,int x,int y,int width,int height,int center,int fade) {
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

extern void KPutsPlconClear(int),g_kWindowCol(int,int);
static inline void clear_font(FontSlots*s,int i){if((unsigned)i<50&&s->used[i]>0){KPutsPlconClear(s->handles[i]);s->used[i]=0;}}
#define BRI_FONT_OFS (16064 - BRI_SHIFT)
#define BRI_TYPE_OFS (0x6618 + BRI_MID)
#if DW2_REGION >= DW2_REGION_US
#define BRI_GAIYO_ROWS 8
#define BRI_GAIYO_W 480
#define BRI_GAIYO_H bf_gaiyo_xy[3]
#if DW2_REGION >= DW2_REGION_FR
#define BRI_GAIYO_SIZE 12,28, /* SLES_500.58/59: narrower glyphs for the longer French and German outlines */
#else
#define BRI_GAIYO_SIZE 16,28,
#endif
/* US: the arrow text goes through the g_set_font_moji body (16x28 glyph scaled from the height) */
static inline int put_moji(FontSlots *slots,const char *text,int x,int y,int width,int height,int center) {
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
#define BRI_OKURI_PUT put_moji
#if DW2_REGION == DW2_REGION_FR
#define BRI_OKURI_W 91
#elif DW2_REGION == DW2_REGION_DE
#define BRI_OKURI_W 78
#else
#define BRI_OKURI_W 52
#endif
#else
#define BRI_GAIYO_ROWS 10
#define BRI_GAIYO_W 504
#define BRI_GAIYO_H 24
#define BRI_GAIYO_SIZE
#define BRI_OKURI_PUT put_font
#define BRI_OKURI_W 48
#endif
struct Briefing{char pre[BRI_FONT_OFS + BRI_BASE];FontSlots font;char gap[BRI_TEXT_OFS-(BRI_FONT_OFS+400)];char text[BRI_TEXT_LEN];char gap2[BRI_TYPE_OFS-(BRI_TEXT_OFS+BRI_TEXT_LEN)];int type;char gap3[12];int selected;char gap4[16];int line,timer,row,ended,count,handle,arrow;char gap5[27192+BRI_TAIL-(BRI_TYPE_OFS+64)];int arrowx,arrowy;};
extern struct Briefing*brbuf;
struct MainData{char pre[16016];unsigned char leader,stage;char gap[6];int side;};extern struct MainData maindata;
extern char group_info[];extern int get_locus_id(void*);
extern char **bf_gaiyo[];extern short bf_gaiyo_xy[];extern char *bf_gaiyo_okuri[];
/* Original pooled strings occupy separate observed locations. */
static char eof_text[] __attribute__((section(".strings.eof_text")))="EOF";
#if DW2_REGION >= DW2_REGION_US
/* US: English names in .rodata; Sun Quan reads Sun Jian while the scenario flag is set */
static const char sonkenJr_str[]="Sun Quan";
static const char sonkenPp_str[]="Sun Jian";
extern unsigned char scenario_data[8][272];
#else
static char sonkenJr_str[] __attribute__((section(".strings.sonkenJr_str")))="\x91\xb7\x8c\xa0";
static char sonkenPp_str[] __attribute__((section(".strings.sonkenPp_str")))="\x91\xb7\x8c\x98";
#endif
extern void g_strcpy2(char*,const char*),g_strncpy2(char*,const char*,int);
extern int KPutsStrLen(const char*),g_strncmp2(const char*,const char*,int);
static inline int different(const char*a,const char*b){char c;do{if((c=*a)!=*b++)return 1;a++;}while(c);return 0;}
#if DW2_REGION >= DW2_REGION_US
static inline void sonken_copy(char*d,const char*s){int i,n;g_strcpy2(d,s);if(maindata.leader==15&&scenario_data[maindata.stage][maindata.side]==1){n=KPutsStrLen(d)-2;for(i=0;i<n;i++){if(!g_strncmp2(d+i,sonkenJr_str,8)){g_strncpy2(d+i,sonkenPp_str,8);i+=7;}}}}
#else
static inline void sonken_copy(char*d,const char*s){int i,n;g_strcpy2(d,s);if(maindata.leader==15&&maindata.side==0){n=(KPutsStrLen(d)-2)*2;for(i=0;i<n;i++){if(!g_strncmp2(d+i,sonkenJr_str,4)){g_strncpy2(d+i,sonkenPp_str,4);i+=3;}}}}
#endif
void set_etc_moji(void){int stage,id,i;
 if(brbuf->row<BRI_GAIYO_ROWS){
 g_kWindowCol(15,15);
 stage=maindata.stage+(maindata.stage>=5)+(maindata.stage>=7);
 i=get_locus_id(group_info);
 switch(maindata.stage){case 4:case 6:if(i==1)stage++;break;case 7:if(i==2)stage++;break;}
 if(brbuf->row<0){
 brbuf->line-=brbuf->line%BRI_GAIYO_ROWS;brbuf->count=0;brbuf->row=0;
 for(i=0;i<BRI_GAIYO_ROWS;i++){
 if(different(bf_gaiyo[stage][brbuf->line],eof_text)){
 sonken_copy(brbuf->text,bf_gaiyo[stage][brbuf->line]);
 put_font(&brbuf->font,brbuf->text,bf_gaiyo_xy[0],bf_gaiyo_xy[1]+brbuf->row*bf_gaiyo_xy[3],BRI_GAIYO_W,BRI_GAIYO_H,BRI_GAIYO_SIZE 0);
 brbuf->line++;brbuf->row++;brbuf->count=brbuf->row;
 }else{brbuf->count=brbuf->row;brbuf->row=BRI_GAIYO_ROWS;brbuf->ended=1;break;}
 }
 }else if(!brbuf->timer){
 if(different(bf_gaiyo[stage][brbuf->line],eof_text)){
 sonken_copy(brbuf->text,bf_gaiyo[stage][brbuf->line]);
 brbuf->timer=KPutsStrLen(brbuf->text)*5;
 put_fade(&brbuf->font,brbuf->text,bf_gaiyo_xy[0],bf_gaiyo_xy[1]+brbuf->row*bf_gaiyo_xy[3],BRI_GAIYO_W,BRI_GAIYO_H,BRI_GAIYO_SIZE 0,brbuf->timer);
 brbuf->line++;brbuf->row++;brbuf->count=brbuf->row;
 }else{brbuf->count=brbuf->row;brbuf->row=BRI_GAIYO_ROWS;brbuf->ended=1;}
 }else brbuf->timer--;
 if(!different(bf_gaiyo[stage][brbuf->line],eof_text))brbuf->ended=1;
 }
 id=brbuf->selected;
 if((brbuf->type==1?id+1:id)==1){
 if(brbuf->arrow>0){if(brbuf->handle<0)brbuf->handle=BRI_OKURI_PUT(&brbuf->font,bf_gaiyo_okuri[brbuf->arrow-1],brbuf->arrowx+24,brbuf->arrowy,BRI_OKURI_W,24,0);}
 else if(brbuf->handle>=0){clear_font(&brbuf->font,brbuf->handle);brbuf->handle=-1;}
 }
}
