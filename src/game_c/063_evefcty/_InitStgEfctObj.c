#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define FOG_Y0 30720 /* PAL: full 512-line screen */
#define FOG_Y1 34816
#else
#define FOG_Y0 30976
#define FOG_Y1 34560
#endif
typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct {unsigned short x,y;u32 z;} XYVertex;
typedef struct {u32 vif[4];u64 tag,registers,primitive,color;XYVertex vertices[4];} FogPacket;
typedef struct {unsigned short u0,v0;char pad0[12];unsigned short u1,v1;char pad1[12];} EffectVertex;
typedef struct {u32 vif[4];u64 tag,registers,primitive,color,texture,unused,vertex_tag,vertex_registers;EffectVertex vertices[1024];} EffectPacket;
extern FogPacket _arsStgEfctFog[2];
extern EffectPacket _arsStgEfctBuff[2];
extern u64 SNOW_TEX;
void _InitStgEfctObj(void *unused,int mode) {
 int i,j;
 EffectPacket *packet=_arsStgEfctBuff;FogPacket *fog=_arsStgEfctFog;
 for(i=0;i<2;i++,fog++,packet++) {
  EffectVertex *vertex;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
  fog->vif[0]=0;fog->vif[1]=0;fog->vif[2]=0;fog->vif[3]=0x50000004;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  fog->primitive=0x244;fog->color=0x3f80000000808080ULL;
#else
  fog->tag=0x6400000000008001ULL;fog->registers=0x555510;fog->primitive=0x244;fog->color=0x3f80000000808080ULL;
#endif
  fog->vertices[0].x=fog->vertices[2].x=27648;
  fog->vertices[0].y=fog->vertices[1].y=FOG_Y0;
  fog->vertices[0].z=fog->vertices[1].z=fog->vertices[2].z=fog->vertices[3].z=65535;
  fog->vertices[3].x=fog->vertices[1].x=37888;
  fog->vertices[3].y=fog->vertices[2].y=FOG_Y1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
  packet->vif[0]=0;packet->vif[1]=0;packet->vif[2]=0;packet->vif[3]=0x50000804;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag */
#else
  packet->tag=0x4400000000008001ULL;
#endif
  switch(mode) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  case 0:packet->primitive=0x356;packet->color=0x3f80000040808080ULL;packet->texture=SNOW_TEX;break;
#else
  case 0:packet->registers=0xf710;packet->primitive=0x356;packet->color=0x3f80000040808080ULL;packet->texture=SNOW_TEX;packet->vertex_tag=0x4400000000008000ULL;packet->vertex_registers=0x5353;break;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  case 1:packet->primitive=0x356;packet->color=0x3f80000060804040ULL;packet->texture=SNOW_TEX;break;
#else
  case 1:packet->registers=0xf710;packet->primitive=0x356;packet->color=0x3f80000060804040ULL;packet->texture=SNOW_TEX;packet->vertex_tag=0x4400000000008000ULL;packet->vertex_registers=0x5353;break;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  case 2:case 3:packet->primitive=0x341;packet->color=0x3f80000040604040ULL;break;
#else
  case 2:case 3:packet->registers=0xff10;packet->primitive=0x341;packet->color=0x3f80000040604040ULL;packet->vertex_tag=0x4400000000008000ULL;packet->vertex_registers=0x5555;break;
#endif
  default:return;
  }
  for(j=0,vertex=packet->vertices;j<1024;j++,vertex++){vertex->u0=0;vertex->v0=1024;vertex->u1=512;vertex->v1=1536;}
 }
}
