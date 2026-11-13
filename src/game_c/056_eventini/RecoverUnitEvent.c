extern void ClearDispUnitAll(void);
extern void PopHorseInfo(void);
extern void ExitBriefingPlayer(void);

void RecoverUnitEvent(void)
{
    ClearDispUnitAll();
    PopHorseInfo();
    ExitBriefingPlayer();
}
