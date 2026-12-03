#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
/* SceneManager.cpp: scene resources; shared constructor layouts follow exact CBaseScene::Create. */
inline void*operator new(unsigned,void*p){return p;}
inline void*operator new[](unsigned,void*p){return p;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {void*memset(void*,int,__SIZE_TYPE__);void Unit__7CVector(void*),Unit__7CMatrix(void*);void* sceDmaGetChan(int);void FlushCache(int);}
#else
extern "C" {void*memset(void*,int,unsigned);void Unit__7CVector(void*),Unit__7CMatrix(void*);void* sceDmaGetChan(int);void FlushCache(int);}
#endif
extern float g_fPI;
struct Array{void*items[4096];int count;void*begin,*end;Array(){memset(items,0,sizeof(items));count=0;}};
class CTextureManager{public:Array textures,files;short current,frame,context,bank,buffer[2],depth[2];virtual~CTextureManager();virtual int Init(int,int);CTextureManager(){buffer[0]=buffer[1]=0;}};
class CMatrix;
class CVector{public:float x,y,z,w;CVector(){Unit__7CVector(this);}CVector(float a,float b,float c):x(a),y(b),z(c),w(1){}CVector&operator*=(const CMatrix&);void Negate(){x=-x;y=-y;z=-z;}} __attribute__((aligned(16)));
class CMatrix{public:float m[16];CMatrix(){Unit__7CMatrix(this);}void RotateY(float),RotateX(float);};
class CLightManager{public:char direction[48],color[48],matrix[64];int enabled;void SetLightDirection(int,float,float,float),SetLightColor(int,float,float,float),SetAmbientColor(float,float,float);CLightManager(){new(direction)CVector[3];new(color)CVector[3];new(matrix)CMatrix;enabled=0;CVector v(0,0,-1);CMatrix rotation;rotation.RotateY(g_fPI/6.0f);rotation.RotateX(g_fPI/3.0f);v*=rotation;SetLightDirection(0,v.x,v.y,v.z);v.Negate();SetLightDirection(1,v.x,v.y,v.z);SetLightColor(0,0.6f,0.6f,0.6f);SetLightColor(1,0.2f,0.2f,0.2f);SetLightColor(2,0,0,0);SetAmbientColor(0.1f,0.1f,0.1f);}} __attribute__((aligned(16)));
class CCamera{public:CVector position,target;CMatrix view,projection,clip,screen,combined,inverse;int mode;float angle,nearClip,farClip,unused;int active;float scale,nearZ,farZ,fogNear,fogFar,fogScale;virtual~CCamera();void SetFog(float,float,unsigned char),MakeViewMatrix(),MakeClipMatrix(),MakeScreenMatrix();CCamera(){scale=1;nearClip=8;angle=g_fPI*25.0f/180.0f;farClip=65535;position.y=100;position.z=200;target.y=50;active=0;mode=0;SetFog(5000,20000,128);MakeViewMatrix();MakeClipMatrix();MakeScreenMatrix();}};
struct SpriteManager{Array sprites,textures;};
class CSdfReader{public:union{void*data;unsigned char*bytes;};int unused;virtual~CSdfReader();CSdfReader():data(0){}};
struct Scene{virtual~Scene();virtual void Unknown16();virtual void Unknown24();virtual void Clear();};
extern CTextureManager* _13CSceneManager$m_pTexManager;extern CLightManager* _13CSceneManager$m_pLightManager;extern CCamera* _13CSceneManager$m_pCamera;extern SpriteManager* _13CSceneManager$m_pSpriteManager;extern CSdfReader* _13CSceneManager$m_pSceneReader;

extern "C" int Create__13CSceneManagerss(Scene *self, short width, short height)
{
    self->Clear();
    _13CSceneManager$m_pTexManager = new CTextureManager;
    if (!_13CSceneManager$m_pTexManager) return 0;
    _13CSceneManager$m_pLightManager = new CLightManager;
    if (!_13CSceneManager$m_pLightManager) return 0;
    _13CSceneManager$m_pCamera = new CCamera;
    if (!_13CSceneManager$m_pCamera) return 0;
    _13CSceneManager$m_pSpriteManager = new SpriteManager;
    if (!_13CSceneManager$m_pSpriteManager) return 0;
    _13CSceneManager$m_pSceneReader = new CSdfReader;
    _13CSceneManager$m_pTexManager->Init(width, height);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned *channel = (unsigned *)d2_channel(1);   /* (PC: a control word nothing reads: port/src/draw2d.c) */
#else
    unsigned *channel = (unsigned *)sceDmaGetChan(1);
#endif
    *channel |= 0x40;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
    return 1;
}
