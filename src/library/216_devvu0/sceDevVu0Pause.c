#include "216_devvu0.h"
#include "ee_macros.h"

int sceDevVu0Pause(void)
{
	int ret = 0;
	u_int fbrst;

	switch (sceDevVu0Sync()) {
	case 0:
		ret = 1;
		break;
	case 1:
	case 2:
		break;
	case 3:
		ret = 1;
		break;
	case 4:
		EE_CFC2_VI(fbrst, 28);
		EE_CTC2_VI(fbrst | 0x1, 28);
		ret = 1;
		break;
	}
	return ret;
}
