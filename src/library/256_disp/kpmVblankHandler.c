#include "256_disp.h"
#include "254_videodec.h"
#include "ee_macros.h"

extern void kpmDispSwitch(void *db, int page);

/* VBlank interrupt handler (registered with AddIntcHandler): ends with EI() as in the
   Sony ezmovie sample's vblankHandler. */
int kpmVblankHandler(int cause)
{
	if (iPlayMovIsCountVblank) {
		iPlayMovVblankCount++;
		if (iPlayMovIsSwitchWait && iPlayMovVblankCount >= 2) {
			if (iPlayMovVblankCount >= 3)
				iPlayMovFrameDropCount++;
			iPlayMovDisplayPage ^= 1;
			kpmDispSwitch(pPlayMovWork->dbuff, iPlayMovDisplayPage);
			iPlayMovVblankCount = 0;
			iPlayMovIsSwitchWait = 0;
		}
	}
	EE_EI();
	return 0;
}
