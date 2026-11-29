#define OC_REGION_ONLY
#include "047_option.h"
struct Option49 {unsigned char prefix[OC_OFS(0x38dfc + OC_GROW)];int text[9];int seat;unsigned char gap[0x64];unsigned long long visible;unsigned char pad4[4];int selection;};
extern struct Option49 *ocp;
#if DW2_REGION == DW2_REGION_FR
#define SW_Y 228
#define SW_W 96     /* FR: wider rows, 12-dot glyph pitch */
#define SW_SEAT_W 100
#define SW_PITCH 12
#elif DW2_REGION == DW2_REGION_DE
#define SW_Y 260
#define SW_W 132
#define SW_SEAT_W 136
#define SW_PITCH 12
#elif DW2_REGION >= DW2_REGION_EU
#define SW_Y 228   /* PAL screen */
#else
#define SW_Y 200
#endif
#ifndef SW_W
#define SW_W 84
#define SW_SEAT_W 88
#define SW_PITCH 14
#endif
extern char *cote_msg[9];
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* The PC build's CONTROLLER page has rows of its own before DEFAULT and EXIT (port/include/pc_option_rows.h):
   the list stands below the page's long labels there too, further down by those rows. */
extern int PcOptionPageShift(int page);
enum { SW_Y_PS2 = SW_Y };
#undef SW_Y
#define SW_Y (SW_Y_PS2 + PcOptionPageShift(2))
#endif
extern void KPutsStandard(void),KWindowBCol(int),KWindowSize(int,int),KWindowPos(int,int),KWindowSetCentering(int),KWindowPutType(int),KWindowMojiSize(OC_MOJI_PARAMS),KPutsPlAlphaSet(int,int,int),KPutsPlconClear(int),KPutsSeatFlagChg(int,int);
extern int KPuts(char *),KPutsSeatXYWHT(int,int,int,int,int);
void OptionEditSubWindow(void) {
 int i;
 if(ocp->visible) {
  for(i=0;i<9;i++) {
   KPutsStandard();KWindowBCol(1);KWindowSize(SW_W,12);KWindowPos(180,SW_Y+i*12);KWindowSetCentering(1);
#if DW2_REGION >= DW2_REGION_US
   KWindowMojiSize(SW_PITCH,12);
#else
   KWindowPutType(2);KWindowMojiSize(12);
#endif

   if(ocp->text[i]==OC_NO_TEXT) ocp->text[i]=KPuts(cote_msg[i]);
   KPutsPlAlphaSet(ocp->text[i],i!=ocp->selection,64);
  }
  if(ocp->seat==4) ocp->seat=KPutsSeatXYWHT(178,SW_Y,SW_SEAT_W,108,0);
 } else {
  for(i=0;i<9;i++) {KPutsPlconClear(ocp->text[i]);ocp->text[i]=OC_NO_TEXT;}
  KPutsSeatFlagChg(ocp->seat,0);ocp->seat=4;
 }
 KPutsStandard();
}
