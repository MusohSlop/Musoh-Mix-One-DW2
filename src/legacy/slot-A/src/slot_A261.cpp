#pragma interface
typedef unsigned int u32;
typedef unsigned char u8;
typedef float MatrixRaw[4][4];
typedef float (*MatrixPtr)[4];
extern "C" {
void sceVu0UnitMatrix(float (*)[4]);
void sceVu0RotMatrixZ(float (*)[4],float (*)[4],float);
void sceVu0MulMatrix(float (*)[4],float (*)[4],float (*)[4]);
void sceVu0CopyVector(float*,const float*);
void sceVu0CopyMatrix(float (*)[4],const float (*)[4]);
}
class CMatrix { public: MatrixRaw m; void Unit(); CMatrix(){Unit();} CMatrix(const CMatrix&); operator MatrixRaw&(); };
inline CMatrix::CMatrix(const CMatrix&x){sceVu0CopyMatrix(m,const_cast<CMatrix&>(x));}
inline CMatrix::operator MatrixRaw&(){return m;}
class CCamera{public:void GetLookAtCameraMatrix(CMatrix&);};
class CSceneManager{public:static CCamera*m_pCamera;};
class CTextureManager{public:u32*AddChunk(u32*,int,int);};
u32*g_MakeParticleDataPacketCNT(u32*,float (*)[4],float (*)[4]);
u32*g_MakeParticlePacketCNT(u32*,CMatrix,u8*);
extern float vBgFireLightStq[4][4];
extern float vBgFireStq[][4][4],vPlane[4][4],vPlaneLight[4][4];
struct Particle {float pos[4];float unknown[4];float scale,rot;u8 frame;char pad[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_effect3d.h"
class CEffect3D {struct dw2_E3DToSun prefix;char prefix_cd00[0x38];void*dw2_pcd38[10];char prefix_cd60[0x10];int count;u8 flags[28];DW2_E3D_A16(cd90);Particle parts[1];public:u32*SetZTestGSReg(u32*);u32*ResetZTestGSReg(u32*);u32*AddIndeliblePacket(u32*,CTextureManager*);};
#else
class CEffect3D {char prefix[0xcd70];int count;u8 flags[28];Particle parts[1];public:u32*SetZTestGSReg(u32*);u32*ResetZTestGSReg(u32*);u32*AddIndeliblePacket(u32*,CTextureManager*);};
#endif
u32*CEffect3D::AddIndeliblePacket(u32*p,CTextureManager*t){
 CMatrix camera,mat,rot;u8 color[4];
 CSceneManager::m_pCamera->GetLookAtCameraMatrix(camera);
 p=t->AddChunk(p,11,0);
 Particle *v=parts;
 for(int i=0;i<count;i++,v++){
  sceVu0UnitMatrix(mat);sceVu0UnitMatrix(rot);
  sceVu0RotMatrixZ(rot,rot,v->rot);
  mat[1][1]=v->scale;mat[0][0]=v->scale;
  sceVu0MulMatrix(mat,rot,mat);
  sceVu0MulMatrix(mat,camera,mat);
  sceVu0CopyVector(mat[3],v->pos);
  if(!flags[i]){
   color[0]=color[1]=color[2]=128;color[3]=128;
   p=g_MakeParticleDataPacketCNT(p,vBgFireStq[v->frame],vPlane);
   p=g_MakeParticlePacketCNT(p,mat,color);
   mat[3][1]+=20.0f;
   color[0]=color[1]=color[2]=255;color[3]=16;
   p=SetZTestGSReg(p);
   p=g_MakeParticleDataPacketCNT(p,vBgFireLightStq,vPlaneLight);
   p=g_MakeParticlePacketCNT(p,mat,color);
   p=ResetZTestGSReg(p);
  }
 }
 return p;
}
