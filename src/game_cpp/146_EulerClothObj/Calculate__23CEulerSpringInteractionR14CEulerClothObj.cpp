/* CEulerSpringInteraction::Calculate(CEulerClothObj &): damped spring force between two particles.
 * The VU0 block is the EE_VU0_EULER_SPRING primitive (include/ee_macros.h, wave 6 big2). */
#include "ee_macros.h"

struct CVector {
    float x, y, z, w;
} __attribute__((aligned(16)));

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CVector4Array {           /* PC: the end pointer at 0x04 and the count at 0x08 (141_ClothObj.h) */
public:
    CVector *m_data, *m_end;
    int m_count;
    CVector *Data() { return m_data; }
};
#else
class CVector4Array {
public:
    CVector *m_data;
    int m_count, m_max;
    CVector *Data() { return m_data; }
};
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CEulerClothObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
    char m_pad0000[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_m_pad0000_4068[4]; void *dw2_p406c[4098]; char dw2_m_pad0000_8074[4]; void *dw2_p8078[2];
    CVector4Array m_position;   /* 0x8080 */
    CVector4Array m_normal;     /* 0x808c */
    CVector4Array m_velocity;   /* 0x8098 */
    char m_pad80a4[20]; void *dw2_p80b8[4096]; char dw2_m_pad80a4_c0b8[4]; void *dw2_pc0bc[2]; char dw2_m_pad80a4_c0c4[12];
    char dw2_ac0d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    CVector4Array m_force;      /* 0xc0d0 */
};
#else
class CEulerClothObj {
public:
    char m_pad0000[0x8080];
    CVector4Array m_position;   /* 0x8080 */
    CVector4Array m_normal;     /* 0x808c */
    CVector4Array m_velocity;   /* 0x8098 */
    char m_pad80a4[0xc0d0 - 0x80a4];
    CVector4Array m_force;      /* 0xc0d0 */
};
#endif

class CEulerSpringInteraction {
public:
    void *m_vtable;
    unsigned int m_first;       /* 0x04 */
    unsigned int m_second;      /* 0x08 */
    float m_stiffness;          /* 0x0c */
    float m_damping;            /* 0x10 */
    float m_length;             /* 0x14 */
    void Calculate(CEulerClothObj &obj);
};

void CEulerSpringInteraction::Calculate(CEulerClothObj &obj)
{
    float coef[4] __attribute__((aligned(16)));

    coef[0] = -m_length;
    coef[1] = m_stiffness;
    coef[2] = m_damping;
    coef[3] = -1.0f;
    CVector *position0 = &obj.m_position.Data()[m_first];
    CVector *position1 = &obj.m_position.Data()[m_second];
    CVector *velocity0 = &obj.m_velocity.Data()[m_first];
    CVector *velocity1 = &obj.m_velocity.Data()[m_second];
    CVector *force0 = &obj.m_force.Data()[m_first];
    CVector *force1 = &obj.m_force.Data()[m_second];
    EE_VU0_EULER_SPRING(position0, position1, velocity0, velocity1, coef, force0, force1, 1.0f);
}
