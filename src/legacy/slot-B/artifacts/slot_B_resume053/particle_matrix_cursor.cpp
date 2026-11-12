typedef float MatrixRows[4][4];
extern "C" void sceVu0CopyMatrix(float (*)[4],const float (*)[4]);
class CMatrix {public:MatrixRows rows;CMatrix(const CMatrix&);operator MatrixRows&(){return rows;}};
unsigned*g_MakeParticlePacketCNT(unsigned*p,CMatrix matrix,unsigned char*color){*p++=0x10000006;*p++=0;*p++=0x13000000;*p++=0x6c058000;MatrixRows*cursor=(MatrixRows*)p;sceVu0CopyMatrix(*cursor++,matrix);p=(unsigned*)cursor;p[0]=color[0];p[1]=color[1];p[2]=color[2];p[3]=color[3];p[4]=0x17000000;p[5]=0;p[6]=0;p[7]=0;return p+8;}
