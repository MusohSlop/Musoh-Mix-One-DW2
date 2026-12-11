#include "364_glue.h"

int write(int fd, const char *buf, int len)
{
    if (fd == 1 || fd == 2) {
        if (!ttyinit) {
            if (!sceTtyInit())
                return -1;
            ttyinit = 1;
        }
        return sceTtyWrite(buf, len);
    }
    return -1;
}
