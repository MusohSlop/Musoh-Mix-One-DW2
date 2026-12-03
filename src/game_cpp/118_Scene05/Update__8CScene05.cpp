/* scene05.cpp: CScene05::Update */
#include "region.h"
#include "platform.h"
/* Europe (50 Hz): frame numbers x5/6. */
#if DW2_PAL
#define FR(n) ((n) * 5 / 6)
#else
#define FR(n) (n)
#endif
class CMotionData;
class CClothObj;
namespace CU { template <class T, int N> class CPtrArray; }

class CEffect3D {
public:
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));  /* PC: CBaseObj's 64-bit alignment */
#endif
    char m_pad0[92];
    virtual ~CEffect3D();
    virtual void Update();
};
class CEffect2D {
public:
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));  /* PC: CBaseObj's 64-bit alignment */
#endif
    char m_pad0[92];
    virtual ~CEffect2D();
    virtual void Update();
};

struct SMotion {
    CMotionData *m_pData;
    int m_nFirst, m_nEnd, m_nCurrent;
    bool IsPlaying() { return m_nCurrent != m_nEnd; }
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char m_pad0[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_m_pad0_60[128]; void *dw2_pe0; char dw2_m_pad0_e4[4];
    SMotion m_motion;               /* 232 */
    bool IsMotionPlaying() { return m_motion.IsPlaying(); }
};
#else
class CBaseModelObj {
public:
    char m_pad0[232];
    SMotion m_motion;               /* 232 */
    bool IsMotionPlaying() { return m_motion.IsPlaying(); }
};
#endif

class CSceneManager {
public:
    static int m_nCurrentTick;
    void SetCameraMotion(CMotionData *motion, int tick);
};

class CBaseScene : public CSceneManager {
public:
    static CEffect3D *m_pEffect3D;
    static CEffect2D *m_pEffect2D;
    static CMotionData *m_pCameraMotion;
    static CU::CPtrArray<CClothObj, 4096> m_clothArray;
    bool Update();
};

class CScene05 : public CBaseScene {
public:
#if DW2_PLATFORM == DW2_PLATFORM_PC
    /* PC: the scene's first word is its vtable pointer. This unit declares the bases without their virtual
       functions; GCC 2.9 gives the empty bases a word all the same and m_pActor lands at 4, a modern compiler
       gives them nothing and it landed at 0: the actor read was the vtable, its motion never ended, and the
       scene ran on past the end of its camera path (the European opening's crash; only the European link uses
       this source, tools/pc_port/layout_audit.py --region eu). */
    void *m_pcVptr;
#endif
    CBaseModelObj *m_pActor;        /* 4 */
    bool Update();
};

extern void Scene05ResetCloth(const CU::CPtrArray<CClothObj, 4096> &cloth);
extern int _nHitCnt;
extern int _nWeaponHitFrame[6];

bool CScene05::Update()
{
    if (m_nCurrentTick == FR(50))
        Scene05ResetCloth(m_clothArray);
    CBaseScene::Update();
    SetCameraMotion(m_pCameraMotion, m_nCurrentTick);
    if (m_nCurrentTick == FR(_nWeaponHitFrame[_nHitCnt]))
        _nHitCnt++;
    m_pEffect3D->Update();
    m_pEffect2D->Update();
    m_nCurrentTick++;
    return m_pActor->IsMotionPlaying();
}
