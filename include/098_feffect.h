#ifndef FEFFECT_098_H
#define FEFFECT_098_H
/* feffect.cpp: 2D screen effects (frame buffer save/load/scale/shake/defocus, fades). */

class CEffect2D {
public:
    unsigned char m_pad0[0x60];
    unsigned char m_aFBType[4];     /* 0x60 */
    int m_aFBParam[5];              /* 0x64 */
    unsigned char m_LoadColor[4];   /* 0x78: r, g, b, a */
    unsigned char m_pad7c[3];
    unsigned char m_Flash;          /* 0x7f */
    int m_nScaleNum;                /* 0x80 */
    int m_nFade;                    /* 0x84 */
    int m_nFadeType;                /* 0x88 */

    void SetFrameBuffEffectInfo(unsigned char no, unsigned char type, int param);
    void SetLoadColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    void SetScaleNum(int num);
    void SetFlash();
    void SetFade(int type);
    void ClearFade();
    unsigned int *SetZTestGSReg(unsigned int *pkt);
    unsigned int *ResetZTestGSReg(unsigned int *pkt);
    unsigned int *SetAlphaGSReg(unsigned int *pkt);
    unsigned int *ResetAlphaGSReg(unsigned int *pkt);
    unsigned int *SetFrameBuffGSReg(unsigned int *pkt);
    unsigned int *ResetFrameBuffGSReg(unsigned int *pkt);
};

typedef unsigned long long u64;

extern int _nHalfOffset;
extern int _nActiveBuff;
#endif
