/* CBaseScene::Create(short, short) (0x2c78c0). From legacy slot_D535; wave6/big2: effect array first[10][20]
 * (outer loop count 9 in the original), native / for the two RotateY/RotateX angles (wave6/big2b: 990721-divnop cc1plus). */
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#include "dw2_draw2d.h"
#endif
#if DW2_REGION >= DW2_REGION_US
#define CEFFECT2D_SIZE 0x510 /* SLUS_200.79: new CEffect2D is 1296 bytes (m_aDefocus has 17 rows) */
#else
#define CEFFECT2D_SIZE 0x950
#endif
inline void*operator new(unsigned,void*p){return p;}
inline void*operator new[](unsigned,void*p){return p;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {void*memset(void*,int,__SIZE_TYPE__);void Unit__7CVector(void*),Unit__7CMatrix(void*);void* sceDmaGetChan(int);void FlushCache(int);}
#else
extern "C" {void*memset(void*,int,unsigned);void Unit__7CVector(void*),Unit__7CMatrix(void*);void* sceDmaGetChan(int);void FlushCache(int);}
#endif
extern float g_fPI;
struct Array{void*items[4096];int count;void*begin,*end;Array(){memset(items,0,sizeof(items));count=0;}};
class CTextureManager{public:Array textures,files;short current,frame,context,bank,buffer[2],depth[2];virtual~CTextureManager();virtual void Create(short,short);CTextureManager(){buffer[0]=buffer[1]=0;}};
class CMatrix;
class CVector{public:float x,y,z,w;CVector(){Unit__7CVector(this);}CVector(float a,float b,float c):x(a),y(b),z(c),w(1){}CVector&operator*=(const CMatrix&);void Negate(){x=-x;y=-y;z=-z;}} __attribute__((aligned(16)));
class CMatrix{public:float m[16];CMatrix(){Unit__7CMatrix(this);}void RotateY(float),RotateX(float);};
class CLightManager{public:char direction[48],color[48],matrix[64];int enabled;void SetLightDirection(int,float,float,float),SetLightColor(int,float,float,float),SetAmbientColor(float,float,float);CLightManager(){new(direction)CVector[3];new(color)CVector[3];new(matrix)CMatrix;enabled=0;CVector v(0,0,-1);CMatrix rotation;rotation.RotateY(g_fPI/6.0f);rotation.RotateX(g_fPI/3.0f);v*=rotation;SetLightDirection(0,v.x,v.y,v.z);v.Negate();SetLightDirection(1,v.x,v.y,v.z);SetLightColor(0,0.6f,0.6f,0.6f);SetLightColor(1,0.2f,0.2f,0.2f);SetLightColor(2,0,0,0);SetAmbientColor(0.1f,0.1f,0.1f);}} __attribute__((aligned(16)));
class CCamera{public:CVector position,target;CMatrix view,projection,clip,screen,combined,inverse;int mode;float angle,nearClip,farClip,unused;int active;float scale,nearZ,farZ,fogNear,fogFar,fogScale;virtual~CCamera();void SetFog(float,float,unsigned char),MakeViewMatrix(),MakeClipMatrix(),MakeScreenMatrix();CCamera(){nearClip=8;angle=g_fPI*25.0f/180.0f;farClip=65535;position.y=100;position.z=200;target.y=50;active=0;scale=1;mode=0;SetFog(5000,20000,128);MakeViewMatrix();MakeClipMatrix();MakeScreenMatrix();}};
struct SpriteManager{Array sprites,textures;};
class CSdfReader{public:union{void*data;unsigned char*bytes;};int unused;virtual~CSdfReader();CSdfReader():data(0){}};
struct Scene{virtual~Scene();virtual void Unknown16();virtual void Unknown24();virtual void Clear();};
extern CTextureManager* _13CSceneManager$m_pTexManager;extern CLightManager* _13CSceneManager$m_pLightManager;extern CCamera* _13CSceneManager$m_pCamera;extern SpriteManager* _13CSceneManager$m_pSpriteManager;extern CSdfReader* _13CSceneManager$m_pSceneReader;

class CM2TexManager:public CTextureManager{int reader,active;public:virtual~CM2TexManager();CM2TexManager():reader(0),active(0){}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));CMatrix matrix;CVector position;float scale;short texture;unsigned char active,visible,flags,pad[3];public:virtual~CBaseObj();CBaseObj(int t):position(0,0,0),scale(1),texture(t),active(1),visible(1),flags(0){}};
#else
class CBaseObj{CMatrix matrix;CVector position;float scale;short texture;unsigned char active,visible,flags,pad[3];public:virtual~CBaseObj();CBaseObj(int t):position(0,0,0),scale(1),texture(t),active(1),visible(1),flags(0){}};
#endif
struct Record534{CVector a,b;char tail[16];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_effect3d.h"
/* PC: the smoke objects', the planes' and the lens flare's pointers named (include/dw2_effect3d.h; 0xd4c0 bytes on x86-64) */
class CEffect3D:public CBaseObj{char pad0[16];Record534 first[10][20];char pad1[0x2600-0x25f0];Record534 second[400];dw2_E3DSmokeObj dw2_smokeObj[40];char pad2[0x7d90-0x7d80];Record534 third[20][20];int dw2_nextPlane;dw2_E3DPlaneInfo dw2_planeInfo[20];char pad3[0xc940-0xc934];Record534 fourth[20],fifth;int dw2_cd30[2];void*dw2_pcd38[10];char pad4[0xcd90-0xcd60];Record534 sixth[20];public:virtual~CEffect3D();void ClearParticle();CEffect3D():CBaseObj(0){ClearParticle();}};
#else
class CEffect3D:public CBaseObj{char pad0[16];Record534 first[10][20];char pad1[0x2600-0x25f0];Record534 second[400];char pad2[0x7d90-0x7100];Record534 third[20][20];char pad3[0xc940-0xc890];Record534 fourth[20],fifth;char pad4[0xcd90-0xcd30];Record534 sixth[20];public:virtual~CEffect3D();void ClearParticle();CEffect3D():CBaseObj(0){ClearParticle();}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CEffect2D:public CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[CEFFECT2D_SIZE-96];public:virtual~CEffect2D();void ClearFrameBuffEffect();CEffect2D():CBaseObj(0){ClearFrameBuffEffect();}};
#else
class CEffect2D:public CBaseObj{char pad[CEFFECT2D_SIZE-96];public:virtual~CEffect2D();void ClearFrameBuffEffect();CEffect2D():CBaseObj(0){ClearFrameBuffEffect();}};
#endif
struct LocusRow534{CMatrix matrices[10];char pad[80];};
class CLocus:public CBaseObj{char pad0[32];LocusRow534 rows[6];CMatrix matrix;public:virtual~CLocus();void ClearLocus();CLocus():CBaseObj(0){ClearLocus();}};
extern CEffect3D*_10CBaseScene$m_pEffect3D;extern CEffect2D*_10CBaseScene$m_pEffect2D;extern CLocus*_10CBaseScene$m_pLocus;
extern "C" void sceDmaSend(void*,void*);extern "C" int sceGsSyncPath(int,int);extern "C" char ParticleVu1[];
extern "C" int Create__10CBaseSceness(Scene*self,short width,short height){
 self->Clear();_13CSceneManager$m_pTexManager=new CM2TexManager;if(!_13CSceneManager$m_pTexManager)return 0;
 _13CSceneManager$m_pLightManager=new CLightManager;if(!_13CSceneManager$m_pLightManager)return 0;
 _13CSceneManager$m_pCamera=new CCamera;if(!_13CSceneManager$m_pCamera)return 0;
 _13CSceneManager$m_pSpriteManager=new SpriteManager;if(!_13CSceneManager$m_pSpriteManager)return 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 _13CSceneManager$m_pTexManager->Create(width,height);unsigned*channel=(unsigned*)d2_channel(1);*channel|=0x40;
 /* PC: the scenes run ParticleVu1 natively (port/src/native_stage.c): nothing to upload */
 r_sync(0);
#else
 _13CSceneManager$m_pTexManager->Create(width,height);unsigned*channel=(unsigned*)sceDmaGetChan(1);*channel|=0x40;FlushCache(0);
 sceDmaSend(channel,ParticleVu1);sceGsSyncPath(0,0);
#endif
 _10CBaseScene$m_pEffect3D=new CEffect3D;_10CBaseScene$m_pEffect2D=new CEffect2D;_10CBaseScene$m_pLocus=new CLocus;return 1;
}
