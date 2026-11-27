#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;
struct Status46 { unsigned char pad0[0x44];int display0,display1;unsigned char pad1[0x20];int bgm;unsigned char pad2[0x90];struct { u64 values[8]; } control;unsigned char rest[0x1e60];};
extern union { struct Status46 fields;int words[253][8]; } gstatus,gstatus_init;
struct Option46 { unsigned char pad[OC_OFS(0x38d7c)]; int menu; };
extern struct Option46 *ocp;
struct Command46 {unsigned char pad[0x1a];unsigned short special;};
extern void OptionScreenAdjustLoop(int),OptionEditLoop(int),OptionDefaultSound(void),OptionRecordsLoop(int,int),OptionMCardLoop(int,int),OptionPlayLoop(int),OptionOpEdLoop(int),kSndWrapBGMplay(int,int),OBGMTestPlayingKPuts(int);
int OptionSpecialCommand(int frame,struct Command46 *command) {
 unsigned int i;
 switch(command->special) {
 case 1: OptionScreenAdjustLoop(frame);return 1;
 case 2:
#if DW2_REGION >= DW2_REGION_EU
  for(i=0;i<8;i++) gstatus.words[ocp->menu][i]=gstatus_init.words[ocp->menu][i];
#else
  for(i=0;i<8;i++) { int slot=ocp->menu; gstatus.words[slot][i]=gstatus_init.words[slot][i]; }
#endif
  return 0;
 case 3: OptionEditLoop(frame);return 1;
 case 8: kSndWrapBGMplay(gstatus.fields.bgm,-1);OBGMTestPlayingKPuts(1);return 0;
 case 9: OptionDefaultSound();return 0;
 case 10: OptionRecordsLoop(frame,0);return 1;
 case 11: OptionRecordsLoop(frame,1);return 1;
 case 12: OptionRecordsLoop(frame,2);return 1;
 case 13: OptionMCardLoop(frame,2);return 1;
 case 14: OptionMCardLoop(frame,1);return 1;
 case 15: OptionPlayLoop(frame);return 1;
 case 16: OptionOpEdLoop(frame);return 1;
 case 17:gstatus.fields.display0=gstatus_init.fields.display0;gstatus.fields.display1=gstatus_init.fields.display1;__builtin_memcpy(&gstatus.fields.control,&gstatus_init.fields.control,sizeof(gstatus.fields.control));break;
 }
 return 0;
}
