#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;
extern volatile u64 pad_tr,pad_rp;extern u64 opad[14];
extern struct {char pad[OC_OFS(0x38ed8 + OC_GROW)];u64 pressed,repeated;} *ocp;
extern struct {char pad[0x15e0];int x,y;} gstatus,gstatus_init;
extern void OSeMaru(void),OSeBatsu(void),SetDisplayPosition(int,int);
static __inline__ int Down(int value) {value-=2;return value>=-24?value:-24;}
static __inline__ int Up(int value) {value+=2;return value<=24?value:24;}
int OptionScreenAdjustInput(void)
{
 unsigned int i;
 u64 pressed=pad_tr;
 ocp->pressed=pressed;ocp->repeated=pad_rp;
 for(i=0;i<14;i++) {
  u64 key=ocp->pressed&opad[i];
  if(key==0x400)goto repeat;
  if(key<0x401){if(key==8)goto reset;goto repeat;}
#if DW2_REGION >= DW2_REGION_US
  if(key!=0x2000)goto repeat;   /* US: 0x2000 cancels */
#else
  if(key==0x2000)goto repeat;
  if(key<0x2001)goto repeat;
  if(key!=0x4000)goto repeat;
#endif
  OSeBatsu();return 1;
 reset:OSeMaru();gstatus.x=gstatus_init.x;gstatus.y=gstatus_init.y;SetDisplayPosition(gstatus.x,gstatus.y);
 repeat:
  switch(ocp->repeated&opad[i]) {
   case 0x10:gstatus.y=Down(gstatus.y);SetDisplayPosition(gstatus.x,gstatus.y);break;
   case 0x40:gstatus.y=Up(gstatus.y);SetDisplayPosition(gstatus.x,gstatus.y);break;
   case 0x80:gstatus.x=Down(gstatus.x);SetDisplayPosition(gstatus.x,gstatus.y);break;
   case 0x20:gstatus.x=Up(gstatus.x);SetDisplayPosition(gstatus.x,gstatus.y);break;
  }
 }
 return 0;
}
