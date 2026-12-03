#include "ee_macros.h"
#include "region.h"
/* Hand-made copy of the SDK record slot-C/C338_partnew.c, so the European build can take a region guard. */
/* SLES_500.57 (50 Hz) lifts the charge particle by 60 / life a frame (60 Hz builds: 50 / life). */
#if DW2_PAL
#define CHARGE_RISE 60.0f
#else
#define CHARGE_RISE 50.0f
#endif
typedef float SdkVector[4] __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the sheet (029_effect.h): the list node's pointers named, the data 16-aligned at 0x20 on x86-64 */
typedef struct Sheet325 {
 unsigned char prefix[8];
 void *dw2_next,*dw2_prev;
 char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 unsigned char dw2_prefix10[0x150];
 float position[4];
 unsigned char gap170[0x48];
 float angle;
 unsigned char gap1bc[0x24];
 float scale[4];
 unsigned short field1f0,field1f2,field1f4,opacity,field1f8,field1fa,age;
 unsigned char gap1fe[6];
 unsigned short frame,field206,end;
 unsigned char gap20a[0x16];
 float velocity[4];
 unsigned char parameters[0x20];
 float life;
} Sheet325;
#else
typedef struct Sheet325 {
 unsigned char prefix[0x160];
 float position[4];
 unsigned char gap170[0x48];
 float angle;
 unsigned char gap1bc[0x24];
 float scale[4];
 unsigned short field1f0,field1f2,field1f4,opacity,field1f8,field1fa,age;
 unsigned char gap1fe[6];
 unsigned short frame,field206,end;
 unsigned char gap20a[0x16];
 float velocity[4];
 unsigned char parameters[0x20];
 float life;
} Sheet325;
#endif
extern void UnlinkList(Sheet325 *),Setsheet_objST(Sheet325 *);
void set_charge_part(Sheet325 *sheet) {
 SdkVector shrink={0.019999999552965164f,0.019999999552965164f,0.0f,0.0f};
 if(sheet->life<0.0f){UnlinkList(sheet);return;}
 sheet->life-=1.0f;
 sheet->position[1]-=CHARGE_RISE/sheet->life;
 if(sheet->life<30.0f){
  if(sheet->opacity>5)sheet->opacity-=5;else sheet->opacity=0;
  sdk_sub_vector(sheet->scale,sheet->scale,shrink);
 }
 sheet->age++;
}
