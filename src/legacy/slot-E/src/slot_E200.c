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
extern int KPutsLeftFadein(const char*,int);
int g_set_font_mojiF(FontSlots *slots,const char *text,int x,int y,int width,int height,int center,int fade) {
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
