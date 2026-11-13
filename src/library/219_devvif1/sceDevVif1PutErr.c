#include "219_devvif1.h"

/* The original leaves the ERR word in v0 at the return: it is returned (no caller in the
 * binary uses it). A void form ties the OR chain to a0 instead. */
u_int sceDevVif1PutErr(int interrupt, int miss1, int miss2)
{
	u_int err = interrupt | (miss1 << 1) | (miss2 << 2);
	VIF1_ERR = err;
	return err;
}
