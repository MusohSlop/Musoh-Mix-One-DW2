#include "046_situmes.h"
extern void set_situation_minimap(int, SituPoint *);
extern void start_event(int, SituGroupInfo *, int);

void start_scienario_set(void)
{
    set_situation_minimap(0, 0);
    start_event(5, &group_info[0][0], 2);
}
