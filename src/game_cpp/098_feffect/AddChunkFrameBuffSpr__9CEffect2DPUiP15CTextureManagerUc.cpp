#include "098_feffect.h"
#include "region.h"

/* EU (SLES_500.57): the effect globals are set from the display size first (CEffect2D::Init, EU-only),
   and the strip copy reads the 3-frame PAL save buffer. */
#if DW2_REGION >= DW2_REGION_EU
#define FEFFECT_SAVEBUFF 0x1e0000
extern "C" void Init__9CEffect2D(CEffect2D *self);
#else
#define FEFFECT_SAVEBUFF 0x1a4000
#endif

unsigned int *CEffect2D::AddChunkFrameBuffSpr(unsigned int *pkt, CTextureManager *tex, unsigned char no)
{
    unsigned char col[4];
    int a;

#if DW2_REGION >= DW2_REGION_EU
    Init__9CEffect2D(this);
#endif
    pkt = SetFrameBuffGSReg(pkt);
    switch (m_aFBType[no]) {
    case 1:
        pkt = AddFrameBuffEffectShake(pkt);
        break;
    case 2:
        pkt = AddFrameBuffEffectScale(pkt);
        break;
    case 3:
        pkt = AddFrameBuffEffectSave(pkt);
        break;
    case 4:
        pkt = AddFrameBuffEffectLoad(pkt);
        break;
    case 5:
        pkt = AddFrameBuffEffectDefocus(pkt);
        break;
    case 6:
        pkt = AddFrameBuffEffectSave(pkt);
        pkt = AddStripSpr(pkt, FEFFECT_SAVEBUFF);
        break;
    }
    if (m_Flash && no == 3) {
        pkt = SetAlphaGSReg(pkt);
        pkt = tex->AddChunk(pkt, 4, 0);
        pkt = AddNormalSpr(pkt, m_Color2, 1);
        pkt = ResetAlphaGSReg(pkt);
    }
    if (m_nFade >= 0 && no == 3) {
        switch (m_nFadeType) {
        case 0:
            col[2] = 248;
            col[1] = 248;
            col[0] = 248;
            col[3] = m_nFade > 128 ? 255 : m_nFade;
            break;
        case 1:
            col[2] = 255;
            col[1] = 255;
            col[0] = 255;
            a = 128 - m_nFade;
            if (a > 128) {
                col[3] = 255;
            } else {
                if (a < 0)
                    a = 0;
                col[3] = a;
            }
            break;
        case 2:
            col[2] = 0;
            col[1] = 0;
            col[0] = 0;
            col[3] = m_nFade > 128 ? 255 : m_nFade;
            break;
        case 3:
            col[2] = 0;
            col[1] = 0;
            col[0] = 0;
            col[3] = 128 - m_nFade < 0 ? 0 : 128 - m_nFade;
            break;
        case 4:
            col[2] = m_nFade;
            col[1] = m_nFade;
            col[0] = m_nFade;
            col[3] = 255;
            break;
        }
        pkt = SetZTestGSReg(pkt);
        pkt = AddNormalSpr(pkt, col, 0);
        pkt = ResetZTestGSReg(pkt);
    }
    pkt = ResetFrameBuffGSReg(pkt);
    pkt = SetZTestGSReg(pkt);
    pkt = AddMaskSpr(pkt);
    return ResetZTestGSReg(pkt);
}
