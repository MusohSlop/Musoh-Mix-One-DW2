#include "364_glue.h"

int read(int fd, char *buf, int len)
{
    if (fd == 0) {
        if (!ttyinit) {
            if (!sceTtyInit())
                return -1;
            ttyinit = 1;
        }
        return sceTtyRead(buf, len);
    }
    return -1;
}
