/* CEulerGlobalInteraction::Calculate(CEulerClothObj &): gravity + wind drag force on every particle.
 * The particle loop is the hand-scheduled noreorder block EE_VU0_EULER_GLOBAL_FORCE
 * (include/ee_macros.h, wave 6 big2); the setup is C. The gravity pointer is taken first and the
 * arrays in position, velocity, force order (wave 6 big2b: this order gives the original register choice). */
#include "ee_macros.h"

typedef float Float4[4];

class CVector {
public:
    float x, y, z, w;
    operator Float4 &();
} __attribute__((aligned(8)));

extern "C" void sceVu0CopyVector(float *dst, float *src);

struct CEulerParticleInfo {
    char m_pad00[0x10];
    int m_count;                /* 0x10 */
};

class CVector4Array {
public:
    float (*m_data)[4];
    float (*Data())[4] { return m_data; }
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CEulerClothObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char m_pad0000[92]; void *dw2_p5c;
    char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); CEulerParticleInfo *m_info; /* 0x60 */
    char m_pad0064[0]; void *dw2_p64[4097]; char dw2_m_pad0064_4068[4]; void *dw2_p406c[4098]; char dw2_m_pad0064_8074[4]; void *dw2_p8078[4]; char dw2_m_pad0064_8088[4];
    CVector4Array m_velocity;   /* 0x808c */
    char m_pad8090[0]; void *dw2_p8090; char dw2_m_pad8090_8094[4];
    CVector4Array m_position;   /* 0x8098 */
    char m_pad809c[0]; void *dw2_p809c; char dw2_m_pad809c_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_m_pad809c_80a4[20]; void *dw2_p80b8[4096]; char dw2_m_pad809c_c0b8[4]; void *dw2_pc0bc[2]; char dw2_m_pad809c_c0c4[12];
    char dw2_ac0d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    CVector4Array m_force;      /* 0xc0d0 */
};
#else
class CEulerClothObj {
public:
    char m_pad0000[0x60];
    CEulerParticleInfo *m_info; /* 0x60 */
    char m_pad0064[0x808c - 0x64];
    CVector4Array m_velocity;   /* 0x808c */
    char m_pad8090[0x8098 - 0x8090];
    CVector4Array m_position;   /* 0x8098 */
    char m_pad809c[0xc0d0 - 0x809c];
    CVector4Array m_force;      /* 0xc0d0 */
};
#endif

class CEulerGlobalInteraction {
public:
    void *m_vtable;
    float m_drag;               /* 0x04 */
    float m_dragY;              /* 0x08 */
    float m_pad0c;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));  /* PC: the wind is a 16-aligned CVector (ctor) */
#endif
    CVector m_wind;             /* 0x10 */
    float m_gravity[4] __attribute__((aligned(16)));  /* 0x20 */
    void Calculate(CEulerClothObj &obj);
    static bool s_bUseWorldWind;
    static CVector s_vecWorldWind;
};

void CEulerGlobalInteraction::Calculate(CEulerClothObj &obj)
{
    CVector wind __attribute__((aligned(16)));
    float coef[4] __attribute__((aligned(16)));
    float (*force)[4];
    float (*position)[4];
    float (*velocity)[4];
    int count;
    float *gravity;

    sceVu0CopyVector(&wind.x, m_wind);
    coef[0] = m_drag;
    coef[1] = m_dragY;
    coef[2] = 0.0f;
    coef[3] = 0.0f;
    if (s_bUseWorldWind)
        wind = s_vecWorldWind;
    gravity = m_gravity;
    count = obj.m_info->m_count;
    position = obj.m_position.Data();
    velocity = obj.m_velocity.Data();
    force = obj.m_force.Data();
    EE_VU0_EULER_GLOBAL_FORCE(force, position, velocity, count, gravity, &wind, coef);
}
