#include "region.h"
/* EU (SLES_500.57): the movie list has one more entry ahead of these, so each index is one higher. */
#if DW2_REGION >= DW2_REGION_EU
#define ENDING_MOVIE(n) ((n) + 1)
#else
#define ENDING_MOVIE(n) (n)
#endif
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
    case 0:msPlayMovie(ENDING_MOVIE(14));break;
    case 1:msPlayMovie(ENDING_MOVIE(15));break;
    case 2:msPlayMovie(ENDING_MOVIE(16));break;
    }
    EnidingInit();msPlayMovie(ENDING_MOVIE(4));EnidingEnd();msPlayMovie(ENDING_MOVIE(5));
    change_gulbufdata(1);KoeiLogo();read_mainsprt();KPutsTexPalInit();
}
