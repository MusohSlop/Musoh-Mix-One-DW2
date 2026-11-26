/* US-only (SLUS_200.79 0x29e578, 0x29e580): the Japanese build has no GetEventTable/SetEventTable. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
extern unsigned long long eventTable;

unsigned long long GetEventTable(void)
{
    return eventTable;
}

void SetEventTable(unsigned long long table)
{
    eventTable = table;
}
#endif
