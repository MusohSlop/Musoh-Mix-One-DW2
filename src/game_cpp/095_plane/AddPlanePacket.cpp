typedef unsigned int u32;
typedef float Rows[4][4];
extern "C" void sceVu0CopyMatrix(float(*)[4],const float(*)[4]),sceVu0CopyVector(float*,const float*),sceVu0UnitMatrix(float(*)[4]),sceVu0RotMatrixZ(float(*)[4],const float(*)[4],float),sceVu0MulMatrix(float(*)[4],const float(*)[4],const float(*)[4]);
extern "C" int fptosi(float);
class CMatrix{public:Rows value __attribute__((aligned(16)));void Unit();operator Rows&();CMatrix(){Unit();}CMatrix(const CMatrix&other){sceVu0CopyMatrix(value,(Rows&)(CMatrix&)other);}};
class CCamera{public:void GetLookAtCameraMatrix(CMatrix&);};
class CSceneManager{public:static CCamera*m_pCamera;};
class CTextureManager{public:u32*AddChunk(u32*,int,int);};
struct Color{unsigned char r,g,b,a;void Gray(unsigned char intensity,unsigned char alpha){r=g=b=intensity;a=alpha;}};
struct Plane{float position[4],velocity[4],scale,rotation;unsigned char alpha,padding[7];};
class CBaseModelObj;
struct PlaneInfo {
 unsigned char type;
 char padding[3];
 CBaseModelObj *owner;
};
extern float vPlane[4][4],vNormalStq[4][4],vHitStq[16][4][4];
u32*g_MakeParticlePacketCNT(u32*,CMatrix,unsigned char*);
u32*g_MakeParticleDataPacketCNT(u32*,float(*)[4],float(*)[4]);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_effect3d.h"
class CEffect3D{
public:
 struct dw2_E3DToPlanes prefix;   /* PC: its pointers named (dw2_effect3d.h) */
 int nextPlane;
 PlaneInfo planeInfo[20];
 char pad[12];
 DW2_E3D_A16(c940);
 Plane planes[20];
 u32*AddPlanePacket(u32*,CTextureManager*);
};
#else
class CEffect3D{
public:
 char prefix[0xc890];
 int nextPlane;
 PlaneInfo planeInfo[20];
 char pad[12];
 Plane planes[20];
 u32*AddPlanePacket(u32*,CTextureManager*);
};
#endif
u32*CEffect3D::AddPlanePacket(u32*packet,CTextureManager*textures){
 CMatrix view,transform,rotation;Color color;int frame;float inv=1.0f/128.0f,frames=16.0f;int last=15;unsigned char a64=64;unsigned char g128=128;
 CSceneManager::m_pCamera->GetLookAtCameraMatrix(view);
 Plane*plane=planes;PlaneInfo*info=planeInfo;
 for(int remaining=19;remaining>=0;remaining--,plane++,info++){
  if(plane->scale<=0||!plane->alpha)continue;
  CMatrix*t=&transform;
  sceVu0UnitMatrix(t->value);sceVu0UnitMatrix(rotation.value);
  sceVu0RotMatrixZ(rotation.value,rotation.value,plane->rotation);
  t->value[0][0]=t->value[1][1]=plane->scale;
  sceVu0MulMatrix(t->value,rotation.value,t->value);
  sceVu0MulMatrix(t->value,view.value,t->value);
  sceVu0CopyVector(t->value[3],plane->position);
  switch(info->type){
   case 0:color.r=color.g=color.b=g128;color.a=a64;packet=textures->AddChunk(packet,7,0);packet=g_MakeParticleDataPacketCNT(packet,vNormalStq,vPlane);break;
   case 1:{color.r=color.g=color.b=g128;frame=last-fptosi((float)plane->alpha*inv*frames);color.a=a64;packet=textures->AddChunk(packet,9,0);packet=g_MakeParticleDataPacketCNT(packet,vHitStq[frame],vPlane);break;}
   case 2:color.r=color.g=color.b=g128;color.a=a64;packet=textures->AddChunk(packet,8,0);packet=g_MakeParticleDataPacketCNT(packet,vNormalStq,vPlane);break;
   case 3:{color.r=color.g=color.b=g128;frame=last-fptosi((float)plane->alpha*inv*frames);color.a=a64;packet=textures->AddChunk(packet,9,0);packet=g_MakeParticleDataPacketCNT(packet,vHitStq[frame],vPlane);break;}
   default:continue;
  }
  packet=g_MakeParticlePacketCNT(packet,*t,(unsigned char*)&color);
 }
 return packet;
}
