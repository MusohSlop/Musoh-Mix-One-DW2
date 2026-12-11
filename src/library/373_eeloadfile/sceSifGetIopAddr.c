#include "373_eeloadfile.h"

extern int _lf_bind(void); /* static in the original file */

int sceSifGetIopAddr(unsigned int iopaddr, void *val, unsigned int type)
{
    if (_lf_bind() < 0)
        return -0x10000;
    if (type >= 3)
        return -0x10002;
    _senddata.iop.addr = iopaddr;
    _senddata.iop.type = type;
    if (sceSifCallRpc(&cd, 3, 0, &_senddata, 32, &_senddata, 32, 0, 0) < 0)
        return -0x10001;
    if (type == 0)
        *(unsigned char *)val = *(unsigned char *)&_senddata;
    else if (type == 1)
        *(unsigned short *)val = *(unsigned short *)&_senddata;
    else if (type == 2)
        *(unsigned int *)val = *(unsigned int *)&_senddata;
    else
        return -0x10002;
    return 0;
}
