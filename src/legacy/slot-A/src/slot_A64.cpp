typedef float Matrix[4][4] __attribute__((aligned(16)));
typedef float Vector[4] __attribute__((aligned(16)));
extern char *camera;
extern "C" float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern "C" void sceVu0CopyMatrix(void*,const void*),sceVu0ApplyMatrix(void*,const void*,const void*);
struct MatrixObject {Matrix data;MatrixObject(void *source){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix(source));}};
extern "C" int g_ZSortParticle__FPCvT0(const void *a,const void *b){Vector pa,pb;MatrixObject matrix(camera+32);sceVu0ApplyMatrix(pa,matrix.data,a);sceVu0ApplyMatrix(pb,matrix.data,b);float zb=pb[2],za=pa[2];if(za<zb)return 1;if(zb<za)return -1;return 0;}
