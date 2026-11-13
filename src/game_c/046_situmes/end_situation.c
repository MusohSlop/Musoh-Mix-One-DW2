#include "046_situmes.h"
extern void KPutsSeatClearFast(void);
extern void KPutsClear(void);

void end_situation(void)
{
    KPutsSeatClearFast();
    KPutsClear();
}
