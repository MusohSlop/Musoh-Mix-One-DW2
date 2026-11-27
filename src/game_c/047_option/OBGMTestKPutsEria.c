#define OC_REGION_ONLY
#include "047_option.h"
extern unsigned OFontSize[3];
struct Option63 {unsigned char pad[OC_OFS(0x38db0)];int kind,handle;};
extern struct Option63 *ocp;
extern void KPutsStbSet(int,int),KWindowPos(int,int),KWindowSize(int,int),KWindowMCol(int),KWindowFCol(int),KWindowSetCentering(int),KWindowMojiSize(OC_MOJI_PARAMS),KPutsPlconClear(int),KPutsStandard(void);
#if DW2_REGION >= DW2_REGION_US
/* US: fixed 320 x 20 window at x 272, no KPutsStbSet (case 1 is empty) */
void OBGMTestKPutsEria(unsigned mode){switch(mode){case 0:KWindowPos(272,OC_BGM_Y);KWindowSize(320,20);KWindowMCol(15);KWindowFCol(15);KWindowSetCentering(1);KWindowMojiSize(10,20);break;case 1:break;case 2:KPutsPlconClear(ocp->handle);ocp->kind=19;ocp->handle=OC_NO_TEXT;break;}}
#else
void OBGMTestKPutsEria(unsigned mode){switch(mode){case 0:KPutsStbSet(0,0);KWindowPos(372,164);KWindowSize(OFontSize[1]*11,OFontSize[1]);KWindowMCol(15);KWindowFCol(15);KWindowSetCentering(1);KWindowMojiSize(OFontSize[1]*264/312);break;case 1:KPutsStbSet(1,11);break;case 2:KPutsPlconClear(ocp->handle);ocp->kind=19;ocp->handle=256;break;}}
#endif
