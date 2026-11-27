/* scene05.cpp: CScene05::Update */
#include "region.h"
/* Europe (50 Hz): frame numbers x5/6. */
#if DW2_REGION >= DW2_REGION_EU
#define FR(n) ((n) * 5 / 6)
#else
#define FR(n) (n)
#endif
class CMotionData;
class CClothObj;
namespace CU { template <class T, int N> class CPtrArray; }

class CEffect3D {
public:
    char m_pad0[92];
    virtual ~CEffect3D();
    virtual void Update();
};
class CEffect2D {
public:
    char m_pad0[92];
    virtual ~CEffect2D();
    virtual void Update();
};

struct SMotion {
    CMotionData *m_pData;
    int m_nFirst, m_nEnd, m_nCurrent;
    bool IsPlaying() { return m_nCurrent != m_nEnd; }
};

class CBaseModelObj {
public:
    char m_pad0[232];
    SMotion m_motion;               /* 232 */
    bool IsMotionPlaying() { return m_motion.IsPlaying(); }
};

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
