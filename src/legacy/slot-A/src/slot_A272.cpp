#pragma interface
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,const void*),sceVu0CopyVector(void*,const void*);
typedef float MatrixRaw[4][4];
struct CMatrix {MatrixRaw data __attribute__((aligned(16)));CMatrix(){Unit__7CMatrix(this);}CMatrix(const CMatrix&);operator MatrixRaw&();};
inline CMatrix::CMatrix(const CMatrix&other){sceVu0CopyMatrix(data,const_cast<CMatrix&>(other));}
inline CMatrix::operator MatrixRaw&(){return data;}
struct Particle {float pos[4],vel[4],size,rot;unsigned char alpha;char pad[7];};
struct Color {unsigned char r,g,b,a;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CEffect3D at its x86-64 offsets (tools/pc_port/m64_views.py) */
struct Effect {char pad[9744];Particle smoke[400];char pad2[3840];Color color;};
#else
struct Effect {char pad[9728];Particle smoke[400];char pad2[3200];Color color;};
#endif

extern void*camera;
extern float smoke_positions[4][4],smoke_texcoords[32][4][4];
extern "C" void GetLookAtCameraMatrix__7CCameraR7CMatrix(void*,CMatrix&);
extern "C" unsigned *g_MakeParticleDataPacketCNT__FPUiPA3_fT1(unsigned*,float(*)[4],float(*)[4]),*g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(unsigned*,CMatrix,unsigned char*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void sceVu0MulMatrix(void*,const void*,const void*),qsort(void*,__SIZE_TYPE__,__SIZE_TYPE__,int(*)(const void*,const void*));
#else
extern "C" void sceVu0MulMatrix(void*,const void*,const void*),qsort(void*,unsigned,unsigned,int(*)(const void*,const void*));
#endif
extern "C" int g_ZSortParticle__FPCvT0(const void*,const void*),fptosi(float);
extern "C" unsigned*AddSmokePacket__9CEffect3DPUi(Effect*s,unsigned*p){CMatrix matrix,scale,view;GetLookAtCameraMatrix__7CCameraR7CMatrix(camera,view);Unit__7CMatrix(&scale);qsort(s->smoke,400,sizeof(Particle),g_ZSortParticle__FPCvT0);Particle*d=s->smoke;for(int i=0;i<400;i++,d++){if(d->alpha){int frame=31-fptosi((float)d->alpha*(1.0f/128.0f)*32.0f);s->color.a=64;scale[0][0]=scale[1][1]=d->size;sceVu0MulMatrix(matrix,view,scale);sceVu0CopyVector(matrix[3],d->pos);p=g_MakeParticleDataPacketCNT__FPUiPA3_fT1(p,smoke_texcoords[frame],smoke_positions);p=g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(p,matrix,(unsigned char*)&s->color);}}return p;}
