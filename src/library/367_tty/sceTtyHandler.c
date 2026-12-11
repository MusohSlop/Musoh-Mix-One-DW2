#include "367_tty.h"

void sceTtyHandler(int event, int param, TtyInfo *ti)
{
    TtyHdr *hdr;
    int i;

    switch (event) {
    case 1:
    case 2:
        if (param) {
            if ((unsigned int)(ti->rlen + param) > 320)
                kprintf("TTY: packet size larger than expect\n");
            param = sceDeci2ExRecv(ti->socket, &ti->rbuf[ti->rlen], param);
            if (param < 0)
                kprintf("TTY: receive error");
            ti->rlen += param;
        } else {
            hdr = (TtyHdr *)ti->rbuf;
            for (param = 12; param < hdr->deci2.len; param++) {
                *ti->queue->wp = ti->rbuf[param];
                QueuePeekWriteDone(ti->queue);
            }
            ti->rlen = 0;
        }
        break;
    case 3:
        i = sceDeci2ExSend(ti->socket, ti->wbuf, ti->wlen);
        if (i < 0) {
            kprintf("TTY: send err %d\n", i);
            ti->wflag = 0;
        } else {
            ti->wbuf += i;
            ti->wlen -= i;
        }
        break;
    case 4:
        if (ti->wlen)
            kprintf("TTY: err ti->wlen=%08x\n", ti->wlen);
        ti->wflag = 0;
        break;
    }
}
