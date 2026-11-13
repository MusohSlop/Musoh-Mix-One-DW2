/* CCollisionObject::vu0LoadMatrix(): load the current/previous matrix pairs into VF10..VF28.
 * exact-asm (PROCESS.md 3): the VU0 part is one hand-written block of 19 LQC2s from five
 * matrices into VF10..VF28 (last row of the fifth matrix omitted); the sequence occurs in no
 * other function (config/cop2_census.json), so it is not an ee_macros.h primitive. Only the
 * five row pointers are C. */
typedef float CMatrix44[4][4] __attribute__((aligned(16)));

class CCollisionObject {
public:
    CMatrix44 m_local[2];       /* 0x000 */
    char m_pad080[0x80];
    CMatrix44 m_world[2];       /* 0x100 */
    CMatrix44 m_inverse[2];     /* 0x180 */
    char m_pad200[0x44];
    int m_current;              /* 0x244 */
    void vu0LoadMatrix();
};

void CCollisionObject::vu0LoadMatrix()
{
    int cur = m_current;
    int prev = cur ^ 1;
    __asm__ volatile(
        "lqc2 vf10, 0(%0)\n\tlqc2 vf11, 16(%0)\n\tlqc2 vf12, 32(%0)\n\tlqc2 vf13, 48(%0)\n\t"
        "lqc2 vf14, 0(%1)\n\tlqc2 vf15, 16(%1)\n\tlqc2 vf16, 32(%1)\n\tlqc2 vf17, 48(%1)\n\t"
        "lqc2 vf18, 0(%2)\n\tlqc2 vf19, 16(%2)\n\tlqc2 vf20, 32(%2)\n\tlqc2 vf21, 48(%2)\n\t"
        "lqc2 vf22, 0(%3)\n\tlqc2 vf23, 16(%3)\n\tlqc2 vf24, 32(%3)\n\tlqc2 vf25, 48(%3)\n\t"
        "lqc2 vf26, 0(%4)\n\tlqc2 vf27, 16(%4)\n\tlqc2 vf28, 32(%4)"
        : : "r"(m_inverse[cur]), "r"(m_world[cur]), "r"(m_inverse[prev]), "r"(m_world[prev]),
            "r"(m_local[cur]) : "memory");
}
