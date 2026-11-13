#include "215_libdma.h"

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env)
{
	*env = sceDmaCurrentEnv;
	return env;
}
