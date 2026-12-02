extern char *brbuf;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void Bri_init(int),kSndWrapBGMplay(int,int),wait_vsync(void),ReadMainGameData(void),StartSectorReadList(void),StopSectorReadList(void),WaitSectorReadList(void),kSndWrapBGMvolume(int),kSndWrapBGMstop(void),kSndWrapFlush(int),g_exit_font_moji(void*,int),free(void*);   /* as defined */
#else
extern void Bri_init(void),kSndWrapBGMplay(int,int),wait_vsync(void),ReadMainGameData(void),StartSectorReadList(void),StopSectorReadList(void),WaitSectorReadList(void),kSndWrapBGMvolume(int),kSndWrapBGMstop(void),kSndWrapFlush(int),g_exit_font_moji(void*,int),free(void*);
#endif
extern int NowBgmVolumGet(void),Bri_main(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
int g_Briefing(int mode) {
#else
int g_Briefing(void) {
#endif
    int result,volume;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    Bri_init(mode);   /* the mode its caller passed (the EE left it in $a0) */volume=NowBgmVolumGet();
#else
    Bri_init();volume=NowBgmVolumGet();
#endif
    *(int*)(brbuf+27232)=volume;*(int*)(brbuf+27236)=volume/2;
    if(!*(int*)(brbuf+26136)) {kSndWrapBGMplay(13,-1);wait_vsync();ReadMainGameData();StartSectorReadList();}
    else kSndWrapBGMvolume(volume/2);
    do {result=Bri_main();}while(!result);
    if(!*(int*)(brbuf+26136)) {
        if(result==3)StopSectorReadList();else WaitSectorReadList();
        kSndWrapBGMstop();
    }else kSndWrapBGMvolume(*(int*)(brbuf+27232));
    kSndWrapFlush(1);
    if(!*(int*)(brbuf+26136))g_exit_font_moji(brbuf+16064,1);
    else g_exit_font_moji(brbuf+16064,0);
    free(brbuf);brbuf=0;return result!=3;
}
