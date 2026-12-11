#include "364_glue.h"

int kill(int pid, int sig)
{
    if (pid == 1)
        Exit(sig);
    return 0;
}
