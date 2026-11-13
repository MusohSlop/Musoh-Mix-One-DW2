/* CVector3N::MulAdd(float s, const CVector3N &v): this[i].xyz += s * v[i].xyz for every element.
 * exact-asm (PROCESS.md 3, whole-function asm): the original body is one hand-scheduled noreorder
 * VU0 block, a software-pipelined loop (`addi`, `bne $zero,a2`, sqc2 trailing two elements, ctc2
 * of s into the I register) with its own early return; GCC emits none of this. The function
 * epilogue `jr ra` is the compiler's, with the last SQC2 moved into its delay slot by the assembler. */
class CVector3N {
public:
    float (*m_data)[4];
    int m_capacity;
    int m_count;
    void MulAdd(float s, const CVector3N &v);
};

void CVector3N::MulAdd(float s, const CVector3N &v)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lw $6, 8(%0)\n\t"
        "mfc1 $7, %2\n\t"
        "sltiu $2, $6, 2\n\t"
        "bnez $2, 2f\n\t"
        "lw $3, 0(%0)\n\t"
        "lw $2, 0(%1)\n\t"
        "vmove.xyzw vf3, vf0\n\t"
        "ctc2 $7, $vi21\n\t"
        "addi $6, $6, -1\n\t"
        "lqc2 vf1, 0($3)\n\t"
        "addi $3, $3, 16\n\t"
        "lqc2 vf2, 0($2)\n\t"
        "addi $2, $2, 16\n\t"
        "vadda.xyz ACC, vf1, vf0\n\t"
        "vmaddi.xyz vf3, vf2, I\n"
        "1:\n\t"
        "addi $6, $6, -1\n\t"
        "lqc2 vf1, 0($3)\n\t"
        "addi $3, $3, 16\n\t"
        "lqc2 vf2, 0($2)\n\t"
        "addi $2, $2, 16\n\t"
        "vadda.xyz ACC, vf1, vf0\n\t"
        "sqc2 vf3, -32($3)\n\t"
        "bne $0, $6, 1b\n\t"
        "vmaddi.xyz vf3, vf2, I\n\t"
        "jr $31\n\t"
        "sqc2 vf3, -16($3)\n"
        "2:\n\t"
        ".set reorder\n\t"
        "lw $2, 0(%1)\n\t"
        "ctc2 $7, $vi21\n\t"
        "lqc2 vf1, 0($3)\n\t"
        "lqc2 vf2, 0($2)\n\t"
        "vadda.xyz ACC, vf1, vf0\n\t"
        "vmaddi.xyz vf1, vf2, I\n\t"
        "sqc2 vf1, 0($3)"
        : : "r"(this), "r"(&v), "f"(s) : "$2", "$3", "$6", "$7", "memory");
}
