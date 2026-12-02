#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
extern char *brbuf;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void Bri_init(int),kSndWrapBGMplay(int,int),wait_vsync(void),ReadMainGameData(void),StartSectorReadList(void),StopSectorReadList(void),WaitSectorReadList(void),kSndWrapBGMvolume(int),kSndWrapBGMstop(void),kSndWrapFlush(int),g_exit_font_moji(void*,int),free(void*);   /* as defined */
#else
extern void Bri_init(void),kSndWrapBGMplay(int,int),wait_vsync(void),ReadMainGameData(void),StartSectorReadList(void),StopSectorReadList(void),WaitSectorReadList(void),kSndWrapBGMvolume(int),kSndWrapBGMstop(void),kSndWrapFlush(int),g_exit_font_moji(void*,int),free(void*);
#endif
#if DW2_REGION >= DW2_REGION_EU
extern void g_kPutsLoopClear(void);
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
    *(int*)(brbuf+27232+BRI_TAIL+BRI_BASE)=volume;*(int*)(brbuf+27236+BRI_TAIL+BRI_BASE)=volume/2;
    if(!*(int*)(brbuf+26136+BRI_MID+BRI_BASE)) {kSndWrapBGMplay(13,-1);wait_vsync();ReadMainGameData();StartSectorReadList();}
    else kSndWrapBGMvolume(volume/2);
    do {result=Bri_main();}while(!result);
    if(!*(int*)(brbuf+26136+BRI_MID+BRI_BASE)) {
        if(result==3)StopSectorReadList();else WaitSectorReadList();
        kSndWrapBGMstop();
    }else kSndWrapBGMvolume(*(int*)(brbuf+27232+BRI_TAIL+BRI_BASE));
    kSndWrapFlush(1);
    if(!*(int*)(brbuf+26136+BRI_MID+BRI_BASE)){
#if DW2_REGION >= DW2_REGION_EU
        g_kPutsLoopClear();
#endif
        g_exit_font_moji(brbuf+16064-BRI_SHIFT+BRI_BASE,1);
    }
    else g_exit_font_moji(brbuf+16064-BRI_SHIFT+BRI_BASE,0);
    free(brbuf);brbuf=0;return result!=3;
}
