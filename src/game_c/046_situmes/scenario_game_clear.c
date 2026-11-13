#include "046_situmes.h"
extern int gGameModeSet;
extern void msSetBgmFading(int, int);

void scenario_game_clear(void)
{
    gGameModeSet |= 0x80;
    msSetBgmFading(16, 0);
}
