#include "035_particle.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif
typedef unsigned int U;
typedef unsigned long long U64;
typedef struct VifHeader { U cycle,nop0,nop1,unpack; } VifHeader;
typedef struct {
 VifHeader header;
 PMatrix matrix;
} MatrixPacket;
typedef struct {
 U offset,nop0,base,nop1;
} VifDoubleBuffer;
typedef struct {
 VifHeader header;
 float texcoords[4][4];
 U gifTag[4];
 VifDoubleBuffer buffer;
} ParticleDrawPacket;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct Part {
 unsigned char list[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 U dma[4];
 U64 environmentTag[2];
 U64 primitive,primitiveAddress,tex0,tex0Address,tex1,tex1Address;
 U64 test,testAddress,clamp,clampAddress;
 U64 alphaEnvironment[8];
 PBlock block[10];
 ParticleDrawPacket drawPacket;    /* 0x980 */
 MatrixPacket billboard;           /* 0x9f0 */
 MatrixPacket worldToScreen;       /* 0xa40 */
 MatrixPacket worldToCamera;       /* 0xa90 */
 PVector position;                /* 0xae0 */
 unsigned short alpha,age,count,visibleInMode2;
 float size,speed,life;
} Part;
#else
typedef struct Part {
 unsigned char list[0x10];
 U dma[4];
 U64 environmentTag[2];
 U64 primitive,primitiveAddress,tex0,tex0Address,tex1,tex1Address;
 U64 test,testAddress,clamp,clampAddress;
 U64 alphaEnvironment[8];
 PBlock block[10];
 ParticleDrawPacket drawPacket;    /* 0x980 */
 MatrixPacket billboard;           /* 0x9f0 */
 MatrixPacket worldToScreen;       /* 0xa40 */
 MatrixPacket worldToCamera;       /* 0xa90 */
 PVector position;                /* 0xae0 */
 unsigned short alpha,age,count,visibleInMode2;
 float size,speed,life;
} Part;
#endif
/* FAKEMATCH: reading the tag through a union member gives the loads alias set 0, so they
   stay ordered against the int packet stores as in the original (strict aliasing on). */
extern union { U64 tag[2]; } PARTENVSET_TAG;
extern int SetAlphaEnv(U64*,int,unsigned char,unsigned char,int);
void set_vu1_part_obj(Part *part,const PVector *position,U64 tex0,unsigned short opacity,unsigned short count){
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
 part->drawPacket.header.cycle=0x01000404;
#endif
 part->drawPacket.header.nop0=0;part->drawPacket.header.nop1=0;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
 part->drawPacket.header.unpack=0x6c05000c;
#endif
 part->drawPacket.texcoords[0][0]=0.0f;part->drawPacket.texcoords[0][1]=0.0f;part->drawPacket.texcoords[0][2]=1.0f;part->drawPacket.texcoords[0][3]=0.0f;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
 part->drawPacket.buffer.nop0 = 0;
 part->drawPacket.buffer.nop1 = 0;
 part->billboard.header.nop0=0;
 part->billboard.header.nop1=0;
#endif

 part->drawPacket.texcoords[1][0]=0.0f;part->drawPacket.texcoords[1][1]=1.0f;part->drawPacket.texcoords[1][2]=1.0f;part->drawPacket.texcoords[1][3]=0.0f;
 part->drawPacket.texcoords[2][0]=1.0f;part->drawPacket.texcoords[2][1]=0.0f;part->drawPacket.texcoords[2][2]=1.0f;part->drawPacket.texcoords[2][3]=0.0f;
 part->drawPacket.texcoords[3][0]=1.0f;part->drawPacket.texcoords[3][1]=1.0f;part->drawPacket.texcoords[3][2]=1.0f;part->drawPacket.texcoords[3][3]=0.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: in the GIF tag's place the run it began, by name (port/include/dw2_native.h): 40 quads (a colour, then four
    corners) of PRIM 0x254 (a triangle strip, textured, blended, the second set-up), the program's last run */
 part->drawPacket.gifTag[0]=40;part->drawPacket.gifTag[1]=DW2_RUN_QUADS;part->drawPacket.gifTag[2]=0x254;part->drawPacket.gifTag[3]=1;
#else
 part->drawPacket.gifTag[3]=4;part->drawPacket.gifTag[2]=0x24242421;part->drawPacket.gifTag[1]=0x912a4000;part->drawPacket.gifTag[0]=0x8028;
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
 part->drawPacket.buffer.offset = 0x03000014;
 part->drawPacket.buffer.base = 0x020001f4;
 part->billboard.header.cycle=0x01000404;
 part->billboard.header.unpack=0x6c040004;
 part->worldToScreen.header.cycle=0x01000404;
 part->worldToScreen.header.nop0=0;
 part->worldToScreen.header.nop1=0;
 part->worldToScreen.header.unpack=0x6c040000;
 part->worldToCamera.header.cycle=0x01000404;
 part->worldToCamera.header.nop0=0;
 part->worldToCamera.header.nop1=0;
 part->worldToCamera.header.unpack=0x6c040008;
 part->dma[0]=0;
 part->environmentTag[0]=PARTENVSET_TAG.tag[0];
 part->dma[1]=0;part->dma[2]=0;
 {
  U64 environmentRegisters=PARTENVSET_TAG.tag[1];
  part->dma[3]=0x5000000a;
  part->environmentTag[1]=environmentRegisters;
 }
#endif
 part->primitive=0x25c;part->primitiveAddress=0;part->tex0=tex0;part->tex0Address=7;
 part->tex1=0x61;part->tex1Address=0x15;part->test=0x51001;part->testAddress=0x48;part->clamp=5;part->clampAddress=9;
 SetAlphaEnv(part->alphaEnvironment,1,128,128,1);
 ee_copy16(&part->position,position);
 part->alpha=opacity;part->age=0;
 if(count>=10)part->count=9;else part->count=count;
 part->size=1.0f;part->speed=0.1f;part->life=10.0f;
 if(gGameMode&2)part->visibleInMode2=1;else part->visibleInMode2=0;
}
