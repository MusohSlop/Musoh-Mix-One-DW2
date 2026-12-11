#include "288_mpeg.h"

void sceMpegSetImageBuff(u_long128 *buff)
{
    _theSceMpeg->sys->imageBuff = buff;
}
