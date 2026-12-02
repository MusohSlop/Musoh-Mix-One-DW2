#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
extern void change_player_attack(int, void *);
extern void change_player_deffend(int, void *);
extern void change_player_hp(int, void *);
extern void SetPadCheckON(void);
extern void OptionLoop(void);
extern void Mc2InitWorkBuffer(void);
extern void Mc2ArgStartInit(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void MusouMCardKPutsEria(int,int,int,int,int,int,int,int,int,int);   /* as defined */
#define MusouMCardKPutsEria(a,b,c,d,e,f,g,h,i) (MusouMCardKPutsEria)(a,b,c,d,e,f,g,h,i,0)   /* the tenth as the port passed it */
#else
extern void MusouMCardKPutsEria(int,int,int,int,int,int,int,int,int);
#endif
extern int g_fBgmEnable;
extern int g_iBgmVolume;
extern struct { unsigned int flags; int unused; int loop; int volume; } gBgmReq;
extern struct { unsigned char prefix[0x12]; short arrows; unsigned char rest[0x1c]; } gPlayerData;

void ItemResultATK_UP(int amount, unsigned char *actor)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (MOD_ON(CPU_STATS)) return;   /* ENABLE CPU STATS (0x2874b4 ..): the item changes nobody's values */
#endif
    if (!actor[0x17]) change_player_attack(amount, actor);
    else {
        int value = actor[0x1e] + amount;
        if (value > 255) value = 255;
        actor[0x1e] = value;
    }
}
void ItemResultDEF_UP(int amount, unsigned char *actor)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (MOD_ON(CPU_STATS)) return;   /* ENABLE CPU STATS (0x2874b4 ..): the item changes nobody's values */
#endif
    if (!actor[0x17]) change_player_deffend(amount, actor);
    else {
        int value = actor[0x1f] + amount;
        if (value > 255) value = 255;
        actor[0x1f] = value;
    }
}
void ItemResultMAX_UP(int amount, unsigned char *actor)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (MOD_ON(CPU_STATS)) return;   /* ENABLE CPU STATS (0x2874b4 ..): the item changes nobody's values */
#endif
    if (!actor[0x17]) change_player_hp(amount, actor);
    else {
        int value = *(short *)(actor + 0x10) + amount;
        if (value > 400) value = 400;
        *(short *)(actor + 0x10) = value;
    }
}
void ItemResultGET_ARROW(int amount)
{
    int room = 99 - gPlayerData.arrows;
    if (amount < room) room = amount;
    gPlayerData.arrows += room;
}
int OptionMain(void)
{
    SetPadCheckON();
    OptionLoop();
    return 0;
}
void OptionMCardInit(void)
{
    Mc2InitWorkBuffer();
    Mc2ArgStartInit();
    MusouMCardKPutsEria(0,0,16,300,64,320,64,196,236);
}
int kSndWrapBGMstop(void)
{
    if (g_fBgmEnable) gBgmReq.flags = (gBgmReq.flags & ~0x35) | 2;
    return 0;
}
int kSndWrapBGMloop(int loop)
{
    if (g_fBgmEnable) {
        gBgmReq.loop = loop;
        gBgmReq.flags |= 4;
    }
    return 0;
}
int kSndWrapBGMlock(void)
{
    if (g_fBgmEnable) gBgmReq.flags = (gBgmReq.flags & ~0x20) | 0x10;
    return 0;
}
int kSndWrapBGMunlock(void)
{
    if (g_fBgmEnable) gBgmReq.flags = (gBgmReq.flags & ~0x10) | 0x20;
    return 0;
}
int kSndWrapBGMvolume(int volume)
{
    volume &= 0x7fff;
    g_iBgmVolume = volume;
    if (g_fBgmEnable) {
        gBgmReq.volume = volume;
        gBgmReq.flags |= 8;
    }
    return 0;
}
