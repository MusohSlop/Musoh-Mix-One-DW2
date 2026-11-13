/* scene05.cpp: CScene05::Finish */
class CEffect3D { public: void ClearParticle(); };
class CEffect2D { public: void ClearFrameBuffEffect(); };
class CLocus { public: void DeleteLocus(int); void ClearLocus(); };
namespace SR { void FinishStage(); }
extern void Trace(const char *, ...);

struct SModelHeader {
    char m_pad0[14];
    unsigned short m_nBones;        /* 14 */
};
struct CModelData {
    int m_pad0;
    SModelHeader *m_pHeader;        /* 4 */
};

class CBaseObj {
public:
    char m_pad0[84];
    unsigned short m_nBones;        /* 84 */
    unsigned char m_bVisible;       /* 86 */
    unsigned char m_pad57;
    unsigned char m_bDraw;          /* 88 */
    char m_pad59[3];
    virtual ~CBaseObj();
    void Visible(bool b) { m_bVisible = b; }
};

class CBaseModelObj : public CBaseObj {
public:
    virtual ~CBaseModelObj();
    char m_pad60[180];
    CModelData *m_pModel;           /* 276 */
    int m_pad118;
    bool m_bActive;                 /* 284 */
    void SetActive(bool b) { m_bActive = b; }
    void Enable(bool b) { SetActive(b); m_bDraw = b; }
    void SetModel(CModelData *p) { m_pModel = p; }
};

class CBaseScene {
public:
    static CEffect3D *m_pEffect3D;
    static CEffect2D *m_pEffect2D;
    static CLocus *m_pLocus;
    static CBaseModelObj *m_soldierArray[6];
};

extern CModelData *pModelData[6];

class CScene05 : public CBaseScene {
public:
    CBaseModelObj *m_pActor;        /* 4 */
    void Finish();
};

void CScene05::Finish()
{
    int i;

    m_pActor->Visible(false);
    m_pActor->Enable(false);
    for (i = 0; i < 6; i++) {
        m_soldierArray[i]->Visible(false);
        m_soldierArray[i]->SetModel(pModelData[i]);
        m_soldierArray[i]->Enable(false);
        m_soldierArray[i]->m_nBones = pModelData[i]->m_pHeader->m_nBones;
    }
    m_pEffect3D->ClearParticle();
    m_pLocus->ClearLocus();
    m_pEffect2D->ClearFrameBuffEffect();
    SR::FinishStage();
    Trace("(Scene05::Finish) ... OK\n");
}
