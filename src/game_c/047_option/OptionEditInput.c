#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long U64;
extern volatile U64 pad_data,pad_tr,pad_rp;extern U64 opad[14];
extern struct {char pad[OC_OFS(0x38e88 + OC_GROW)];U64 button;unsigned state,selected,frame;char gap[0x34];U64 held,trigger,repeat;}*ocp;
extern void OSeMaru(void),OSeMove(void),OptionEditInputSub1(U64);
extern int OptionEditInputSub2(U64);
int OptionEditInput(int unused){
 unsigned i,done;U64 input;
 ocp->trigger=pad_tr;ocp->repeat=pad_rp;ocp->held=pad_data;
 input=ocp->held&ocp->button;
 if(ocp->button){
  if(!input){switch(ocp->button){
   case 1:case 8:case 16:case 32:case 64:case 128:break;
   case 0x1000:case 0x4000:case 0x8000:case 0x2000:OSeMaru();OptionEditInputSub1(ocp->button);ocp->button=0;break;
   case 0x100:case 0x200:case 0x400:case 0x800:if(ocp->state==2){OSeMaru();OptionEditInputSub1(ocp->button);ocp->state=3;ocp->frame=0;ocp->button=0;}break;
  }}
 }
 if(!ocp->button){
  done=0;
  for(i=0;i<14&&done!=1;i++){
   input=ocp->trigger&opad[i];
   switch(input){
   case 1:case 16:case 32:case 64:case 128:break;
   case 0x1000:case 0x4000:case 0x8000:case 0x2000:OSeMaru();ocp->button=input;ocp->selected=OptionEditInputSub2(input);done=1;break;
   case 0x100:case 0x200:case 0x400:case 0x800:if(!ocp->state){OSeMaru();ocp->button=input;ocp->selected=OptionEditInputSub2(input);ocp->state=1;ocp->frame=0;}done=1;break;
   case 8:OSeMaru();return 1;
   }
  }
 }
 if(ocp->button){
  for(i=0;i<14;i++){
   input=ocp->repeat&opad[i];
   switch(input){
   case 1:case 8:case 32:case 128:case 256:case 512:case 1024:case 2048:case 4096:case 8192:case 16384:case 32768:break;
   case 16:OSeMove();ocp->selected=ocp->selected?ocp->selected-1:8;break;
   case 64:OSeMove();ocp->selected=(ocp->selected+1)%9;break;
   }
  }
 }
 return 0;
}
