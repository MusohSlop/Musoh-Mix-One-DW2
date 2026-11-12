extern int loading_width[10],loading_x[10],loading_y[10],loading_size[10],loading_color[10];
extern void KPutsStandard(void);
extern void KWindowSize(int,int),KWindowPos(int,int),KWindowSetCentering(int),KWindowMojiSize(int),KWindowFCol(int);
extern int KPuts(const char *);
extern void KPutsR2L(const char *,int);
extern void KPutsPlAnimeSet2(int,int,int,int,int,int,int,int,int);
int NowLoadingSub(const char *text,int type) {
    int handle=0;
    KPutsStandard();
    KWindowSize(loading_width[type],loading_size[type]);
    KWindowPos(loading_x[type],loading_y[type]);
    KWindowSetCentering(1);KWindowMojiSize(loading_size[type]);KWindowFCol(loading_color[type]);
    switch(type) {
    case 8:KPutsR2L(text,256);break;
    case 9:
        handle=KPuts(text);
        KPutsPlAnimeSet2(handle,13,240,0,150,225,0,0,0);
        break;
    default:handle=KPuts(text);break;
    }
    return handle;
}
