extern void PushHorseInfo(void);
extern void ClearDispUnitAll(void);
extern void IntoBriefingPlayer(void);

void InitUnitEvent(void)
{
    PushHorseInfo();
    ClearDispUnitAll();
    IntoBriefingPlayer();
}
