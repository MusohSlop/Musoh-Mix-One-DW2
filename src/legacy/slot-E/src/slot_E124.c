extern unsigned char gstatus[8096];
extern void change_gulbufdata(int);
extern void KPutsTexPalInit(void);
extern void set_movie_abortfunc(void *);
extern void set_movie_appfunc(void *);
extern void wait_vsync(void);
extern void msPlayMovie(int);
extern void EnidingInit(void);
extern void EnidingEnd(void);
extern void KoeiLogo(void);
extern void read_mainsprt(void);
void ending_main(void) {
    unsigned char kingdom;
    change_gulbufdata(2);
    KPutsTexPalInit();
    set_movie_abortfunc(0);set_movie_appfunc(0);
    wait_vsync();wait_vsync();
    kingdom=gstatus[5618]%3;
    switch(kingdom) {
    case 0:msPlayMovie(14);break;
    case 1:msPlayMovie(15);break;
    case 2:msPlayMovie(16);break;
    }
    EnidingInit();msPlayMovie(4);EnidingEnd();msPlayMovie(5);
    change_gulbufdata(1);KoeiLogo();read_mainsprt();KPutsTexPalInit();
}
