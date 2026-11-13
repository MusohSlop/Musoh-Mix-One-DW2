#include "215_libdma.h"

int sceDmaDebugMode = 0;

int sceDmaDebug(int mode)
{
	int old = sceDmaDebugMode;

	sceDmaDebugMode = mode;
	return old;
}
