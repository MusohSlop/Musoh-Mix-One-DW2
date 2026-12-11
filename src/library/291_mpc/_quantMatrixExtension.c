#include "291_mpc.h"

void _quantMatrixExtension(void)
{
    if ((_load_intra_quantizer_matrix = _nextBit(1)) != 0) {
        _waitIpuIdle();
        _sendIpuCommand(0x50000000);
        _waitIpuIdle();
    }
    if ((_load_non_intra_quantizer_matrix = _nextBit(1)) != 0) {
        _waitIpuIdle();
        _sendIpuCommand(0x58000000);
        _waitIpuIdle();
    }
    if (_nextBit(1))
        _Error("load_chroma_intra_quantizer_matrix == 1");
    if (_nextBit(1))
        _Error("load_chroma_non_intra_quantizer_matrix == 1");
}
