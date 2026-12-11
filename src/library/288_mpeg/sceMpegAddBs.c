#include "288_mpeg.h"

int sceMpegAddBs(sceMpeg *mp, u_long128 *bs, int bs_size)
{
    bs_size = (bs_size + 19) / 16 * 16;
    _bsDatap = bs;
    _bsDataSize = bs_size;
    _sendDataToIPU(bs, bs_size);
}
