typedef float MatrixRows[4][4];
extern "C" void sceVu0CopyMatrix(float (*)[4],const float (*)[4]);
class CMatrix {public:MatrixRows rows;CMatrix(const CMatrix&);operator MatrixRows&(){return rows;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the packet as the PS2 wrote it, its matrix and colour then handed over as a scene job (port/include/dw2_native.h) */
#include "dw2_native.h"
static unsigned*MakeParticlePacketPS2(unsigned*p,CMatrix matrix,unsigned char*color);
unsigned*g_MakeParticlePacketCNT(unsigned*p,CMatrix matrix,unsigned char*color){if(!dw2_scene_on())return MakeParticlePacketPS2(p,matrix,color);MakeParticlePacketPS2(p,matrix,color);return dw2_scene_image(p,p+4,5);}
#define g_MakeParticlePacketCNT MakeParticlePacketPS2
static
#endif
unsigned*g_MakeParticlePacketCNT(unsigned*p,CMatrix matrix,unsigned char*color){*p++=0x10000006;*p++=0;*p++=0x13000000;*p++=0x6c058000;MatrixRows*cursor=(MatrixRows*)p;sceVu0CopyMatrix(*cursor++,matrix);p=(unsigned*)cursor;p[0]=color[0];p[1]=color[1];p[2]=color[2];p[3]=color[3];p[4]=0x17000000;p[5]=0;p[6]=0;p[7]=0;return p+8;}
