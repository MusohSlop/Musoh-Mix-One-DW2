#pragma interface
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,const void*),sceVu0CopyVector(void*,const void*);
typedef float MatrixRaw[4][4];
struct CMatrix {MatrixRaw data __attribute__((aligned(16)));CMatrix(){Unit__7CMatrix(this);}CMatrix(const CMatrix&);operator MatrixRaw&();};
inline CMatrix::CMatrix(const CMatrix&other){sceVu0CopyMatrix(data,const_cast<CMatrix&>(other));}
inline CMatrix::operator MatrixRaw&(){return data;}
typedef float VectorRaw[4];
struct CVector {VectorRaw data __attribute__((aligned(16)));operator VectorRaw&(){return data;}};
struct Particle {CVector pos,vel;float size,rot;unsigned char alpha;char pad[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CEffect3D at its x86-64 offsets (tools/pc_port/m64_views.py) */
struct Effect {char pad[128];Particle spark[10][20];unsigned char mode;};
#else
struct Effect {char pad[112];Particle spark[10][20];unsigned char mode;};
#endif
struct Color {unsigned char r,g,b,a;};
extern void*camera;
extern float texcoords[4][4],positions[2][4][4];
extern "C" void GetLookAtCameraMatrix__7CCameraR7CMatrix(void*,CMatrix&);
extern "C" unsigned *g_MakeParticleDataPacketCNT__FPUiPA3_fT1(unsigned*,float(*)[4],float(*)[4]),*g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(unsigned*,CMatrix,unsigned char*);
extern "C" unsigned*AddSparkPacket__9CEffect3DPUi(Effect*s,unsigned*p){CMatrix matrix;Color color={255,255,255,64};float pos[4] __attribute__((aligned(16)));GetLookAtCameraMatrix__7CCameraR7CMatrix(camera,matrix);p=g_MakeParticleDataPacketCNT__FPUiPA3_fT1(p,texcoords,positions[s->mode]);for(int i=0;i<10;i++){Particle*d=s->spark[i];for(int j=0;j<20;j++,d++){if(d->alpha){color.a=d->alpha/2;sceVu0CopyVector(pos,d->pos);for(int k=0;k<8;k++){pos[0]+=d->vel[0]*-1.5f;pos[1]+=d->vel[1]*-1.5f;pos[2]+=d->vel[2]*-1.5f;sceVu0CopyVector(matrix[3],pos);p=g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(p,matrix,(unsigned char*)&color);}}}}return p;}
