extern int iGetMonoral(void);
extern int iGetBgmVolume(void);
extern void koeiAdsSetVolume(int,int);
extern int koeiPlayMovie(int,void *,int,int,int,int,int,int);
extern int gstatus[2024];
int kSndWrapPlayMovie(void *path,int mode,int volume,int a,int b) {
    int result;
    koeiAdsSetVolume(1,iGetMonoral() ? volume|0x8000 : volume);
    result=koeiPlayMovie(0,path,mode,0,a,b,gstatus[1400],gstatus[1401]);
    volume=iGetBgmVolume();
    koeiAdsSetVolume(1,iGetMonoral() ? volume|0x8000 : volume);
    return result;
}
