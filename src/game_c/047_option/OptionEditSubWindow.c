#define OC_REGION_ONLY
#include "047_option.h"
struct Option49 {unsigned char prefix[OC_OFS(0x38dfc + OC_GROW)];int text[9];int seat;unsigned char gap[0x64];unsigned long long visible;unsigned char pad4[4];int selection;};
extern struct Option49 *ocp;
#if DW2_REGION >= DW2_REGION_EU
#define SW_Y 228   /* PAL screen */
#else
#define SW_Y 200
#endif
extern char *cote_msg[9];
extern void KPutsStandard(void),KWindowBCol(int),KWindowSize(int,int),KWindowPos(int,int),KWindowSetCentering(int),KWindowPutType(int),KWindowMojiSize(OC_MOJI_PARAMS),KPutsPlAlphaSet(int,int,int),KPutsPlconClear(int),KPutsSeatFlagChg(int,int);
extern int KPuts(char *),KPutsSeatXYWHT(int,int,int,int,int);
void OptionEditSubWindow(void) {
 int i;
 if(ocp->visible) {
  for(i=0;i<9;i++) {
   KPutsStandard();KWindowBCol(1);KWindowSize(84,12);KWindowPos(180,SW_Y+i*12);KWindowSetCentering(1);
#if DW2_REGION >= DW2_REGION_US
   KWindowMojiSize(14,12);
#else
   KWindowPutType(2);KWindowMojiSize(12);
#endif

   if(ocp->text[i]==OC_NO_TEXT) ocp->text[i]=KPuts(cote_msg[i]);
   KPutsPlAlphaSet(ocp->text[i],i!=ocp->selection,64);
  }
  if(ocp->seat==4) ocp->seat=KPutsSeatXYWHT(178,SW_Y,88,108,0);
 } else {
  for(i=0;i<9;i++) {KPutsPlconClear(ocp->text[i]);ocp->text[i]=OC_NO_TEXT;}
  KPutsSeatFlagChg(ocp->seat,0);ocp->seat=4;
 }
 KPutsStandard();
}
