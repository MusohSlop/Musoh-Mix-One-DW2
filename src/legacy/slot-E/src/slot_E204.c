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

struct Briefing{char prefix[16064];FontSlots font;char gap[9672];int type,unknown,count,unknown2,open,unknown3,oldopen;char gap2[76];int selection_y,timer;char gap3[56];int selected[6],previous[6],menu_ids[32];};
extern struct Briefing*brbuf;extern const char**bf_menu[];extern void KPutsPlconClear(int),KWindowPutType(int),g_kWindowCol(int,int);
static inline void clear_font(FontSlots*slots,int index){if((unsigned)index<50&&slots->used[index]>0){KPutsPlconClear(slots->handles[index]);slots->used[index]=0;}}
static inline int interpolate(int t,int scale,int total){return t*scale/total;}
void set_menu_moji(void){int i,j,x;short y;if(brbuf->timer<0)brbuf->timer++;else if(brbuf->timer>0)brbuf->timer--;KWindowPutType(2);
for(i=0;i<brbuf->count;i++){y=i*32+66;j=interpolate(brbuf->timer,112,10);if(brbuf->selected[0]==i){x=528;if(brbuf->open==0){if(brbuf->timer<0)y+=interpolate(i,brbuf->timer*32,10);}else{y=brbuf->timer?(short)(interpolate(i,brbuf->timer*32,10)+66):66;}brbuf->selection_y=y-66;}else{if(brbuf->open==0){if(brbuf->timer)x=528-j;else x=528;}else{if(brbuf->timer)x=640-j;else x=640;}}
j=i*2;clear_font(&brbuf->font,brbuf->menu_ids[j]);clear_font(&brbuf->font,brbuf->menu_ids[j+1]);g_kWindowCol(8,8);brbuf->menu_ids[j]=put_font(&brbuf->font,bf_menu[brbuf->type][i],x,y,88,22,1);if(brbuf->selected[0]==i){g_kWindowCol(15,6);brbuf->menu_ids[j+1]=put_font(&brbuf->font,bf_menu[brbuf->type][i],x-2,y-2,88,22,1);}else{g_kWindowCol(15,15);brbuf->menu_ids[j+1]=put_font(&brbuf->font,bf_menu[brbuf->type][i],x,y,88,22,1);}}
KWindowPutType(0);brbuf->previous[brbuf->oldopen]=brbuf->selected[brbuf->oldopen];brbuf->oldopen=brbuf->open;}
