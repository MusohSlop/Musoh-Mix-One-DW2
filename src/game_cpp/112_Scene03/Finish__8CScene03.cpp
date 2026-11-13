/* scene03.cpp: CScene03::Finish */
class CEffect3D { public: void ClearParticle(); };
class CEffect2D { public: void ClearFrameBuffEffect(); };
class CLocus { public: void DeleteLocus(int); void ClearLocus(); };
namespace SR { void FinishStage(); }
extern void Trace(const char *, ...);

class CBaseObj {
public:
    char m_pad0[86];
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
    char m_pad60[188];
    bool m_bActive;                 /* 284 */
    void SetActive(bool b) { m_bActive = b; }
    void Enable(bool b) { SetActive(b); m_bDraw = b; }
};

class CBaseScene {
public:
    static CEffect3D *m_pEffect3D;
    static CEffect2D *m_pEffect2D;
    static CLocus *m_pLocus;
};

class CScene03 : public CBaseScene {
public:
    int m_nMode;                    /* 4 */
    int m_pad8[5];
    CBaseModelObj *m_pActor[2];     /* 28 */
    void Finish();
};

void CScene03::Finish()
{
    m_pActor[0]->Visible(false);
    m_pActor[0]->Enable(false);
    m_pActor[1]->Visible(false);
    m_pActor[1]->Enable(false);
    m_nMode = 0;
    m_pEffect3D->ClearParticle();
    m_pLocus->DeleteLocus(0);
    m_pLocus->ClearLocus();
    m_pEffect2D->ClearFrameBuffEffect();
    SR::FinishStage();
    Trace("(Scene03::Finish) ... OK\n");
}
