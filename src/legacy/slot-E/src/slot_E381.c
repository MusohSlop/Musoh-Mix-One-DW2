extern int stageNo, selectPlayer, fadeBgmFlag;
extern int msSeIdTable[3];
extern int InitSnd(int);
extern int kSndWrapSetMasterVolume(int);
extern int NowBgmVolumGet(void);
extern int NowSeVolumGet(void);
extern int kSndWrapBGMvolume(int);
extern int msSeSetVolume(int);
extern void kSndWrapFlush(int);
int InitSound(int stage, int player, int arg)
{
    int i;
    stageNo=stage;
    selectPlayer=player;
    fadeBgmFlag=0;
    for (i=2;i>=0;i--) msSeIdTable[i]=0;
    if (InitSnd(arg)>=0) {
    kSndWrapSetMasterVolume(16383);
    kSndWrapBGMvolume(NowBgmVolumGet());
    msSeSetVolume(NowSeVolumGet());
    kSndWrapFlush(1);
    }else return -1;
}
