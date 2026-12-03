#ifndef FEFFECT_098_H
#define FEFFECT_098_H
/* feffect.cpp: 2D screen effects (frame buffer save/load/scale/shake/defocus, fades). */
#include "region.h"

/* Rows of CEffect2D::m_aDefocus: SLUS_200.79 has 17 (ClearFrameBuffEffect loops to 17 and
   CBaseScene::Create allocates 0x510 bytes); SLPM_620.05 has 33 (object size 0x950). */
#if DW2_REGION >= DW2_REGION_US
#define CEFFECT2D_DEFOCUS_ROWS 17
#else
#define CEFFECT2D_DEFOCUS_ROWS 33
#endif

class CTextureManager {
public:
    unsigned int *AddChunk(unsigned int *pkt, int no, int flag);
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CEffect2D { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    unsigned char m_pad0[92]; void *dw2_p5c;
    char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char m_aFBType[4];     /* 0x60 */
    int m_aFBParam[4];              /* 0x64 */
    int m_nFrame;                   /* 0x74 */
    unsigned char m_LoadColor[4];   /* 0x78: r, g, b, a */
    unsigned char m_Color2[3];      /* 0x7c: flash colour; m_Flash is its alpha */
    unsigned char m_Flash;          /* 0x7f */
    int m_nScaleNum;                /* 0x80 */
    int m_nFade;                    /* 0x84 */
    int m_nFadeType;                /* 0x88 */
    float m_aDefocus[CEFFECT2D_DEFOCUS_ROWS][17]; /* 0x8c: random offsets 0..7 */

    void SetFrameBuffEffectInfo(unsigned char no, unsigned char type, int param);
    void SetLoadColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    void SetScaleNum(int num);
    void SetFlash();
    void Update();
    void ClearFrameBuffEffect();
    unsigned int *AddFrameBuffEffectShake(unsigned int *pkt);
    unsigned int *AddFrameBuffEffectScale(unsigned int *pkt);
    unsigned int *AddFrameBuffEffectDefocus(unsigned int *pkt);
    unsigned int *AddNormalSpr(unsigned int *pkt, unsigned char *rgba, int blend);
    unsigned int *AddMaskSpr(unsigned int *pkt);
    unsigned int *AddStripSpr(unsigned int *pkt, unsigned int addr);
    unsigned int *AddChunkFrameBuffSpr(unsigned int *pkt, CTextureManager *tex, unsigned char no);
    void SetFade(int type);
    void ClearFade();
    unsigned int *SetZTestGSReg(unsigned int *pkt);
    unsigned int *ResetZTestGSReg(unsigned int *pkt);
    unsigned int *SetAlphaGSReg(unsigned int *pkt);
    unsigned int *ResetAlphaGSReg(unsigned int *pkt);
    unsigned int *SetFrameBuffGSReg(unsigned int *pkt);
    unsigned int *ResetFrameBuffGSReg(unsigned int *pkt);
    unsigned int *ChangeFrameBuff(unsigned int *pkt, unsigned int addr);
    unsigned int *SetFrameBuffTexReg(unsigned int *pkt, unsigned int addr);
    unsigned int *SetFrameBuffSpr(unsigned int *pkt, unsigned int addr, int x0, int y0, int x1, int y1,
                                  unsigned int h, unsigned int alpha);
    unsigned int *AddFrameBuffEffectLoad(unsigned int *pkt);
    unsigned int *AddFrameBuffEffectSave(unsigned int *pkt);
};
#else
class CEffect2D {
public:
    unsigned char m_pad0[0x60];
    unsigned char m_aFBType[4];     /* 0x60 */
    int m_aFBParam[4];              /* 0x64 */
    int m_nFrame;                   /* 0x74 */
    unsigned char m_LoadColor[4];   /* 0x78: r, g, b, a */
    unsigned char m_Color2[3];      /* 0x7c: flash colour; m_Flash is its alpha */
    unsigned char m_Flash;          /* 0x7f */
    int m_nScaleNum;                /* 0x80 */
    int m_nFade;                    /* 0x84 */
    int m_nFadeType;                /* 0x88 */
    float m_aDefocus[CEFFECT2D_DEFOCUS_ROWS][17]; /* 0x8c: random offsets 0..7 */

    void SetFrameBuffEffectInfo(unsigned char no, unsigned char type, int param);
    void SetLoadColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    void SetScaleNum(int num);
    void SetFlash();
    void Update();
    void ClearFrameBuffEffect();
    unsigned int *AddFrameBuffEffectShake(unsigned int *pkt);
    unsigned int *AddFrameBuffEffectScale(unsigned int *pkt);
    unsigned int *AddFrameBuffEffectDefocus(unsigned int *pkt);
    unsigned int *AddNormalSpr(unsigned int *pkt, unsigned char *rgba, int blend);
    unsigned int *AddMaskSpr(unsigned int *pkt);
    unsigned int *AddStripSpr(unsigned int *pkt, unsigned int addr);
    unsigned int *AddChunkFrameBuffSpr(unsigned int *pkt, CTextureManager *tex, unsigned char no);
    void SetFade(int type);
    void ClearFade();
    unsigned int *SetZTestGSReg(unsigned int *pkt);
    unsigned int *ResetZTestGSReg(unsigned int *pkt);
    unsigned int *SetAlphaGSReg(unsigned int *pkt);
    unsigned int *ResetAlphaGSReg(unsigned int *pkt);
    unsigned int *SetFrameBuffGSReg(unsigned int *pkt);
    unsigned int *ResetFrameBuffGSReg(unsigned int *pkt);
    unsigned int *ChangeFrameBuff(unsigned int *pkt, unsigned int addr);
    unsigned int *SetFrameBuffTexReg(unsigned int *pkt, unsigned int addr);
    unsigned int *SetFrameBuffSpr(unsigned int *pkt, unsigned int addr, int x0, int y0, int x1, int y1,
                                  unsigned int h, unsigned int alpha);
    unsigned int *AddFrameBuffEffectLoad(unsigned int *pkt);
    unsigned int *AddFrameBuffEffectSave(unsigned int *pkt);
};
#endif

typedef unsigned long long u64;

#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))

struct CDisplayInfo {
    unsigned int width;
    unsigned int height;
    int pad8[3];
    float fHeight;                  /* 0x14 */
};
extern CDisplayInfo *g_pDisplayInfo;

extern "C" int rand(void);
extern unsigned int uiUV[4];        /* u0, v0, u1, v1 */
extern unsigned int uiBordPos[4];   /* x0, y0, x1, y1 */
extern unsigned char vcRgba[4];
extern unsigned int uiFlushUV[2][2];
extern unsigned int uiMaskTop[2][2];
extern unsigned int uiMaskBottom[2][2];
extern int _nHalfOffset;
extern int _nActiveBuff;
#endif
