#define OC_REGION_ONLY
#include "047_option.h"
extern unsigned OFontSize[3];
struct Option63 {unsigned char pad[OC_OFS(0x38db0)];int kind,handle;};
extern struct Option63 *ocp;
extern void KPutsStbSet(int,int),KWindowPos(int,int),KWindowSize(int,int),KWindowMCol(int),KWindowFCol(int),KWindowSetCentering(int),KWindowMojiSize(OC_MOJI_PARAMS),KPutsPlconClear(int),KPutsStandard(void);
#if DW2_REGION >= DW2_REGION_US
extern struct { int title[4]; int row[4]; } recordData63;
extern int recordColumn63[4][4];   /* US: its own object right after recordData63, loaded by its own lui/addiu */
#else
extern int recordData63[6];
#endif
#if DW2_REGION >= DW2_REGION_EU
#define OC_RECORD_ROW_GAP 6   /* EU: rows step by size + 6 (the window height stays size + 4) */
#else
#define OC_RECORD_ROW_GAP 4
#endif
#if DW2_REGION >= DW2_REGION_US
/* US: the records page is 10 rows x 4 columns; recordData63 holds title and row {x, y, size, pitch}
   and a column x table; KWindowMojiSize takes (size, pitch). */
void ORecordKPutsEria(int kind,unsigned index,int column){KPutsStandard();if(index>=40){KWindowSize(608-recordData63.title[0],recordData63.title[3]*2);KWindowPos(recordData63.title[0],recordData63.title[1]);KWindowSetCentering(1);KWindowMojiSize(recordData63.title[2],recordData63.title[3]);}else{KWindowSize(640,recordData63.row[3]+4);KWindowPos(recordData63.row[0]+recordColumn63[kind][column],recordData63.row[1]+index*(recordData63.row[3]+OC_RECORD_ROW_GAP));KWindowSetCentering(0);KWindowMojiSize(recordData63.row[2],recordData63.row[3]);}}
#else
void OBGMTestKPutsEria(int mode){switch(mode){case 0:KPutsStbSet(0,0);KWindowPos(372,164);KWindowSize(OFontSize[1]*11,OFontSize[1]);KWindowMCol(15);KWindowFCol(15);KWindowSetCentering(1);KWindowMojiSize(OFontSize[1]*264/312);break;case 1:KPutsStbSet(1,11);break;case 2:KPutsPlconClear(ocp->handle);ocp->handle=256;ocp->kind=19;break;}}
void ORecordKPutsEria(int kind,unsigned index){KPutsStandard();if(index>=10){KWindowSize(recordData63[2]*6,recordData63[2]);KWindowPos(recordData63[0],recordData63[1]);KWindowSetCentering(1);KWindowMojiSize(recordData63[2]);}else{KWindowSize(640,recordData63[5]+4);KWindowPos(recordData63[3]+(kind==2?32:0),recordData63[4]+index*(recordData63[5]+4));KWindowSetCentering(0);KWindowMojiSize(recordData63[5]);}}
#endif
