#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
extern char *brbuf;
extern void Bri_init(void),kSndWrapBGMplay(int,int),wait_vsync(void),ReadMainGameData(void),StartSectorReadList(void),StopSectorReadList(void),WaitSectorReadList(void),kSndWrapBGMvolume(int),kSndWrapBGMstop(void),kSndWrapFlush(int),g_exit_font_moji(void*,int),free(void*);
extern int NowBgmVolumGet(void),Bri_main(void);
int g_Briefing(void) {
    int result,volume;
    Bri_init();volume=NowBgmVolumGet();
    *(int*)(brbuf+27232)=volume;*(int*)(brbuf+27236)=volume/2;
    if(!*(int*)(brbuf+26136+BRI_MID)) {kSndWrapBGMplay(13,-1);wait_vsync();ReadMainGameData();StartSectorReadList();}
    else kSndWrapBGMvolume(volume/2);
    do {result=Bri_main();}while(!result);
    if(!*(int*)(brbuf+26136+BRI_MID)) {
        if(result==3)StopSectorReadList();else WaitSectorReadList();
        kSndWrapBGMstop();
    }else kSndWrapBGMvolume(*(int*)(brbuf+27232));
    kSndWrapFlush(1);
    if(!*(int*)(brbuf+26136+BRI_MID))g_exit_font_moji(brbuf+16064-BRI_SHIFT,1);
    else g_exit_font_moji(brbuf+16064-BRI_SHIFT,0);
    free(brbuf);brbuf=0;return result!=3;
}
