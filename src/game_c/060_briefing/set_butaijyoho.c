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
static inline int font_col(FontSlots *slots,const char *text,const short *rect,int center) {
    g_kWindowCol(rect[4],rect[5]);
    return set_font(slots,text,rect,center);
}

#define BRI_FONT_OFS (16064 - BRI_SHIFT)
struct Briefing{char pre[BRI_FONT_OFS + BRI_BASE];FontSlots font;char gap[BRI_TEXT_OFS-(BRI_FONT_OFS+400)];char text[BRI_TEXT_LEN];char gap2[27244+BRI_TAIL-(BRI_TEXT_OFS+BRI_TEXT_LEN)];int numbers[2];char gap3[8];int character;char gap4[12];int general;char gap5[20];int level,skill;};
extern struct Briefing*brbuf;
extern short bf_mj_xy[][BRI_XY_W];extern char *bf_bj_moji[],*chara_name[],*general_name[],*mem_lev_skill_name[];
extern unsigned char mem_lev_to[][3];extern char*general_char;
extern int g_kPutNum(FontSlots*,char*,const short*,int);
static inline void copy(char*d,const char*s){while((*d++=*s++));}
static inline void append(char*d,const char*s){while(*d)d++;while((*d++=*s++));}
static inline int num_col(FontSlots*f,char*t,const short*r,int n){g_kWindowCol(r[4],r[5]);return g_kPutNum(f,t,r,n);}
#if DW2_REGION >= DW2_REGION_US
static char space_str[] __attribute__((section(".strings.space_str")))=" ";
#if DW2_REGION == DW2_REGION_DE
/* SLES_500.59: the German titles Obergeneral and Untergeneral get neither the space nor the rank word.
 * differ() tests at the bottom and its one early return is the only jump out of the loop: loop.c moves that
 * block behind an earlier BARRIER, which needs the call site outside any do{}while(0) wrapper. */
static inline int differ(const char*t,const char*s){char c,e;do{e=*s;c=*t;if(c!=e)return 1;s++;t++;}while(c);return 0;}
#define BRI_GENERAL_IF(t) if(differ(t,"Obergeneral")&&differ(t,"Untergeneral"))
#define BRI_GENERAL_SEP(t) append(t,space_str)
#else
#define BRI_GENERAL_IF(t)
#define BRI_GENERAL_SEP(t) append(t,space_str)
#endif
#else
#define BRI_GENERAL_IF(t)
#define BRI_GENERAL_SEP(t) ((void)0)
#endif
void set_butaijyoho(void){int i=0,j=0;short*r;
 for(;i<9;i++){r=bf_mj_xy[i];
 if(i!=7&&i!=8)font_col(&brbuf->font,bf_bj_moji[i],r,0);
 else{copy(brbuf->text,bf_bj_moji[i]);num_col(&brbuf->font,brbuf->text,r,brbuf->numbers[j]);j++;}
 }
 font_col(&brbuf->font,chara_name[brbuf->character],bf_mj_xy[9],0);
 if(brbuf->general<46){copy(brbuf->text,general_name[brbuf->general]);BRI_GENERAL_IF(brbuf->text){BRI_GENERAL_SEP(brbuf->text);append(brbuf->text,general_char);}font_col(&brbuf->font,brbuf->text,bf_mj_xy[10],0);}
 font_col(&brbuf->font,chara_name[mem_lev_to[brbuf->level][0]],bf_mj_xy[11],0);
 font_col(&brbuf->font,mem_lev_skill_name[brbuf->skill],bf_mj_xy[12],0);
}
