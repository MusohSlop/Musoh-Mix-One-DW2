#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
/* briefing.c: set_sh_moji (0x2a4bd8): win/loss conditions text, then the two general labels.
 * From legacy slot_D403 (prefix 1612 B exact); wave6/big2: volatile gScreenX/gScreenY/gResV_div
 * (route B, as set_jr_moji) and group address formed as (char *)group_info + (j*80 + i*20400). */
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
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
static inline int put_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int center) {
    int index;
    int *handle;
#if DW2_REGION >= DW2_REGION_US
    int size=16*height/28; /* US: 16x28 glyph scaled from the height (as set_etc_moji put_moji) */
#endif
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height);
#if DW2_REGION >= DW2_REGION_US
    KWindowMojiSize(size,height);
#else
    KWindowMojiSize(height);
#endif
    handle=&slots->handles[index];
    *handle=KPuts(text);
    return index;
}

extern int KPutsLeftFadein(const char*,int);
#if DW2_REGION >= DW2_REGION_US
static inline int put_font_fade(FontSlots *slots,const char *text,int x,int y,int width,int height,int size,int pitch,int center,int time){
 int index;int *handle,result;if(!*text)return -1;index=reserve_font(slots);if(index<0)return -1;
 KWindowSetCentering(center);KWindowPos(x,y);KWindowSize(width,height);KWindowMojiSize(size,pitch);handle=&slots->handles[index];
#else
static inline int put_font_fade(FontSlots *slots,const char *text,int x,int y,int width,int height,int center,int time){
 int index;int *handle,result;if(!*text)return -1;index=reserve_font(slots);if(index<0)return -1;
 KWindowSetCentering(center);KWindowPos(x,y);KWindowSize(width,height);KWindowMojiSize(height);handle=&slots->handles[index];
#endif
 if(!time)result=*handle=KPuts(text);else result=KPutsLeftFadein(text,time);*handle=result;return index;
}
extern void KPutsPlconClear(int);
static inline void clear_font(FontSlots*s,int n){if((unsigned)n<50&&s->used[n]>0){KPutsPlconClear(s->handles[n]);s->used[n]=0;}}
/* US: 0x3be0..0x6370 sit BRI_SHIFT lower, the text block starts at BRI_TEXT_OFS and type..labels sit BRI_MID higher */
struct Briefing{char prefix[16064-BRI_SHIFT+BRI_BASE];FontSlots font;char gap1[21008-16464];float position[1][4];char gap2[BRI_TEXT_OFS-(21024-BRI_SHIFT)];char text[26136+BRI_MID-BRI_TEXT_OFS];int type,pad1[2],variant,mode,pad2[12],line,timer,count,end,ids[2],labels[2];char gap3[27064-26236-BRI_MID+BRI_TAIL];int groups[1];};
extern struct Briefing*brbuf;
/* briefing.c .sdata literals: "EOF" (0x3bc2a0) and the initialisers of sonkenJr_str/sonkenPp_str (0x3bc350/0x3bc368),
   each in its own section so that the bindings can place it at its original address (precedent: 248_eecdvd sceCdStream). */
static const char eof_str385[] __attribute__((section(".sdata.eof"))) = "EOF";
#if DW2_REGION < DW2_REGION_US
static const char sonkenJr_str385[] __attribute__((section(".sdata.sonkenJr"))) = "\x91\xb7\x8c\xa0";
static const char sonkenPp_str385[] __attribute__((section(".sdata.sonkenPp"))) = "\x91\xb7\x8c\x98";
#endif
struct Main385{char pad[16016];unsigned char leader,stage,pad2[6];int mode;};extern struct Main385 maindata;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Def385{char pad[10];unsigned char character;};struct Group385{char pad[76];DW2_REL32(struct Def385) definition;};extern struct Group385 group_info[2][255];
#else
struct Def385{char pad[10];unsigned char character;};struct Group385{char pad[76];struct Def385*definition;};extern struct Group385 group_info[2][255];
#endif
extern const char *bf_shohai[16][5],*chara_name[];extern short bf_shohai_xy[][2];extern int GsWSMATRIX[16];extern volatile int gScreenX,gScreenY,gResV_div;
extern void sceVu0RotTransPers(int*,int*,float*,int),g_kWindowCol(int,int),KWindowPutType(int),KPutsPlconClear(int),g_strcpy2(char*,const char*),g_strncpy2(char*,const char*,int);
extern int KPutsStrLen(const char*),g_strncmp2(const char*,const char*,int);
static inline struct Group385* get_group385(int i,int j){return (struct Group385*)((char*)group_info+(j*80+i*20400));}
static inline void screen403(int*p,int x,int y){p[0]=(x>>4)-gScreenX;p[1]=((y>>4)-gScreenY)*gResV_div;}
static inline void project385(int*xy,float*p){sceVu0RotTransPers(xy,GsWSMATRIX,p,0);screen403(xy,xy[0],xy[1]);}
static inline int same385(const char*a,const char*b){char c;do{if((c=*a)!=*b++)return 1;a++;}while(c);return 0;}
#if DW2_REGION >= DW2_REGION_US
extern unsigned char scenario_data[8][272];
/* US: Sun Quan -> Sun Jian when the scenario flag for this mode is 1 */
static inline void replace385(char*text){
 if(maindata.leader==15&&scenario_data[maindata.stage][maindata.mode]==1){int i,n=KPutsStrLen(text)-2;for(i=0;i<n;i++){if(!g_strncmp2(text+i,"Sun Quan",8)){g_strncpy2(text+i,"Sun Jian",8);i+=7;}}}
}
#else
static inline void replace385(char*text){
 if(maindata.leader==15&&maindata.mode==0){int i,n=(KPutsStrLen(text)-2)*2;for(i=0;i<n;i++){if(!g_strncmp2(text+i,sonkenJr_str385,4)){g_strncpy2(text+i,sonkenPp_str385,4);i+=3;}}}
}
#endif
void set_sh_moji(void){int xy[4],variant,i,mode;
 if(brbuf->count<4){
  g_kWindowCol(15,15);variant=maindata.stage*2+brbuf->variant;
  if(brbuf->count<0){
   brbuf->line=0;brbuf->count=0;
   for(i=0;i<4;i++){
    if(!same385(bf_shohai[variant][brbuf->line],eof_str385))break;
    {char*text=brbuf->text;g_strcpy2(text,bf_shohai[variant][brbuf->line]);replace385(text);}
    put_font(&brbuf->font,brbuf->text,bf_shohai_xy[brbuf->line][0],bf_shohai_xy[brbuf->line][1],720,24,0);
    brbuf->line++;brbuf->count++;
   }
   brbuf->count=4;brbuf->end=1;
  }else if(brbuf->timer==0){
   if(same385(bf_shohai[variant][brbuf->line],eof_str385)){
    brbuf->timer=KPutsStrLen(bf_shohai[variant][brbuf->line])*5;
    {char*text=brbuf->text;g_strcpy2(text,bf_shohai[variant][brbuf->line]);replace385(text);}
    put_font_fade(&brbuf->font,brbuf->text,bf_shohai_xy[brbuf->line][0],bf_shohai_xy[brbuf->line][1],720,24,
#if DW2_REGION >= DW2_REGION_US
     13,24,
#endif
     0,brbuf->timer);
    brbuf->line++;brbuf->count++;
   }else{brbuf->count=4;brbuf->end=1;}
  }else brbuf->timer--;
  if(!same385(bf_shohai[variant][brbuf->line],eof_str385))brbuf->end=1;
 }
 BRI_PUT_TYPE(2);mode=brbuf->mode;
 if((brbuf->type==1?mode+1:mode)==2){for(i=0;i<2;i++){if(brbuf->labels[i]>=0){
  clear_font(&brbuf->font,brbuf->ids[i]);if(i==0)g_kWindowCol(15,5);else g_kWindowCol(15,4);
  project385(xy,brbuf->position[brbuf->labels[i]]);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  brbuf->ids[i]=put_font(&brbuf->font,chara_name[DW2_REL(get_group385(i,brbuf->groups[brbuf->labels[i]])->definition)->character],
#else
  brbuf->ids[i]=put_font(&brbuf->font,chara_name[get_group385(i,brbuf->groups[brbuf->labels[i]])->definition->character],
#endif
#if DW2_REGION >= DW2_REGION_US
  xy[0]-90,xy[1]-30,180,20,1);
#else
  xy[0]-30,xy[1]-30,60,20,1);
#endif

 }}}
 BRI_PUT_TYPE(0);
}
