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
static inline int set_font(FontSlots *slots,const char *text,const short *rect,int center) {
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

extern void g_kWindowCol(int,int);
static inline int g_set_font_moji3(FontSlots *slots,const char *text,const short *rect,int center) {
    g_kWindowCol(rect[4],rect[5]);
    return set_font(slots,text,rect,center);
}

struct Briefing {char pre[16064];FontSlots font;char gap[25560-16464];char text[64],number[64];char gap2[26136-25688];int type;char gap3[27160-26140];int timefont;};
extern struct Briefing *brbuf;
extern struct {char pre[15972];int time;} maindata;
extern const char *bf_jikan_moji[];
extern short bf_menu_VS_xy[],bf_jikan_xy[];
extern int KWindowPutType(int);
static inline void copy(char*d,const char*s){while((*d++=*s++));}
static inline void append(char*d,const char*s){while(*d)++d;while((*d++=*s++));}
static inline int clamp(int v,int lo,int hi){if(v>hi)v=hi;if(v<lo)v=lo;return v;}
static inline void clip(int*p,int lo,int hi){if(*p>hi)*p=hi;if(*p<lo)*p=lo;}
void set_seigenjikan(int mode){
 int remaining,n,h,t,pos;
 if(brbuf->type)remaining=360000-maindata.time;else remaining=360000;
 copy(brbuf->text,bf_jikan_moji[0]);
 n=remaining/3600;clip(&n,0,100);h=n/100;pos=0;
 if(h>0)brbuf->number[pos++]=h+'0';
 h=(n%100)/10;if(pos>0||h>0)brbuf->number[pos++]=h+'0';
 h=n%10;brbuf->number[pos]=h+'0';brbuf->number[pos+1]=0;
 append(brbuf->text,brbuf->number);
 if(!brbuf->type)append(brbuf->text,bf_jikan_moji[1]);
 else{
 append(brbuf->text,bf_jikan_moji[2]);
 n=(remaining/60)%60;h=n/10;brbuf->number[0]=h+'0';brbuf->number[1]=n%10+'0';brbuf->number[2]=0;
 append(brbuf->text,brbuf->number);append(brbuf->text,bf_jikan_moji[3]);
 n=remaining%60;h=n/10;brbuf->number[0]=h+'0';brbuf->number[1]=n%10+'0';brbuf->number[2]=0;
 append(brbuf->text,brbuf->number);
 }
 KWindowPutType(2);
 switch(mode){case 0:brbuf->timefont=g_set_font_moji3(&brbuf->font,brbuf->text,bf_menu_VS_xy+30,1);break;
 case 1:brbuf->timefont=g_set_font_moji3(&brbuf->font,brbuf->text,bf_jikan_xy,0);break;}
 KWindowPutType(0);
}
