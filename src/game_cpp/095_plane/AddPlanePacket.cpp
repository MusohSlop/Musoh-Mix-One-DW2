typedef unsigned int u32;
typedef float Rows[4][4];
extern "C" void sceVu0CopyMatrix(float(*)[4],const float(*)[4]),sceVu0CopyVector(float*,const float*),sceVu0UnitMatrix(float(*)[4]),sceVu0RotMatrixZ(float(*)[4],const float(*)[4],float),sceVu0MulMatrix(float(*)[4],const float(*)[4],const float(*)[4]);
extern "C" int fptosi(float);
class CMatrix{public:Rows value;void Unit();operator Rows&();CMatrix(){Unit();}CMatrix(const CMatrix&other){sceVu0CopyMatrix(value,(Rows&)(CMatrix&)other);}};
class CCamera{public:void GetLookAtCameraMatrix(CMatrix&);};
class CSceneManager{public:static CCamera*m_pCamera;};
class CTextureManager{public:u32*AddChunk(u32*,int,int);};
struct Color{unsigned char r,g,b,a;void Gray(unsigned char intensity,unsigned char alpha){r=g=b=intensity;a=alpha;}};
struct Plane{float position[4],velocity[4],scale,rotation;unsigned char alpha,padding[7];};
struct PlaneType{unsigned char type,padding[7];};
extern float vPlane[4][4],vNormalStq[4][4],vHitStq[16][4][4];
u32*g_MakeParticlePacketCNT(u32*,CMatrix,unsigned char*);
u32*g_MakeParticleDataPacketCNT(u32*,float(*)[4],float(*)[4]);
class CEffect3D{public:char prefix[0xc894];PlaneType types[20];char pad[12];Plane planes[20];u32*AddPlanePacket(u32*,CTextureManager*);};
u32*CEffect3D::AddPlanePacket(u32*packet,CTextureManager*textures){
 CMatrix view,transform,rotation;Color color;float inv=1.0f/128.0f,frames=16.0f;
 CSceneManager::m_pCamera->GetLookAtCameraMatrix(view);
 Plane*plane=planes;PlaneType*type=types;
 for(int remaining=19;remaining>=0;remaining--,plane++,type++){
  if(plane->scale<=0||!plane->alpha)continue;
  sceVu0UnitMatrix(transform.value);sceVu0UnitMatrix(rotation.value);
  sceVu0RotMatrixZ(rotation.value,rotation.value,plane->rotation);
  transform.value[0][0]=transform.value[1][1]=plane->scale;
  sceVu0MulMatrix(transform.value,rotation.value,transform.value);
  sceVu0MulMatrix(transform.value,view.value,transform.value);
  sceVu0CopyVector(transform.value[3],plane->position);
  switch(type->type){
   case 0:color.r=color.g=color.b=128;color.a=64;packet=textures->AddChunk(packet,7,0);packet=g_MakeParticleDataPacketCNT(packet,vNormalStq,vPlane);break;
   case 2:color.r=color.g=color.b=128;color.a=64;packet=textures->AddChunk(packet,8,0);packet=g_MakeParticleDataPacketCNT(packet,vNormalStq,vPlane);break;
   case 1:case 3:{color.r=color.g=color.b=128;int frame=15-fptosi((float)plane->alpha*inv*frames);color.a=64;packet=textures->AddChunk(packet,9,0);packet=g_MakeParticleDataPacketCNT(packet,vHitStq[frame],vPlane);break;}
   default:continue;
  }
  packet=g_MakeParticlePacketCNT(packet,transform,(unsigned char*)&color);
 }
 return packet;
}
