#include "373_eeloadfile.h"

extern int _lf_bind(void); /* static in the original file */

int sceSifSetIopAddr(unsigned int iopaddr, void *val, unsigned int type)
{
    if (_lf_bind() < 0)
        return -0x10000;
    _senddata.iop.addr = iopaddr;
    _senddata.iop.type = type;
    if (type == 0)
        _senddata.iop.data.c = *(unsigned char *)val;
    else if (type == 1)
        _senddata.iop.data.s = *(unsigned short *)val;
    else if (type == 2)
        _senddata.iop.data.i = *(unsigned int *)val;
    else
        return -0x10002;
    if (sceSifCallRpc(&cd, 2, 0, &_senddata, 32, &_senddata, 16, 0, 0) < 0)
        return -0x10001;
    return 0;
}
