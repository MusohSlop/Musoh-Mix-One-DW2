/* Draft from legacy slot_E311.c. The empty button cases are needed: they set the shape of the case tree
   (0x400 becomes the root and survives as beq/sltiu<1025, as in the original). */
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define IYN_NO_TEXT 128   /* US: "no text window" KPuts handle */
#else
#define IYN_NO_TEXT 256
#endif
typedef unsigned long long u64;
extern volatile u64 pad_tr,pad_rp;
extern u64 opad[14];
extern struct {char pad[0x1100];int state,type,selection,result,pending,timer;char gap[0x100];int first,second,other;} *iyncp;
extern void msSeOnMenu(int,int),KPutsPlconClear(int);
static __inline__ void Finish(void)
{
 KPutsPlconClear(iyncp->first);KPutsPlconClear(iyncp->second);
 iyncp->timer=0;iyncp->first=IYN_NO_TEXT;iyncp->second=IYN_NO_TEXT;iyncp->other=0;iyncp->state=3;
}
void InpYNInput(void)
{
 unsigned int i;
 if(iyncp->state!=2)return;
 for(i=0;i<14;i++) {
  switch(pad_tr&opad[i]) {
   case 0x1:case 0x8:case 0x100:case 0x200:case 0x400:case 0x800:case 0x1000:break;
#if DW2_REGION >= DW2_REGION_US
   /* US: circle (0x2000) cancels, cross (0x4000) confirms; square (0x8000) is an empty case (it keeps 0x2000 as the root of the upper half) */
   case 0x8000:break;
   case 0x2000:
    if(iyncp->type==0){msSeOnMenu(4,112);iyncp->result=2;Finish();}break;
   case 0x4000:
#else
   case 0x4000:
    if(iyncp->type==0){msSeOnMenu(4,112);iyncp->result=2;Finish();}break;
   case 0x2000:case 0x8000:
#endif
    if(iyncp->type==0){iyncp->result=1;msSeOnMenu(3,112);}
    else{iyncp->result=iyncp->selection;if(iyncp->result==1)msSeOnMenu(3,112);else msSeOnMenu(4,112);}
    Finish();break;
  }
  switch(pad_rp&opad[i]) {
   case 0x10:case 0x40:break;
   case 0x80:
    if(iyncp->type==1){if(iyncp->selection!=1)msSeOnMenu(1,112);iyncp->selection=1;}break;
   case 0x20:
    if(iyncp->type==1){if(iyncp->selection!=2)msSeOnMenu(1,112);iyncp->selection=2;}break;
  }
 }
}
