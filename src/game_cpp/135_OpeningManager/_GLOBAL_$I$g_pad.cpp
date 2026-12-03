/* OpeningManager.cpp: construct the controller, scene objects, and view settings. */
extern "C" void Unit__7CVector(void *);
extern "C" float sqrtf(float);
extern float g_fPI;
extern float _16_GLOBAL_$N$g_pad$g_fDelta;
class CEffect3D; class CEffect2D; class CLocus; class CMotionData; class CHumanObj;
extern CEffect3D *_10CBaseScene$m_pEffect3D;
extern CEffect2D *_10CBaseScene$m_pEffect2D;
extern CLocus *_10CBaseScene$m_pLocus;
extern CMotionData *_10CBaseScene$m_pCameraMotion, *_10CBaseScene$m_pLightMotion;
extern unsigned int *_10CBaseScene$m_pData;

class CKzPad {
public:
    struct SInfo { int data[3]; SInfo(); };
    unsigned char buffer[256] __attribute__((aligned(16)));
    int port, slot, status, state, last, repeat, current;
    SInfo first, second;
    CKzPad() { status=-1; slot=0; port=0; repeat=0; current=0; state=0; last=0; }
};
class CSceneManager { public: virtual ~CSceneManager(); CSceneManager(); };
class CBaseScene: public CSceneManager {
public:
    virtual ~CBaseScene();
    CBaseScene() {
        _10CBaseScene$m_pEffect3D=0; _10CBaseScene$m_pEffect2D=0; _10CBaseScene$m_pLocus=0;
        _10CBaseScene$m_pCameraMotion=0; _10CBaseScene$m_pLightMotion=0; _10CBaseScene$m_pData=0;
    }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CScene00: public CBaseScene { public: int actor;          /* PC: the scene state (Update) */ virtual ~CScene00(); CScene00(){actor=0;} };
#else
class CScene00: public CBaseScene { public: CHumanObj *actor; virtual ~CScene00(); CScene00(){actor=0;} };
#endif
class CScene01: public CBaseScene { public: CHumanObj *actor; virtual ~CScene01(); CScene01(){actor=0;} };
class CScene02: public CBaseScene { public: CHumanObj *actors[2]; virtual ~CScene02(); CScene02(){actors[0]=0;actors[1]=0;} };
class CScene03: public CBaseScene { public: int mode,frames[4],leader; CHumanObj *actors[2]; virtual ~CScene03(); CScene03(){mode=0;actors[0]=0;actors[1]=0;} };
class CScene04: public CBaseScene { public: CHumanObj *actors[2]; int kind; virtual ~CScene04(); CScene04(){actors[0]=0;actors[1]=0;} };
class CScene05: public CBaseScene { public: CHumanObj *actor; virtual ~CScene05(); CScene05(){actor=0;} };
class CScene06: public CBaseScene { public: CHumanObj *actor; virtual ~CScene06(); CScene06(){actor=0;} };
class CScene07: public CBaseScene { public: CHumanObj *actors[7],*soldiers[16]; int ticks[4],cut; virtual ~CScene07(); CScene07(){cut=0;for(int i=6;i>=0;i--)actors[i]=0;for(int i=15;i>=0;i--)soldiers[i]=0;} };
class CScene08: public CBaseScene { public: CHumanObj *actors[3],*others[12]; int cut,frames[6]; virtual ~CScene08(); CScene08(){for(int i=2;i>=0;i--)actors[i]=0;for(int i=11;i>=0;i--)others[i]=0;cut=0;} };
class CScene09: public CBaseScene { public: CHumanObj *actors[3]; virtual ~CScene09(); CScene09(){for(int i=2;i>=0;i--)actors[i]=0;} };
class CScene10: public CScene09 { public: int cut,frames[3]; virtual ~CScene10(); CScene10(){cut=0;} };
struct CVector { float x,y,z,w; CVector(){Unit__7CVector(this);} void Set(float a,float b,float c){x=a;y=b;z=c;} } __attribute__((aligned(16)));
struct ViewInfo {
    CVector v0,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10;
    int fB0,fB4,fB8,fBC,fC0,fC4,fC8,fCC;
    float fD0,fD4,fD8,fDC,fE0;
    unsigned char fE4,fE5,fE6,fE7;
    ViewInfo() {
        fB8=29;
        v0.Set(0,0,1); v1.Set(0,0,-1); v2.Set(0,1,0);
        v3.Set(0,200,200); v4.Set(0,200,200); v5.Set(0,200,200);
        v6.Set(.7f,.7f,.7f); v7.Set(.2f,.2f,.2f); v8.Set(.2f,.2f,.2f);
        fB0=0; fB4=0; v9.Set(.1f,.1f,.1f); fBC=0; fC0=0; fCC=0;
        fD0=1; fD4=1.0f/sqrtf(3.0f); fD8=1; fE4=255; fDC=800; fE0=15000;
        fE5=128; fE6=128; fE7=128;
    }
};
CKzPad g_pad;
CScene00 _16_GLOBAL_$N$g_pad$g_scene00;
CScene01 _16_GLOBAL_$N$g_pad$g_scene01;
CScene02 _16_GLOBAL_$N$g_pad$g_scene02;
CScene03 _16_GLOBAL_$N$g_pad$g_scene03;
CScene04 _16_GLOBAL_$N$g_pad$g_scene04;
CScene05 _16_GLOBAL_$N$g_pad$g_scene05;
CScene06 _16_GLOBAL_$N$g_pad$g_scene06;
CScene07 _16_GLOBAL_$N$g_pad$g_scene07;
CScene08 _16_GLOBAL_$N$g_pad$g_scene08;
CScene09 _16_GLOBAL_$N$g_pad$g_scene09;
CScene10 _16_GLOBAL_$N$g_pad$g_scene10;
// The original zero-initialized delta lives in .sbss at 0x3bcf24.
float _16_GLOBAL_$N$g_pad$g_fDelta __attribute__((section(".sbss")))=g_fPI/180.0f;
ViewInfo _16_GLOBAL_$N$g_pad$g_viewInfo;
