#include "056_eventini.h"
extern void free(void *);

void release_event_motion(void)
{
    if (gEventMotion.buf)
        free(gEventMotion.buf);
}
