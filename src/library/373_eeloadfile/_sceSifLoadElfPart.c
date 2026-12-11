#include "373_eeloadfile.h"

extern int _lf_bind(void); /* static in the original file */
extern char *strncpy(char *, const char *, unsigned int);

int _sceSifLoadElfPart(const char *name, const char *secname, sceExecData *data, int command)
{
    if (_lf_bind() < 0)
        return -0x10000;
    strncpy(_senddata.elf.path, name, 252);
    _senddata.elf.path[251] = 0;
    strncpy(_senddata.elf.secname, secname, 252);
    _senddata.elf.secname[251] = 0;
    if (sceSifCallRpc(&cd, command, 0, &_senddata, 512, &_senddata, 16, 0, 0) < 0)
        return -0x10001;
    if (_senddata.elf.epc == 0)
        return -0x10003;
    data->epc = _senddata.elf.epc;
    data->gp = _senddata.elf.gp;
    return 0;
}
