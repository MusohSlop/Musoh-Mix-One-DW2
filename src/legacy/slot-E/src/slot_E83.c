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
int kSndWrapPlayMovie(void *path,int mode,int volume,void *a,void *b) {
#else
int kSndWrapPlayMovie(void *path,int mode,int volume,int a,int b) {
#endif
    int result;
    koeiAdsSetVolume(1,iGetMonoral() ? volume|0x8000 : volume);
    result=koeiPlayMovie(0,path,mode,0,a,b,gstatus[1400],gstatus[1401]);
    volume=iGetBgmVolume();
    koeiAdsSetVolume(1,iGetMonoral() ? volume|0x8000 : volume);
    return result;
}
