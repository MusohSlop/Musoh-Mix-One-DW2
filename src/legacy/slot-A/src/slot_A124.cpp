extern "C" float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,const void*),sceVu0CopyVector(void*,const void*);
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(){Unit__7CMatrix(this);}Matrix(const Matrix&other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));}};
struct Particle {float pos[4],vel[4],size,rot;unsigned char alpha;char pad[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CEffect3D at its x86-64 offsets (tools/pc_port/m64_views.py) */
struct Effect {char pad[32800];Particle dust[20][20];};
#else
struct Effect {char pad[32144];Particle dust[20][20];};
#endif
struct Color {unsigned char r,g,b,a;};
extern void*camera;
extern float texcoords[4][4],positions[4][4];
extern "C" void GetLookAtCameraMatrix__7CCameraR7CMatrix(void*,Matrix&);
extern "C" unsigned *g_MakeParticleDataPacketCNT__FPUiPA3_fT1(unsigned*,float(*)[4],float(*)[4]),*g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(unsigned*,Matrix,unsigned char*);
extern "C" unsigned*AddDustPacket__9CEffect3DPUi(Effect*s,unsigned*p){Matrix matrix;Color color={255,255,255,0};GetLookAtCameraMatrix__7CCameraR7CMatrix(camera,matrix);for(int i=0;i<20;i++){Particle*d=s->dust[i];for(int j=0;j<20;j++,d++){if(d->alpha){color.a=d->alpha;sceVu0CopyVector(matrix.data[3],d->pos);p=g_MakeParticleDataPacketCNT__FPUiPA3_fT1(p,texcoords,positions);p=g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(p,matrix,(unsigned char*)&color);}}}return p;}
