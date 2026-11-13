/* StageRender.cpp (namespace SR): stage ground/object DMA chains and the stage setup.
   C++ (cc1plus 2.9, -fno-exceptions); functions keep their mangled names via extern "C". */
#ifndef STAGERENDER_131_H
#define STAGERENDER_131_H

typedef unsigned int U;
typedef unsigned char u_char;

class CTextureManager;

class CCamera {
public:
    char pad0[444];
    float m_near;               /* 0x1bc */
    char pad1c0[12];
    float m_far;                /* 0x1cc */
};

/* old g++ places the vtable pointer after the members of the first polymorphic class (0x4c) */
class CFixModelObj {
public:
    char pad0[68];
    int m_bVisible;             /* 0x44 */
    int m_bChunk;               /* 0x48 */
    virtual ~CFixModelObj();
    virtual U *Render(U *, CTextureManager *);
    virtual U *RenderAlpha(U *, CTextureManager *);
};

extern int g_nStageID, g_bVisible;
extern u_char g_fogColor[3];
extern CFixModelObj *_10CBaseScene$m_stageArray[];
extern CCamera *_13CSceneManager$m_pCamera;
extern CTextureManager *_13CSceneManager$m_pTexManager;
extern "C" {
extern const U FixEngine[], NoLightEngine[];
U *SetupFogColor__2PUPUiUcUcUc(U *, u_char, u_char, u_char);
U *DisableAlphaBlend__2PUPUi(U *);
U *EnableAlphaBlend__2PUPUi(U *);
U *AddChunkNormalPacket__2CSPUiP12CFixModelObj(U *, CFixModelObj *);
}

static inline U *Engine(U *p, const U *engine, U tag) { p[0] = tag; p[1] = (U)engine; p += 2; return p; }

/* VIF/GIF words of one fixed-engine model: MSCAL object pointer, unpack header, end tag */
#define SR_MODEL(p, obj, w2) \
    p[0] = 0x40000004; \
    p[1] = (U)(obj); \
    p += 2; \
    *p++ = (w2); \
    *p++ = 0x6c04000f; \
    p[0] = 0x10000000; \
    p[1] = 0; \
    p += 2; \
    *p++ = 0x14000000; \
    *p++ = 0;

#endif
