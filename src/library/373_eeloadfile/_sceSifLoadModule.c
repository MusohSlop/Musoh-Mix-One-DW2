#include "373_eeloadfile.h"

extern int _lf_bind(void); /* static in the original file */
extern char *strncpy(char *, const char *, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);

int _sceSifLoadModule(const char *path, int arg_len, const char *args, int command)
{
    if (_lf_bind() < 0)
        return -0x10000;
    strncpy(_senddata.mod.path, path, 252);
    _senddata.mod.path[251] = 0;
    if (args) {
        if (arg_len > 252) {
            memcpy(_senddata.mod.args, args, 252);
            _senddata.mod.argsize = 252;
        } else {
            memcpy(_senddata.mod.args, args, arg_len);
            _senddata.mod.argsize = arg_len;
        }
    } else {
        _senddata.mod.args[0] = 0;
        _senddata.mod.argsize = 0;
    }
    if (sceSifCallRpc(&cd, command, 0, &_senddata, 512, &_senddata, 4, 0, 0) < 0)
        return -0x10001;
    return _senddata.mod.argsize;
}
