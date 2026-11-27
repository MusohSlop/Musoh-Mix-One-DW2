#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: the same VU0/MMI sequence on port/include/dw2_vu0.h. The PS2 loop rotates the two
   |difference| qwords left by one word `rot` times with PROT3W (the beqz/j loop: test first, then
   rotate and count down in the jump's delay slot). */
#include "dw2_vu0.h"
namespace CS {
struct SNode;
void InterpolateNode(SNode *out, SNode *a, SNode *b, float t, int rot);
}

void CS::InterpolateNode(SNode *out, SNode *a, SNode *b, float t, int rot)
{
    char *pa = (char *)a, *pb = (char *)b, *po = (char *)out;
    dw2_vf_load(10, pa + 32);
    dw2_vf_load(11, pb + 32);
    dw2_vf_load(23, pa + 0);
    dw2_vf_load(24, pa + 16);
    dw2_vf_load(27, pb + 0);
    dw2_vf_load(28, pb + 16);
    dw2_vu_fmac(DW2_VU_SUB, 15, 15, 11, 10, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_SUB, 15, 27, 27, 23, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_SUB, 15, 28, 28, 24, DW2_BC_VEC);
    dw2_gpr_set32(8, dw2_fbits(t));
    dw2_qmtc2(9, &dw2_vu0.gpr[8]);
    dw2_vu_fmac(DW2_VU_MUL, DW2_MASK_W, 12, 10, 9, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_MUL, DW2_MASK_W, 13, 11, 9, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_SUB, 15, 16, 10, 12, DW2_BC_W);
    dw2_vu_fmac(DW2_VU_SUB, 15, 17, 11, 13, DW2_BC_W);
    dw2_vu_abs(15, 16, 16);
    dw2_vu_abs(15, 17, 17);
    dw2_vu0.gpr[9] = dw2_qmfc2(16);
    dw2_vu0.gpr[10] = dw2_qmfc2(17);
    while (rot != 0) {
        dw2_vu0.gpr[9] = dw2_prot3w(dw2_vu0.gpr[9]);
        dw2_vu0.gpr[10] = dw2_prot3w(dw2_vu0.gpr[10]);
        rot--;
    }
    dw2_qmtc2(16, &dw2_vu0.gpr[9]);
    dw2_qmtc2(17, &dw2_vu0.gpr[10]);
    dw2_vu_fmac(DW2_VU_ADD, 14, 18, 17, 16, DW2_BC_VEC);
    dw2_vu_div(16, 0, 18, 0);
    dw2_vu_fmac(DW2_VU_ADD, 15, 20, 0, 0, DW2_BC_Q);
    dw2_vu_abs(DW2_MASK_X, 20, 20);
    dw2_vu_fmac(DW2_VU_MUL, 15, 15, 15, 20, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_MUL, 15, 27, 27, 20, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_MUL, 15, 28, 28, 20, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_ADD, 15, 19, 10, 15, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_ADD, 15, 27, 27, 23, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_ADD, 15, 28, 28, 24, DW2_BC_VEC);
    dw2_vf_store(27, po + 0);
    dw2_vf_store(28, po + 16);
    dw2_vf_store(19, po + 32);
}
#else /* PS2 */
/* CS::InterpolateNode(SNode *out, SNode *a, SNode *b, float t, int rot): blend two shader nodes.
 * exact-asm (PROCESS.md 3, whole-function asm): the original body is one hand-written VU0/MMI
 * block with a noreorder loop (`beqz; nop; prot3w; prot3w; j; addi` plus a padding nop, `addi`
 * that GCC never emits) using fixed t0/t1/t2; it is not compiler code and not a reusable
 * sequence (config/cop2_census.json: one occurrence). */
namespace CS {
struct SNode;
void InterpolateNode(SNode *out, SNode *a, SNode *b, float t, int rot);
}

void CS::InterpolateNode(SNode *out, SNode *a, SNode *b, float t, int rot)
{
    __asm__ volatile(
        "lqc2 vf10, 32(%1)\n\tlqc2 vf11, 32(%2)\n\t"
        "lqc2 vf23, 0(%1)\n\tlqc2 vf24, 16(%1)\n\t"
        "lqc2 vf27, 0(%2)\n\tlqc2 vf28, 16(%2)\n\t"
        "vsub.xyzw vf15, vf11, vf10\n\t"
        "vsub.xyzw vf27, vf27, vf23\n\t"
        "vsub.xyzw vf28, vf28, vf24\n\t"
        "mfc1 $8, %4\n\tqmtc2 $8, vf9\n\t"
        "vmulx.w vf12, vf10, vf9x\n\t"
        "vmulx.w vf13, vf11, vf9x\n\t"
        "vsubw.xyzw vf16, vf10, vf12w\n\t"
        "vsubw.xyzw vf17, vf11, vf13w\n\t"
        "vabs.xyzw vf16, vf16\n\t"
        "vabs.xyzw vf17, vf17\n\t"
        "qmfc2 $9, vf16\n\tqmfc2 $10, vf17\n\t"
        ".set noreorder\n"
        "1:\n\t"
        "beqz %3, 2f\n\tnop\n\t"
        "prot3w $9, $9\n\tprot3w $10, $10\n\t"
        "j 1b\n\taddi %3, %3, -1\n\tnop\n"
        "2:\n\t"
        ".set reorder\n\t"
        "qmtc2 $9, vf16\n\tqmtc2 $10, vf17\n\t"
        "vadd.xyz vf18, vf17, vf16\n\t"
        "vdiv Q, vf16x, vf18x\n\tvwaitq\n\t"
        "vaddq.xyzw vf20, vf0, Q\n\t"
        "vabs.x vf20, vf20\n\t"
        "vmulx.xyzw vf15, vf15, vf20x\n\t"
        "vmulx.xyzw vf27, vf27, vf20x\n\t"
        "vmulx.xyzw vf28, vf28, vf20x\n\t"
        "vadd.xyzw vf19, vf10, vf15\n\t"
        "vadd.xyzw vf27, vf27, vf23\n\t"
        "vadd.xyzw vf28, vf28, vf24\n\t"
        "sqc2 vf27, 0(%0)\n\tsqc2 vf28, 16(%0)\n\tsqc2 vf19, 32(%0)"
        : : "r"(out), "r"(a), "r"(b), "r"(rot), "f"(t) : "$8", "$9", "$10", "memory");
}
#endif /* PS2 */
