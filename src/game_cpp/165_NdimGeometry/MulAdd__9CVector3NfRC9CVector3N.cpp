#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: CVector3N::MulAdd as the PS2 block computes it, on port/include/dw2_vu0.h: for every vector,
   ACC = this[i] + VF0 (xyz), this[i].xyz = ACC + other[i] * I with I = scale. As in the original a
   count below 2 (also 0) processes exactly one vector; the software pipeline order is kept. The
   symbol is the GCC 2.9 mangled name, as the other sources call it. */
#include "dw2_vu0.h"
extern "C" void MulAdd__9CVector3NfRC9CVector3N(void *self, float scale, const void *other)
{
    unsigned int count = *(unsigned int *)((char *)self + 8);
    char *p = *(char **)self;
    char *q = *(char *const *)other;
    dw2_ctc2(21, dw2_fbits(scale));
    if (count < 2) {
        dw2_vf_load(1, p);
        dw2_vf_load(2, q);
        dw2_vu_fmac(DW2_VU_ADD, 14, DW2_ACC, 1, 0, DW2_BC_VEC);
        dw2_vu_fmac(DW2_VU_MADD, 14, 1, 2, 0, DW2_BC_I);
        dw2_vf_store(1, p);
        return;
    }
    dw2_vu_move(15, 3, 0, 0);
    count--;
    dw2_vf_load(1, p);
    p += 16;
    dw2_vf_load(2, q);
    q += 16;
    dw2_vu_fmac(DW2_VU_ADD, 14, DW2_ACC, 1, 0, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_MADD, 14, 3, 2, 0, DW2_BC_I);
    for (;;) {
        int taken;
        count--;
        dw2_vf_load(1, p);
        p += 16;
        dw2_vf_load(2, q);
        q += 16;
        dw2_vu_fmac(DW2_VU_ADD, 14, DW2_ACC, 1, 0, DW2_BC_VEC);
        dw2_vf_store(3, p - 32);
        taken = count != 0;
        dw2_vu_fmac(DW2_VU_MADD, 14, 3, 2, 0, DW2_BC_I);
        if (!taken)
            break;
    }
    dw2_vf_store(3, p - 16);
}
#else /* PS2 */
/* NdimGeometry.cpp: CVector3N::MulAdd(float, const CVector3N &)  (this += scale * other, n vectors)
 *
 * Whole-function asm (docs/PROCESS.md 3, tier exact-asm). Evidence that the original body is one
 * hand-scheduled inline-asm block and not compiler output:
 *   - `addi` (trapping add) for every pointer/counter step; EE GCC 2.9 only emits `addiu`;
 *   - `bne $zero, $a2` with the zero register as first operand (GCC writes `bnez a2` / `bne a2,$0`);
 *   - a software-pipelined VU0 loop (vadda/vmaddi with the store of the previous result in the
 *     loop, prologue and epilogue copies), all delay slots filled by hand, no frame, two `jr ra`;
 *   - the scale factor is passed to VU0 through `ctc2 $a3, $vi21` (I register), which no
 *     compiler pattern produces.
 * Layout used: CVector3N { float (*m_pData)[4]; int pad; unsigned int m_nCount; }.
 */
__asm__(
"	.text\n"
"	.align	3\n"
"	.globl	MulAdd__9CVector3NfRC9CVector3N\n"
"	.type	MulAdd__9CVector3NfRC9CVector3N,@function\n"
"	.ent	MulAdd__9CVector3NfRC9CVector3N\n"
"MulAdd__9CVector3NfRC9CVector3N:\n"
"	.set	push\n"
"	.set	noreorder\n"
"	.set	noat\n"
"	lw	$6, 8($4)\n"
"	mfc1	$7, $f12\n"
"	sltiu	$2, $6, 2\n"
"	bne	$2, $0, 2f\n"
"	lw	$3, 0($4)\n"
"	lw	$2, 0($5)\n"
"	vmove.xyzw	vf3, vf0\n"
"	ctc2	$7, $vi21\n"
"	addi	$6, $6, -1\n"
"	lqc2	vf1, 0($3)\n"
"	addi	$3, $3, 16\n"
"	lqc2	vf2, 0($2)\n"
"	addi	$2, $2, 16\n"
"	vadda.xyz	ACC, vf1, vf0\n"
"	vmaddi.xyz	vf3, vf2, I\n"
"1:\n"
"	addi	$6, $6, -1\n"
"	lqc2	vf1, 0($3)\n"
"	addi	$3, $3, 16\n"
"	lqc2	vf2, 0($2)\n"
"	addi	$2, $2, 16\n"
"	vadda.xyz	ACC, vf1, vf0\n"
"	sqc2	vf3, -32($3)\n"
"	bne	$0, $6, 1b\n"
"	vmaddi.xyz	vf3, vf2, I\n"
"	jr	$31\n"
"	sqc2	vf3, -16($3)\n"
"2:\n"
"	lw	$2, 0($5)\n"
"	ctc2	$7, $vi21\n"
"	lqc2	vf1, 0($3)\n"
"	lqc2	vf2, 0($2)\n"
"	vadda.xyz	ACC, vf1, vf0\n"
"	vmaddi.xyz	vf1, vf2, I\n"
"	jr	$31\n"
"	sqc2	vf1, 0($3)\n"
"	.set	pop\n"
"	.end	MulAdd__9CVector3NfRC9CVector3N\n"
"	.size	MulAdd__9CVector3NfRC9CVector3N, .-MulAdd__9CVector3NfRC9CVector3N\n"
);
#endif /* PS2 */
