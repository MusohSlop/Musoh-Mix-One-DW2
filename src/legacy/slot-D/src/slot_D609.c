#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Group85 {unsigned char bytes[76];DW2_REL32(unsigned char) data;};
#else
struct Group85 {unsigned char bytes[76];unsigned char *data;};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct UnitPart85 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char bytes[112]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_bytes_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_bytes_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_bytes_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_bytes_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_bytes_1a0[92]; void *dw2_p1fc; unsigned char dw2_bytes_200[28]; void *dw2_p21c; unsigned char dw2_bytes_220[48];};
#else
struct UnitPart85 {unsigned char bytes[0x250];};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit85 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));struct UnitPart85 leader,soldier[8];unsigned char tail[12]; void *dw2_p14dc;};
#else
struct Unit85 {struct UnitPart85 leader,soldier[8];unsigned char tail[0x10];};
#endif
extern struct Group85 group_info[2][255];
extern struct Unit85 *unit_group;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
extern struct {unsigned char pad[0x3e30];int dw2_player_off;unsigned char gap[0x5e],difficulty;} maindata;   /* the player's unit: DW2_MAIN_UNIT */
#else
extern struct {unsigned char pad[0x3e30];unsigned char *power;unsigned char gap[0x5e],difficulty;} maindata;
#endif
static __inline__ int Limit255(int value) {if(value>255)value=255;return value;}
static __inline__ int SoldierPower(int value) {int loss=value*value*value/50000;if(loss>50)loss=50;return value-loss;}
static inline void SetPower(unsigned char*dst,unsigned char value,int factor){*dst=Limit255(value*factor/10);}
void scenario_power_up(int side,int index,int type)
{
 struct Group85 *group=&group_info[side][index];
 struct UnitPart85 *unit,*leader;
 int factor,i;
 if(group->bytes[0x39])return;
 switch(type) {
 case 0:
  if(maindata.difficulty==0)factor=10;
  else if(maindata.difficulty==1)factor=14;else factor=18;
  group->bytes[0x4b]|=4;break;
 case 1:
  if(maindata.difficulty==0)factor=9;
  else if(maindata.difficulty==1)factor=10;else factor=12;break;
 case 2:
  if(maindata.difficulty==0)factor=9;
  else if(maindata.difficulty==1)factor=11;else factor=13;break;
 case 3:
  if(maindata.difficulty==0)factor=10;
  else if(maindata.difficulty==1)factor=11;else factor=13;break;
 case 4:
  if(maindata.difficulty==0)factor=10;
  else if(maindata.difficulty==1)factor=12;else factor=14;break;
 default:factor=10;break;
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 SetPower(&DW2_REL(group->data)[0xc],DW2_MAIN_UNIT(unsigned char,maindata.dw2_player_off)[0x1f],factor);
 DW2_REL(group->data)[0xd]=Limit255((DW2_MAIN_UNIT(unsigned char,maindata.dw2_player_off)[0x1e]*factor/10));
 if(group->bytes[0x35]>=145)return;
 unit=&unit_group[DW2_SLOT(group->bytes[0x35])].leader;
 leader=unit;
 unit->bytes[0x1e]=Limit255((DW2_MAIN_UNIT(unsigned char,maindata.dw2_player_off)[0x1f]*factor/10));
 unit->bytes[0x1f]=Limit255((DW2_MAIN_UNIT(unsigned char,maindata.dw2_player_off)[0x1e]*factor/10));
#else
 SetPower(&group->data[0xc],maindata.power[0x1f],factor);
 group->data[0xd]=Limit255((maindata.power[0x1e]*factor/10));
 if(group->bytes[0x35]>=145)return;
 unit=&unit_group[DW2_SLOT(group->bytes[0x35])].leader;
 leader=unit;
 unit->bytes[0x1e]=Limit255((maindata.power[0x1f]*factor/10));
 unit->bytes[0x1f]=Limit255((maindata.power[0x1e]*factor/10));
#endif
 if(type==0)unit->bytes[0x22]|=4;
 unit++;
 for(i=0;i<8;i++,unit++)if(unit->bytes[0x1c]==0) {
  unit->bytes[0x1e]=SoldierPower(leader->bytes[0x1e]);
  unit->bytes[0x1f]=SoldierPower(leader->bytes[0x1f]);
 }
}
