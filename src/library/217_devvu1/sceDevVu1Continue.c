#include "217_devvu1.h"

int sceDevVu1Continue(void)
{
	int ret = 0;

	switch (sceDevVu1Sync()) {
	case 1:
	case 2:
	case 3:
		ret = 1;
		sceDevVu1Exec(sceDevVu1GetTpc());
		break;
	}
	return ret;
}
