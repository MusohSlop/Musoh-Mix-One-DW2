#pragma interface
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,const void*),sceVu0CopyVector(void*,const void*);
typedef float MatrixRaw[4][4];
struct CMatrix {MatrixRaw data __attribute__((aligned(16)));CMatrix(){Unit__7CMatrix(this);}CMatrix(const CMatrix&);operator MatrixRaw&();};
inline CMatrix::CMatrix(const CMatrix&other){sceVu0CopyMatrix(data,const_cast<CMatrix&>(other));}
inline CMatrix::operator MatrixRaw&(){return data;}
struct Particle {float pos[4],vel[4],size,rot;unsigned char alpha;char pad[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CEffect3D at its x86-64 offsets (tools/pc_port/m64_views.py) */
struct Effect {char pad[53312];Particle sun;int active,timer;char fields[90];unsigned char color[4];};
#else
struct Effect {char pad[52480];Particle sun;int active,timer;char fields[50];unsigned char color[4];};
#endif
struct Color {unsigned char r,g,b,a;};
extern void*camera;
extern float texcoords[2][4][4],positions[4][4];
extern "C" void GetLookAtCameraMatrix__7CCameraR7CMatrix(void*,CMatrix&);
extern "C" unsigned *g_MakeParticleDataPacketCNT__FPUiPA3_fT1(unsigned*,float(*)[4],float(*)[4]),*g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(unsigned*,CMatrix,unsigned char*);
extern "C" void sceVu0MulMatrix(void*,const void*,const void*);
extern "C" unsigned *AddChunk__15CTextureManagerPUiii(void*,unsigned*,int,int),*AddLenzFlarePacket__9CEffect3DPUiiii(Effect*,unsigned*,int,int,int);
extern "C" int CheckLenzFlareDisp__9CEffect3DPfPiT2(Effect*,float*,int*,int*);
extern "C" unsigned*AddSunPacket__9CEffect3DPUiP15CTextureManager(Effect*s,unsigned*p,void*textures){CMatrix view,scaled;int x,y;if(s->active){p=AddChunk__15CTextureManagerPUiii(textures,p,16,0);GetLookAtCameraMatrix__7CCameraR7CMatrix(camera,view);Particle*sun=&s->sun;Unit__7CMatrix(&scaled);{float size=sun->size*4.0f;scaled[1][1]=size;scaled[0][0]=size;}sceVu0MulMatrix(scaled,view,scaled);sceVu0CopyVector(scaled[3],sun->pos);p=g_MakeParticleDataPacketCNT__FPUiPA3_fT1(p,texcoords[1],positions);p=g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(p,scaled,s->color);Unit__7CMatrix(&scaled);{float size=sun->size;scaled[1][1]=size;scaled[0][0]=size;}sceVu0MulMatrix(scaled,view,scaled);sceVu0CopyVector(scaled[3],sun->pos);p=g_MakeParticleDataPacketCNT__FPUiPA3_fT1(p,texcoords[0],positions);p=g_MakeParticlePacketCNT__FPUiG7CMatrixPUc(p,scaled,s->color);int alpha=CheckLenzFlareDisp__9CEffect3DPfPiT2(s,sun->pos,&x,&y);if(alpha){p=AddChunk__15CTextureManagerPUiii(textures,p,3,0);p=AddLenzFlarePacket__9CEffect3DPUiiii(s,p,x,y,alpha);}}return p;}
