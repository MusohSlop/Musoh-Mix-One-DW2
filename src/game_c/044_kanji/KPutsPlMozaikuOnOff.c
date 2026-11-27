#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define PLCON_N 128
#if DW2_REGION >= DW2_REGION_EU
#define KSPF_N  1024
#define KC_PREFIX 0x48e68
#else
#define KSPF_N  544
#define KC_PREFIX 0x27268
#endif
typedef struct { int present; int mosaic; int unknown[4]; } PlconEntry;
extern struct {
    unsigned char prefix[KC_PREFIX];
    PlconEntry plcon[PLCON_N];
    unsigned char gap[KSPF_N*32];
    unsigned int sspf[4];
    unsigned int kspf[KSPF_N];
} kc;
#else
#define PLCON_N 256
#define KSPF_N  256
typedef struct { int present; int mosaic; int unknown[2]; } PlconEntry;
extern struct {
    unsigned char prefix[0x12e80];
    PlconEntry plcon[256];
    unsigned char gap[0x1800];
    unsigned int sspf[4];
    unsigned int kspf[256];
} kc;
#endif
extern struct {
    unsigned char prefix[0x64];
    int bgm;
    int se;
    unsigned char rest[0x1f34];
} gstatus;
extern int Kajyuu(int,int,int,int);
extern void ChangeHP(void *,int);
extern void IncreaseSpecialPower(void *,int);
extern void player_guard_change_hp(int);

void KPutsPlMozaikuOnOff(unsigned int index,int enabled)
{
    if (index < PLCON_N && kc.plcon[index].present)
        kc.plcon[index].mosaic = enabled;
}
unsigned int KPutsSspfSpace(void)
{
    unsigned int i;
    for(i=0;i<4;i++) if(!kc.sspf[i]) return i;
    return 0;
}
unsigned int KPutsKspfSpace(void)
{
    unsigned int i;
    for(i=0;i<KSPF_N;i++) if(!kc.kspf[i]) return i;
    return 0;
}
unsigned int KPutsPlconSpace(void)
{
    unsigned int i;
    for(i=0;i<PLCON_N;i++) if(!kc.plcon[i].present) return i;
    return 0;
}
int NowBgmVolumGet(void)
{
    int level = gstatus.bgm & 15;
    return Kajyuu(8191,level,0,15-level);
}
int NowSeVolumGet(void)
{
    int level = gstatus.se & 15;
    return Kajyuu(16383,level,0,15-level);
}
void ItemResultHP_UP(int amount,unsigned char *actor)
{
    ChangeHP(actor,amount);
    if (!actor[0x17]) player_guard_change_hp(amount);
}
void ItemResultKADA(int unused,unsigned char *actor)
{
    ChangeHP(actor,*(short *)(actor+0x10));
    IncreaseSpecialPower(actor,*(short *)(actor+0x10));
    if (!actor[0x17]) player_guard_change_hp(400);
}
