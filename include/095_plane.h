#ifndef PLANE_095_H
#define PLANE_095_H
/* plane.cpp: CEffect3D billboards (planes), sun, lens flare and indelible marks.
   Only the tail of CEffect3D (from 0xcd00) is laid out here. */

extern "C" void sceVu0CopyVector(void *dst, const void *src);

class CBaseModelObj;

struct SIndelible {
    float pos[4];
    float pad10[4];
    float size;                     /* 0x20 */
    float param;                    /* 0x24 */
    unsigned char timer;            /* 0x28 */
    unsigned char pad29[7];
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_effect3d.h"
class CEffect3D {
public:
    struct dw2_E3DToSun m_pad0;     /* PC: its pointers named (dw2_effect3d.h) */
    float m_SunPos[4] __attribute__((aligned(16)));     /* 0xcd00 */
    float m_pad_cd10[4];
    float m_fSunSize;               /* 0xcd20 */
    float m_pad_cd24[3];
    int m_nSunDisp;                 /* 0xcd30 */
    int m_nLenzNum;                 /* 0xcd34 */
    CBaseModelObj *m_pLenzObj[10];  /* 0xcd38 */
    unsigned char m_LenzFlag[10];   /* 0xcd60 */
    unsigned char m_SunColor[4];    /* 0xcd6a */
    unsigned char m_pad_cd6e[2];
    int m_nIndelibleNum;            /* 0xcd70 */
    unsigned char m_IndelibleFlag[20];  /* 0xcd74 */
    unsigned char m_pad_cd88[8];
    DW2_E3D_A16(cd90);
    SIndelible m_Indelible[20];     /* 0xcd90 */

    void SetSunDisp(int disp);
    void SetSunColor(unsigned char *color);
    void SetObjectForLenzflare(CBaseModelObj *obj, unsigned char flag);
    int CheckLenzFlareDisp(float *position, int *x, int *y);
    void CreateSun(float *pos);
    void SetIndelible(float *pos, int flag);
    void UpdateIndelible();
};
#else
class CEffect3D {
public:
    unsigned char m_pad0[0xcd00];
    float m_SunPos[4] __attribute__((aligned(16)));     /* 0xcd00 */
    float m_pad_cd10[4];
    float m_fSunSize;               /* 0xcd20 */
    float m_pad_cd24[3];
    int m_nSunDisp;                 /* 0xcd30 */
    int m_nLenzNum;                 /* 0xcd34 */
    CBaseModelObj *m_pLenzObj[10];  /* 0xcd38 */
    unsigned char m_LenzFlag[10];   /* 0xcd60 */
    unsigned char m_SunColor[4];    /* 0xcd6a */
    unsigned char m_pad_cd6e[2];
    int m_nIndelibleNum;            /* 0xcd70 */
    unsigned char m_IndelibleFlag[20];  /* 0xcd74 */
    unsigned char m_pad_cd88[8];
    SIndelible m_Indelible[20];     /* 0xcd90 */

    void SetSunDisp(int disp);
    void SetSunColor(unsigned char *color);
    void SetObjectForLenzflare(CBaseModelObj *obj, unsigned char flag);
    int CheckLenzFlareDisp(float *position, int *x, int *y);
    void CreateSun(float *pos);
    void SetIndelible(float *pos, int flag);
    void UpdateIndelible();
};
#endif
#endif
