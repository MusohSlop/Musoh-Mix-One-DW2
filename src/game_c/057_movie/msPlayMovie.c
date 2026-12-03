#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define MOVIE_COUNT 18                  /* EU: slti v0,s1,18; sMovieInfo is 144 bytes */
#define MOVIE_HEIGHT 512                /* EU: SetGraphicMode(640,512,0,0) */
#else
#define MOVIE_COUNT 17
#define MOVIE_HEIGHT 448
#endif
extern int iGetMonoral(void);
extern int iGetBgmVolume(void);
extern void koeiAdsSetVolume(int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the movie callbacks are function pointers (port/src/movie.c: abort_cb, frame_cb) */
extern int koeiPlayMovie(int,void *,int,int,void *,void *,int,int);
#else
extern int koeiPlayMovie(int,void *,int,int,int,int,int,int);
#endif
extern int gstatus[2024];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static inline int play_movie(void *path,int mode,int volume,void *a,void *b) {
#else
static inline int play_movie(void *path,int mode,int volume,int a,int b) {
#endif
    int result;
    koeiAdsSetVolume(1,iGetMonoral() ? volume|0x8000 : volume);
    result=koeiPlayMovie(0,path,mode,0,a,b,gstatus[1400],gstatus[1401]);
    volume=iGetBgmVolume();
    koeiAdsSetVolume(1,iGetMonoral() ? volume|0x8000 : volume);
    return result;
}

typedef struct {void *path;int mode;} MovieInfo;
extern MovieInfo sMovieInfo[MOVIE_COUNT];
extern void stop_main_callback(void),set_main_callback(void),wait_vsync(void),SetGraphicModeDefault(void);
extern void SetGraphicMode(int,int,int,int),SetDisplayPosition(int,int),kSndWrapBGMstop(void),kSndWrapFlush(int);
extern int msAbortCallback(void),msFrameCallback(void);
int msPlayMovie(int index) {
    int result;
    if(index>=MOVIE_COUNT)return -1;
    stop_main_callback();
    SetGraphicMode(640,MOVIE_HEIGHT,0,0);SetDisplayPosition(gstatus[1400],gstatus[1401]);
    kSndWrapBGMstop();kSndWrapFlush(1);
    /* FAKEMATCH: none: hardware register (timer 0 mode), unchanged from the legacy unit */
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: timer 0 is never read */
    *(volatile unsigned int *)0x10000010=131;
#endif
    do {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        result=play_movie(sMovieInfo[index].path,sMovieInfo[index].mode,16383,(void *)msAbortCallback,(void *)msFrameCallback);
#else
        result=play_movie(sMovieInfo[index].path,sMovieInfo[index].mode,16383,(int)msAbortCallback,(int)msFrameCallback);
#endif
    } while(result<0);
    SetGraphicModeDefault();SetDisplayPosition(gstatus[1400],gstatus[1401]);
    set_main_callback();wait_vsync();wait_vsync();
    return result;
}
