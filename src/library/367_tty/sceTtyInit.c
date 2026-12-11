#include "367_tty.h"

int sceTtyInit(void)
{
    TtyHdr *hdr;

    FlushCache(0);
    tinfo.socket = sceDeci2Open(0x210, &tinfo, sceTtyHandler);
    if (tinfo.socket < 0)
        return 0;
    tinfo.wflag = 0;
    tinfo.wlen = 0;
    tinfo.rlen = 0;
    tinfo.rbuf = TTY_UNCACHED(rbuf);
    tinfo.wbuf = TTY_UNCACHED(wbuf);
    hdr = (TtyHdr *)tinfo.wbuf;
    hdr->deci2.proto = 0x210;
    hdr->deci2.src = 'E';
    hdr->deci2.dst = 'H';
    hdr->deci2.rsvd = 0;
    hdr->ttyp = 0;
    tinfo.queue = QueueInit(256);
    return 1;
}
