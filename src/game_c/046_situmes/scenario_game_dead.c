#include "046_situmes.h"
extern int gGameModeSet;
extern void msSetBgmFading(int, int);

void scenario_game_dead(void)
{
    gGameModeSet |= 0x20;
    msSetBgmFading(15, 0);
}
