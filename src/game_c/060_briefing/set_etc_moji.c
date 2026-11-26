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
static inline int put_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int center) {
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

extern int KPutsLeftFadein(const char*,int);
static inline int put_fade(FontSlots *slots,const char *text,int x,int y,int width,int height,int center,int fade) {
    int index;
    int *handle,result;
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height);
    KWindowMojiSize(height);
    handle=&slots->handles[index];
    if(!fade)result=*handle=KPuts(text);
    else result=KPutsLeftFadein(text,fade);
    *handle=result;
    return index;
}

extern void KPutsPlconClear(int),g_kWindowCol(int,int);
static inline void clear_font(FontSlots*s,int i){if((unsigned)i<50&&s->used[i]>0){KPutsPlconClear(s->handles[i]);s->used[i]=0;}}
struct Briefing{char pre[16064];FontSlots font;char gap[25560-16464];char text[64];char gap2[26136-25624];int type;char gap3[12];int selected;char gap4[16];int line,timer,row,ended,count,handle,arrow;char gap5[27192-26200];int arrowx,arrowy;};
extern struct Briefing*brbuf;
struct MainData{char pre[16016];unsigned char leader,stage;char gap[6];int side;};extern struct MainData maindata;
extern char group_info[];extern int get_locus_id(void*);
extern char **bf_gaiyo[];extern short bf_gaiyo_xy[];extern char *bf_gaiyo_okuri[];
/* Original pooled strings occupy separate observed locations. */
static char eof_text[] __attribute__((section(".strings.eof_text")))="EOF";
static char sonkenJr_str[] __attribute__((section(".strings.sonkenJr_str")))="\x91\xb7\x8c\xa0";
static char sonkenPp_str[] __attribute__((section(".strings.sonkenPp_str")))="\x91\xb7\x8c\x98";
extern void g_strcpy2(char*,const char*),g_strncpy2(char*,const char*,int);
extern int KPutsStrLen(const char*),g_strncmp2(const char*,const char*,int);
static inline int different(const char*a,const char*b){char c;do{if((c=*a)!=*b++)return 1;a++;}while(c);return 0;}
static inline void sonken_copy(char*d,const char*s){int i,n;g_strcpy2(d,s);if(maindata.leader==15&&maindata.side==0){n=(KPutsStrLen(d)-2)*2;for(i=0;i<n;i++){if(!g_strncmp2(d+i,sonkenJr_str,4)){g_strncpy2(d+i,sonkenPp_str,4);i+=3;}}}}
void set_etc_moji(void){int stage,id,i;
 if(brbuf->row<10){
 g_kWindowCol(15,15);
 stage=maindata.stage+(maindata.stage>=5)+(maindata.stage>=7);
 i=get_locus_id(group_info);
 switch(maindata.stage){case 4:case 6:if(i==1)stage++;break;case 7:if(i==2)stage++;break;}
 if(brbuf->row<0){
 brbuf->line-=brbuf->line%10;brbuf->count=0;brbuf->row=0;
 for(i=0;i<10;i++){
 if(different(bf_gaiyo[stage][brbuf->line],eof_text)){
 sonken_copy(brbuf->text,bf_gaiyo[stage][brbuf->line]);
 put_font(&brbuf->font,brbuf->text,bf_gaiyo_xy[0],bf_gaiyo_xy[1]+brbuf->row*bf_gaiyo_xy[3],504,24,0);
 brbuf->line++;brbuf->row++;brbuf->count=brbuf->row;
 }else{brbuf->count=brbuf->row;brbuf->row=10;brbuf->ended=1;break;}
 }
 }else if(!brbuf->timer){
 if(different(bf_gaiyo[stage][brbuf->line],eof_text)){
 sonken_copy(brbuf->text,bf_gaiyo[stage][brbuf->line]);
 brbuf->timer=KPutsStrLen(brbuf->text)*5;
 put_fade(&brbuf->font,brbuf->text,bf_gaiyo_xy[0],bf_gaiyo_xy[1]+brbuf->row*bf_gaiyo_xy[3],504,24,0,brbuf->timer);
 brbuf->line++;brbuf->row++;brbuf->count=brbuf->row;
 }else{brbuf->count=brbuf->row;brbuf->row=10;brbuf->ended=1;}
 }else brbuf->timer--;
 if(!different(bf_gaiyo[stage][brbuf->line],eof_text))brbuf->ended=1;
 }
 id=brbuf->selected;
 if((brbuf->type==1?id+1:id)==1){
 if(brbuf->arrow>0){if(brbuf->handle<0)brbuf->handle=put_font(&brbuf->font,bf_gaiyo_okuri[brbuf->arrow-1],brbuf->arrowx+24,brbuf->arrowy,48,24,0);}
 else if(brbuf->handle>=0){clear_font(&brbuf->font,brbuf->handle);brbuf->handle=-1;}
 }
}
