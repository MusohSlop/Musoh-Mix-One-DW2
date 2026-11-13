/* CEulerGlobalInteraction::Calculate(CEulerClothObj &): gravity + wind drag force on every particle.
 * exact-asm (PROCESS.md 3): the particle loop is one hand-scheduled noreorder VU0 block (`addi`
 * counters interleaved with VU ops, `bnez` with the pointer bump in its delay slot, trailing
 * VNOP); it occurs once in game code (config/cop2_census.json). The setup is C. */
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

class CEulerGlobalInteraction {
public:
    void *m_vtable;
    float m_drag;               /* 0x04 */
    float m_dragY;              /* 0x08 */
    float m_pad0c;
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

    sceVu0CopyVector(&wind.x, m_wind);
    coef[0] = m_drag;
    coef[1] = m_dragY;
    coef[2] = 0.0f;
    coef[3] = 0.0f;
    if (s_bUseWorldWind)
        wind = s_vecWorldWind;
    count = obj.m_info->m_count;
    velocity = obj.m_velocity.Data();
    position = obj.m_position.Data();
    force = obj.m_force.Data();
    __asm__ volatile(
        "lqc2 vf29, 0(%4)\n\tlqc2 vf30, 0(%5)\n\tlqc2 vf31, 0(%6)\n\t"
        "lqc2 vf2, 0(%1)\n\tlqc2 vf3, 0(%2)\n\t"
        ".set noreorder\n"
        "1:\n\t"
        "vsub.xyz vf5, vf30, vf2\n\taddi %3, %3, -1\n\t"
        "vmulx.xyz vf7, vf3, vf31x\n\taddi %1, %1, 16\n\t"
        "vnop\n\taddi %2, %2, 16\n\t"
        "vmulaw.xyz ACC, vf29, vf0w\n\tvmul.xyz vf6, vf3, vf5\n\t"
        "vmadday.xyz ACC, vf5, vf31y\n\tvmaddax.xyz ACC, vf7, vf6x\n\t"
        "vmadday.xyz ACC, vf7, vf6y\n\tvmaddz.xyz vf4, vf7, vf6z\n\t"
        "lqc2 vf2, 0(%1)\n\tlqc2 vf3, 0(%2)\n\tsqc2 vf4, 0(%0)\n\t"
        "bnez %3, 1b\n\taddi %0, %0, 16\n\t"
        "vnop\n\t"
        ".set reorder"
        : : "r"(force), "r"(position), "r"(velocity), "r"(count),
            "r"(m_gravity), "r"(&wind), "r"(coef) : "memory");
}
