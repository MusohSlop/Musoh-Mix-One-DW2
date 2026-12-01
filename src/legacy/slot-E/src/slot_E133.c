extern int iGetMonoral(void);
extern int iGetBgmVolume(void);
extern void koeiAdsSetVolume(int,int);
extern int koeiPlayMovie(int,void *,int,int,int,int,int,int);
extern int gstatus[2024];
static inline int play_movie(void *path,int mode,int volume,int a,int b) {
    int result;
    koeiAdsSetVolume(1,iGetMonoral() ? volume|0x8000 : volume);
    result=koeiPlayMovie(0,path,mode,0,a,b,gstatus[1400],gstatus[1401]);
    volume=iGetBgmVolume();
    koeiAdsSetVolume(1,iGetMonoral() ? volume|0x8000 : volume);
    return result;
}

typedef struct {void *path;int mode;} MovieInfo;
extern MovieInfo sMovieInfo[17];
extern void stop_main_callback(void),set_main_callback(void),wait_vsync(void),SetGraphicModeDefault(void);
extern void SetGraphicMode(int,int,int,int),SetDisplayPosition(int,int),kSndWrapBGMstop(void),kSndWrapFlush(int);
extern int msAbortCallback(void),msFrameCallback(void);
int msPlayMovie(int index) {
    int result;
    if(index>=17)return -1;
    stop_main_callback();
    SetGraphicMode(640,448,0,0);SetDisplayPosition(gstatus[1400],gstatus[1401]);
    kSndWrapBGMstop();kSndWrapFlush(1);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: timer 0 is never read */
    *(volatile unsigned int *)0x10000010=131;
#endif
    do {
        result=play_movie(sMovieInfo[index].path,sMovieInfo[index].mode,16383,(int)msAbortCallback,(int)msFrameCallback);
    } while(result<0);
    SetGraphicModeDefault();SetDisplayPosition(gstatus[1400],gstatus[1401]);
    set_main_callback();wait_vsync();wait_vsync();
    return result;
}
