#include "216_devvu0.h"

int sceDevVu0Continue(void)
{
	int ret = 0;

	switch (sceDevVu0Sync()) {
	case 1:
	case 2:
	case 3:
		ret = 1;
		sceDevVu0Exec(sceDevVu0GetTpc());
		break;
	}
	return ret;
}
