#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned int u32;
typedef unsigned long long u64;
struct VifPacket {u32 data[8];};
struct WeaponRef {u32 unused,qwc;void *packet;u32 reserved;};
struct Weapon {u64 texture;u32 unused,count;struct WeaponRef *refs;};
extern struct VifPacket gVif1Packet[];
extern void sceVif1PkCnt(void*,int),sceVif1PkAlign(void*,int,int),sceVif1PkAddCode(void*,int),sceVif1PkOpenDirectCode(void*,int),sceVif1PkAddDirectDataN(void*,void*,int),sceVif1PkCloseDirectCode(void*);
extern void *sceVif1PkTerminate(void*);
extern void sceVif1PkOpenUpkCode(void*,int,int,int,int),sceVif1PkAddUpkData32(void*,int),sceVif1PkCloseUpkCode(void*),sceVif1PkRef(void*,void*,int,int,int,int);
void draw_weapon(struct Weapon *first,struct Weapon *second){
 struct VifPacket *packet=&gVif1Packet[DW2_FRAME_PARITY];
 struct Weapon *texture;
 struct WeaponRef *ref;
 u32 i;
 u64 tag[2] __attribute__((aligned(16)));
 if(!first&&!second)return;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 {extern void dw2_dev_weapon(const void*);dw2_dev_weapon(first);dw2_dev_weapon(second);}   /* (development: DW2_MODELDUMP) */
 extern int dw2_native_weapon(void*,const void*,unsigned int,unsigned int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: the weapons' TEX0 handed to the natives when its unit was drawn there (port/src/native_model.c) */
 texture=first?first:second;
 {extern int dw2_native_weapon_tex(void*,u64);if(!dw2_native_weapon_tex(packet,texture->texture)){
 sceVif1PkCnt(packet,0);
 sceVif1PkAlign(packet,2,0);
 sceVif1PkAddCode(packet,0x11000000);
 sceVif1PkAlign(packet,2,3);
 sceVif1PkOpenDirectCode(packet,0);
 tag[0]=0x1000000000008001ULL;tag[1]=7;
 sceVif1PkAddDirectDataN(packet,tag,1);
 tag[0]=texture->texture;tag[1]=0;
 sceVif1PkAddDirectDataN(packet,tag,1);
 sceVif1PkCloseDirectCode(packet);
 sceVif1PkTerminate(packet);
 }}
#else
 sceVif1PkCnt(packet,0);
 texture=first?first:second;
 sceVif1PkAlign(packet,2,0);
 sceVif1PkAddCode(packet,0x11000000);
 sceVif1PkAlign(packet,2,3);
 sceVif1PkOpenDirectCode(packet,0);
 tag[0]=0x1000000000008001ULL;tag[1]=7;
 sceVif1PkAddDirectDataN(packet,tag,1);
 tag[0]=texture->texture;tag[1]=0;
 sceVif1PkAddDirectDataN(packet,tag,1);
 sceVif1PkCloseDirectCode(packet);
 sceVif1PkTerminate(packet);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: the weapon drawn without the vector unit when its unit was (port/src/native_model.c) */
 if(first&&!dw2_native_weapon(packet,first,(unsigned int)((texture->texture>>32)&0x7ffe0),128)){
#else
 if(first){
#endif
  sceVif1PkCnt(packet,0);
  sceVif1PkAlign(packet,2,0);
  sceVif1PkOpenUpkCode(packet,12,108,4,4);
  sceVif1PkAddUpkData32(packet,0);
  sceVif1PkAddUpkData32(packet,(int)((texture->texture>>32)&0x7ffe0));
  sceVif1PkAddUpkData32(packet,128);
  sceVif1PkAddUpkData32(packet,0);
  sceVif1PkCloseUpkCode(packet);
  sceVif1PkTerminate(packet);
  for(i=0,ref=first->refs;i<first->count;i++,ref++)sceVif1PkRef(packet,ref->packet,ref->qwc,0,0,0);
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: the weapon drawn without the vector unit when its unit was (port/src/native_model.c) */
 if(second&&!dw2_native_weapon(packet,second,(unsigned int)((texture->texture>>32)&0x7ffe0),132)){
#else
 if(second){
#endif
  sceVif1PkCnt(packet,0);
  sceVif1PkAlign(packet,2,0);
  sceVif1PkAddCode(packet,0x11000000);
  sceVif1PkOpenUpkCode(packet,12,108,4,4);
  sceVif1PkAddUpkData32(packet,0);
  sceVif1PkAddUpkData32(packet,(int)((texture->texture>>32)&0x7ffe0));
  sceVif1PkAddUpkData32(packet,132);
  sceVif1PkAddUpkData32(packet,0);
  sceVif1PkCloseUpkCode(packet);
  sceVif1PkTerminate(packet);
  for(i=0,ref=second->refs;i<second->count;i++,ref++)sceVif1PkRef(packet,ref->packet,ref->qwc,0,0,0);
 }
}
