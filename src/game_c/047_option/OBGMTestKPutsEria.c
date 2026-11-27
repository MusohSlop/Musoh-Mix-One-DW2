#define OC_REGION_ONLY
#include "047_option.h"
extern unsigned OFontSize[3];
struct Option63 {unsigned char pad[OC_OFS(0x38db0)];int kind,handle;};
extern struct Option63 *ocp;
extern void KPutsStbSet(int,int),KWindowPos(int,int),KWindowSize(int,int),KWindowMCol(int),KWindowFCol(int),KWindowSetCentering(int),KWindowMojiSize(OC_MOJI_PARAMS),KPutsPlconClear(int),KPutsStandard(void);
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_FR
#define BGM_X 336   /* FR/DE: 256 x 40 window (two lines) */
#define BGM_Y 168
#define BGM_W 256
#define BGM_H 40
#else
#define BGM_X 272
#define BGM_Y OC_BGM_Y
#define BGM_W 320
#define BGM_H 20
#endif
/* US: fixed 320 x 20 window at x 272, no KPutsStbSet (case 1 is empty) */
void OBGMTestKPutsEria(unsigned mode){switch(mode){case 0:KWindowPos(BGM_X,BGM_Y);KWindowSize(BGM_W,BGM_H);KWindowMCol(15);KWindowFCol(15);KWindowSetCentering(1);KWindowMojiSize(10,20);break;case 1:break;case 2:KPutsPlconClear(ocp->handle);ocp->kind=19;ocp->handle=OC_NO_TEXT;break;}}
#else
void OBGMTestKPutsEria(unsigned mode){switch(mode){case 0:KPutsStbSet(0,0);KWindowPos(372,164);KWindowSize(OFontSize[1]*11,OFontSize[1]);KWindowMCol(15);KWindowFCol(15);KWindowSetCentering(1);KWindowMojiSize(OFontSize[1]*264/312);break;case 1:KPutsStbSet(1,11);break;case 2:KPutsPlconClear(ocp->handle);ocp->kind=19;ocp->handle=256;break;}}
#endif
