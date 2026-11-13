#include "194_graphdev.h"

int sceGsSwapDBuffDc(sceGsDBuffDc *db, int id)
{
	int r;

	sceGsPutDispEnv(&db->disp[id & 1]);
	if (id & 1)
		r = sceGsPutDrawEnv(&db->giftag1);
	else
		r = sceGsPutDrawEnv(&db->giftag0);
	return r;
}
