extern unsigned OFontSize[3];
struct Option63 {unsigned char pad[0x38db0];int kind,handle;};
extern struct Option63 *ocp;
extern void KPutsStbSet(int,int),KWindowPos(int,int),KWindowSize(int,int),KWindowMCol(int),KWindowFCol(int),KWindowSetCentering(int),KWindowMojiSize(int),KPutsPlconClear(int),KPutsStandard(void);
void OBGMTestKPutsEria(unsigned mode){switch(mode){case 0:KPutsStbSet(0,0);KWindowPos(372,164);KWindowSize(OFontSize[1]*11,OFontSize[1]);KWindowMCol(15);KWindowFCol(15);KWindowSetCentering(1);KWindowMojiSize(OFontSize[1]*264/312);break;case 1:KPutsStbSet(1,11);break;case 2:KPutsPlconClear(ocp->handle);ocp->kind=19;ocp->handle=256;break;}}
