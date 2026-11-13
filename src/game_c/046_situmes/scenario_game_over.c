#include "046_situmes.h"
extern int gGameModeSet;
extern void msSetBgmFading(int, int);

void scenario_game_over(void)
{
    gGameModeSet |= 0x40;
    msSetBgmFading(14, 0);
}
