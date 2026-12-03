#define OC_REGION_ONLY
#include "047_option.h"
extern int g_iBgmVolume;
extern int g_fMonoral;
extern unsigned int gGameModeSet;
extern void msSetBgmFading(int, int);
extern void KPutsSeatClearFast(void);
extern void KPutsClear(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *sec_read(int, int);   /* as defined */
#else
extern int sec_read(unsigned char *);
#endif
extern unsigned char *iyncp;

int iGetBgmVolume(void) { return g_iBgmVolume; }
int iGetMonoral(void) { return g_fMonoral; }
int InpYNRet(void) { return *(int *)(iyncp + 0x110c); }
void scenario_game_over(void)
{
    gGameModeSet |= 0x40;
    msSetBgmFading(14, 0);
}
void scenario_game_clear(void)
{
    gGameModeSet |= 0x80;
    msSetBgmFading(16, 0);
}
void scenario_game_dead(void)
{
    gGameModeSet |= 0x20;
    msSetBgmFading(15, 0);
}
void end_situation(void)
{
    KPutsSeatClearFast();
    KPutsClear();
}
int Optionsec_read(unsigned char *p)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    return (int)sec_read((int)(p + OC_SECTOR), 0);   /* PC: as the port passed it: the address as the sector, no count (the EE left $a1 as it was) */
#else
    return sec_read(p + OC_SECTOR);
#endif
}

extern void msSeOnMenu(int, int);
extern void free(void *);
extern void Mc2ClearMcMsgNo(void);
extern void IncreaseSpecialPower(void *, int);
extern void change_player_service_point(int, void *);
extern unsigned char *ocp;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the context is the frame, an int (OptionScreenAdjustLoop; OCommandMsgOnOff's frame) */
extern void OCommandMsgOnOff(int, int, int, int, int);
#else
extern void OCommandMsgOnOff(void *, int, int, int, int);
#endif
void OSeMove(void) { msSeOnMenu(0, 0x70); }
void OSeMaru(void) { msSeOnMenu(3, 0x70); }
void OSeBatsu(void) { msSeOnMenu(4, 0x70); }
void InpYNExit(void) { free(iyncp); }
void OptionMCardKPutsClear(void) { Mc2ClearMcMsgNo(); }
void ItemResultSP_UP(int amount, void *actor)
{
    IncreaseSpecialPower(actor, amount);
}
void ItemResultSERVICE_UP(int amount, unsigned char *actor)
{
    if (!actor[0x17])
        change_player_service_point(amount, actor);
    else
        *(int *)(actor + 0x48) += amount;
}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void OptionScreenAdjustCommonPut(int context)
#else
void OptionScreenAdjustCommonPut(void *context)
#endif
{
    OCommandMsgOnOff(context, *(int *)(ocp+OC_OFS(0x38d7c)),
                    *(int *)(ocp+OC_OFS(0x38d84)), 1, 0);
}
