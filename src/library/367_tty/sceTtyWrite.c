/* Profile note: cc 2.9-ee-990721 (EE_DI unit), as 2.9-ee-991111a. */
#include "367_tty.h"
#include "ee_macros.h"

int sceTtyWrite(const char *buf, int len)
{
    TtyHdr *hdr;
    unsigned char *p;
    int i, n;

    i = 0;
    n = 0;
    if (tinfo.wflag)
        return -1;
    EE_DI();
    tinfo.wflag = 1;
    tinfo.wbuf = TTY_UNCACHED(wbuf);
    hdr = (TtyHdr *)tinfo.wbuf;
    p = (unsigned char *)(hdr + 1);
    while (len-- != 0) {
        if (*buf == '\n') {
            *p++ = '\r';
            if (++n >= 256)
                break;
        }
        *p++ = *buf++;
        n++;
        i++;
        if (n >= 256)
            break;
    }
    tinfo.wlen = n + sizeof(TtyHdr);
    hdr->deci2.len = tinfo.wlen;
    if (sceDeci2ReqSend(tinfo.socket, hdr->deci2.dst) < 0) {
        tinfo.wflag = 0;
        EE_EI();
        return -1;
    }
    while (tinfo.wflag)
        sceDeci2Poll(tinfo.socket);
    EE_EI();
    return i;
}
