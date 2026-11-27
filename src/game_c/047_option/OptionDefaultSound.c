#define OC_REGION_ONLY
#include "047_option.h"
extern unsigned char *ocp;
extern void OCommandMsgOnOff(int,int,int,int,int);
extern void OptionCsr1Put(int,int);
extern void OptionCsr23Put(int,int);
extern void OptionAdviceOnOff(int,int,int);
void OptionMCardCommonPut(int mode)
{
    OCommandMsgOnOff(mode,*(int *)(ocp+OC_OFS(0x38d7c)),*(int *)(ocp+OC_OFS(0x38d84)),1,!*(int *)(ocp+OC_OFS(0x38dc4)));
    OptionCsr1Put(mode,!*(int *)(ocp+OC_OFS(0x38dc4)));
    OptionCsr23Put(mode,!*(int *)(ocp+OC_OFS(0x38dc4)));
    OptionAdviceOnOff(mode,!*(int *)(ocp+OC_OFS(0x38dc4)),65535);
}
extern union {
    int words[253][8];
    struct { unsigned char prefix[0x60];int monoral,bgm,se; } sound;
} gstatus, gstatus_init;
extern void kSndWrapSetOutputMode(int);
extern int Kajyuu(int,int,int,int);
extern void kSndWrapBGMvolume(int);
extern void msSeSetVolume(int);
extern void kSndWrapBGMstop(void);
extern void OBGMTestPlayingKPuts(int);
extern void kSndWrapFlush(int);
void OptionDefaultSound(void)
{
    unsigned int i;
    for (i=0;i<8;i++) {
        int slot=*(int *)(ocp+OC_OFS(0x38d7c));
        gstatus.words[slot][i]=gstatus_init.words[slot][i];
    }
    kSndWrapSetOutputMode(gstatus.sound.monoral);
    kSndWrapBGMvolume(Kajyuu(8191,gstatus.sound.bgm&15,0,15-(gstatus.sound.bgm&15)));
    msSeSetVolume(Kajyuu(16383,gstatus.sound.se&15,0,15-(gstatus.sound.se&15)));
    kSndWrapBGMstop();
    OBGMTestPlayingKPuts(0);
    kSndWrapFlush(1);
}
