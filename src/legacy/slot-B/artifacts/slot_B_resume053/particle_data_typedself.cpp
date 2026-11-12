typedef float MatrixRows[4][4];typedef unsigned U;typedef unsigned long long U64;
extern "C" void sceVu0CopyMatrix(void*,const void*);
U*g_MakeParticleDataPacketCNT(U*p,float uv[4][4],float pos[4][4]){
 float(*d)[4];
 *p++=0x10000009;*p++=0;*p++=0x13000000;*p++=0x6c090008;
 MatrixRows*matrices=(MatrixRows*)p;d=*matrices++;
 d[0][0]=uv[0][0]+0.001f;d[0][1]=uv[0][1]+0.001f;d[0][2]=uv[0][2];d[0][3]=uv[0][3];
 d[1][0]=uv[1][0]-0.001f;d[1][1]=uv[1][1]+0.001f;d[1][2]=uv[1][2];d[1][3]=uv[1][3];
 d[2][0]=uv[2][0]+0.001f;d[2][1]=uv[2][1]-0.001f;d[2][2]=uv[2][2];d[2][3]=uv[2][3];
 d[3][0]=uv[3][0]-0.001f;d[3][1]=uv[3][1]-0.001f;d[3][2]=uv[3][2];d[3][3]=uv[3][3];
 sceVu0CopyMatrix(*matrices++,pos);p=(U*)matrices;
 *(U64*)p=0x902e400000008001ULL;*(U64*)(p+2)=0x424242421ULL;return p+4;
}
