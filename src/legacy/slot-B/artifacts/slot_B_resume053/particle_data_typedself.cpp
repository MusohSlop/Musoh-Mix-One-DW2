typedef float MatrixRows[4][4];typedef unsigned U;typedef unsigned long long U64;
extern "C" void sceVu0CopyMatrix(void*,const void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the packet as the PS2 wrote it, its 9 quadwords (qw 8-16) then handed over as a scene job (port/include/dw2_native.h) */
#include "dw2_native.h"
static U*MakeParticleDataPS2(U*p,float uv[4][4],float pos[4][4]);
U*g_MakeParticleDataPacketCNT(U*p,float uv[4][4],float pos[4][4]){if(!dw2_scene_on())return MakeParticleDataPS2(p,uv,pos);MakeParticleDataPS2(p,uv,pos);return dw2_scene_block(p,8,p+4,9,1);}
#define g_MakeParticleDataPacketCNT MakeParticleDataPS2
static
#endif
U*g_MakeParticleDataPacketCNT(U*p,float uv[4][4],float pos[4][4]){
 float(*d)[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 p+=4;   /* PC: no DMA tag or VIF codes (the scene job copies the 9 quadwords after them) */
#else
 *p++=0x10000009;*p++=0;*p++=0x13000000;*p++=0x6c090008;
#endif
 MatrixRows*matrices=(MatrixRows*)p;d=*matrices++;
 d[0][0]=uv[0][0]+0.001f;d[0][1]=uv[0][1]+0.001f;d[0][2]=uv[0][2];d[0][3]=uv[0][3];
 d[1][0]=uv[1][0]-0.001f;d[1][1]=uv[1][1]+0.001f;d[1][2]=uv[1][2];d[1][3]=uv[1][3];
 d[2][0]=uv[2][0]+0.001f;d[2][1]=uv[2][1]-0.001f;d[2][2]=uv[2][2];d[2][3]=uv[2][3];
 d[3][0]=uv[3][0]-0.001f;d[3][1]=uv[3][1]-0.001f;d[3][2]=uv[3][2];d[3][3]=uv[3][3];
 sceVu0CopyMatrix(*matrices++,pos);p=(U*)matrices;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: in the GIF tag's place the run it began, by name (port/include/dw2_native.h): one quad (its colour, then its
    four corners) of PRIM 0x5c (a triangle strip, Gouraud, textured, blended), ParticleVu1's last run */
 p[0]=1;p[1]=DW2_RUN_QUADS;p[2]=0x5c;p[3]=1;return p+4;
#else
 *(U64*)p=0x902e400000008001ULL;*(U64*)(p+2)=0x424242421ULL;return p+4;
#endif
}
