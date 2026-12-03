#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_draw2d.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned long long U64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the item's holder at 0x64 is a pointer (049_item.h ItemBuf: 0x68), so the shadow is at 0x78 */
typedef struct Item166 {char pad[0x40];float position[4];char gap50[8];float height;short age,visible;void*model;void*hidden;char gap68[8];unsigned char shadow[0x370];} __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4))) Item166;
#else
typedef struct Item166 {char pad[0x40];float position[4];char gap50[8];float height;short age,visible;void*model;int hidden;char gap68[8];unsigned char shadow[0x370];}Item166;
#endif
extern Item166 gItemBuf[64];extern unsigned char gVif1Packet[2][32];
extern void sceVif1PkCnt(void*,int),sceVif1PkAlign(void*,int,int),sceVif1PkAddCode(void*,unsigned),sceVif1PkOpenDirectCode(void*,int),sceVif1PkAddDirectDataN(void*,void*,int),sceVif1PkCloseDirectCode(void*);
extern void*sceVif1PkTerminate(void*);
extern void DispShadow(float*,void*,float,float);
void disp_item_shadow(void){
 float position[4];U64 data[2];void*packet=gVif1Packet[*(unsigned *)DW2_FRAME_PARITY_ADDR];Item166*item;int i;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 (void)data;d2_open_inline();d2_tag(0,0);d2_ad(0x43,0x44);d2_ad(0x48,0x51ff9);d2_tag_end();d2_close(packet);   /* (the block the frame held: ALPHA_2, TEST_2) */
#else
 sceVif1PkCnt(packet,0);sceVif1PkAlign(packet,2,0);sceVif1PkAddCode(packet,0x11000000);sceVif1PkAlign(packet,2,3);sceVif1PkOpenDirectCode(packet,0);
 data[0]=0x1000000000008002ULL;data[1]=14;sceVif1PkAddDirectDataN(packet,data,1);
 data[0]=0x44;data[1]=0x43;sceVif1PkAddDirectDataN(packet,data,1);
 data[0]=0x51ff9;data[1]=0x48;sceVif1PkAddDirectDataN(packet,data,1);
 sceVif1PkCloseDirectCode(packet);sceVif1PkTerminate(packet);
#endif
 item=gItemBuf;for(i=63;i>=0;i--,item++){if(item->model&&!item->hidden&&item->visible){position[0]=item->position[0];position[1]=item->height;position[2]=item->position[2];DispShadow(position,item->shadow,0.0f,0.0f);}}
}
