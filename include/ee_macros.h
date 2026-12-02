#ifndef DW2_EE_MACROS_H
#define DW2_EE_MACROS_H
#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC build: the primitives in plain C where nothing reads the VU0 state they leave (port/include/
   ee_macros_native.h), the others replayed in C on the VU0/EE state of port/include/dw2_vu0.h, generated from
   this file by tools/pc_port/ee_macros_pc.py (ee_macros_native.h includes it). */
#include "ee_macros_native.h"
#else /* PS2 */
/*
 * Shared EE / VU0 macro-mode primitives for the `exact-macro` tier (docs/PROCESS.md 2-3).
 *
 * This is the ONLY place inline assembly may appear in game sources. Each primitive models
 * one instruction sequence that EE GCC 2.9 cannot produce from C (a VU0 macro-mode op, a
 * COP2 move, a 128-bit load/store/copy in a fixed register). No primitive contains branches,
 * NOPs, returns, .word or byte emission, and none is function-sized.
 *
 * Fixed registers: EE GCC 2.9 never allocates VU0 registers (VF/VI/Q/ACC), so those are
 * always named explicitly. A fixed EE GPR appears only where the original .text uses that
 * same GPR for that primitive at every occurrence in game code; the count is recorded with
 * each primitive. "Occurrences" are matches of the primitive's emitted instruction sequence
 * inside unmatched game_c/game_cpp functions of the original SLPM_620.05 .text
 * (config/cop2_census.json -> ee_macros.<name>.occurrences, written by tools/cop2_census.py,
 * which compiles the probe functions at the end of this file to obtain each sequence).
 *
 * The bodies are kept byte-for-byte equivalent (asm text, constraints, clobbers) to the
 * SDK-assisted helpers whose matches they reproduce (artifacts/sdk_assisted/...); changing
 * any constraint or clobber changes scheduling, so every edit must be followed by
 * tools/rebuild_sdk_assisted.py and a review by root.
 *
 * Usage: sources are preprocessed with `cpp -P -undef -nostdinc -Iinclude` (tools/cc.py).
 * These are reconstructions in the style of Sony libvu0 macros, not authenticated SDK source.
 */

typedef unsigned int ee_u128 __attribute__((mode(TI)));

/* ------------------------------------------------------------------------------------------
 * 128-bit copies through EE GPR t0 ($8)
 *
 * Evidence: in unmatched game code 408 of the 473 `lq` instructions load t0; 377 are
 * `lq t0,X(rA)` immediately followed by `sq t0,Y(rB)`, and 22 more are `lq t0` / branch or
 * call / `sq t0` in the delay slot. Exact C-only code never shows this: its 16 compiler-made
 * `lq`s use a1/a2/a3/t4..t7/t0 as allocated (struct copies). The fixed t0 is therefore the
 * copy macro's own register, as in an SDK macro, not an allocation fix.
 * ------------------------------------------------------------------------------------------ */

/* ee_copy16: aligned 16-byte copy as one indivisible pair.
   Models: lq t0,0(src) ; sq t0,0(dst)   (377 adjacent occurrences; census total 399
   including the 22 delay-slot cases, which ee_copy16_split models)
   Source: artifacts/sdk_assisted/.../sdk_copy.h (unchanged body). */
static __inline__ void ee_copy16(void *destination, const void *source)
{
    __asm__ volatile (
        "lq $8, 0(%1)\n\t"
        "sq $8, 0(%0)"
        : : "r" (destination), "r" (source) : "$8", "memory");
}

/* ee_copy16_nomem: ee_copy16 without the "memory" clobber (Daniel, 11-19 16:11Z). The clobber emits
   (clobber (mem:BLK)), which makes postreload reload_cse forget register copies of stack slots; the original
   keeps them (set_minimap_unit_map: daddu a2,v1,zero, not lw a2,184(sp)). Same instruction text. Use only
   where it gives a byte MATCH; the functions stay in the exact-macro tier. */
static __inline__ void ee_copy16_nomem(void *destination, const void *source)
{
    __asm__ volatile (
        "lq $8, 0(%1)\n\t"
        "sq $8, 0(%0)"
        : : "r" (destination), "r" (source) : "$8");
}

/* ee_copy16_split: aligned 16-byte copy whose store is an ordinary compiler-visible TImode
   store of t0, so GCC may place it in a branch/call delay slot.
   Models: lq t0,0(src) ... sq t0,0(dst)   (22 occurrences with the sq in a delay slot:
   GetView*, get_light_*, GetAmbient, init_charge*, init_sibuki, RideHorse, ...; all t0).
   Only the load is asm; the register binding is the same t0 as ee_copy16.
   Source: slot-B/registercopy/sdk_copy_asm_load_barrier_native_store.h (unchanged body). */
static __inline__ void ee_copy16_split(void *destination, const void *source)
{
    register ee_u128 value __asm__("$8");
    __asm__ volatile("lq %0, 0(%1)" : "=&r"(value) : "r"(source) : "memory");
    *(ee_u128 *)destination = value;
}

/* ------------------------------------------------------------------------------------------
 * VU0 macro-mode vector arithmetic (VF scratch registers are fixed by the original code)
 * ------------------------------------------------------------------------------------------ */

/* ee_vsub_xyzw: out = left - right, four lanes; in-place operands allowed.
   Models: lqc2 vf4,0(l) ; lqc2 vf5,0(r) ; vsub.xyzw vf6,vf4,vf5 ; sqc2 vf6,0(out)
   Evidence: 155 occurrences in unmatched game code. */
static __inline__ void ee_vsub_xyzw(void *out, const void *left, const void *right)
{
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvsub.xyzw vf6, vf4, vf5\n\tsqc2 vf6, 0(%0)"
        : : "r"(out), "r"(left), "r"(right) : "memory");
}

/* ee_vadd_xyzw: out = left + right, four lanes; in-place operands allowed.
   Models: lqc2 vf4,0(l) ; lqc2 vf5,0(r) ; vadd.xyzw vf6,vf4,vf5 ; sqc2 vf6,0(out)
   Evidence: 153 occurrences. */
static __inline__ void ee_vadd_xyzw(void *out, const void *left, const void *right)
{
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvadd.xyzw vf6, vf4, vf5\n\tsqc2 vf6, 0(%0)"
        : : "r"(out), "r"(left), "r"(right) : "memory");
}

/* ee_vadd_xyzw_nomem: ee_vadd_xyzw without the "memory" clobber (same reason and rule as ee_copy16_nomem):
   the clobber makes postreload reload_cse forget a register copy of a stack slot; _SetDispPosAll2 keeps
   daddu s6,a0 for the spilled &projected. Same instruction text. Use only where it gives a byte MATCH. */
static __inline__ void ee_vadd_xyzw_nomem(void *out, const void *left, const void *right)
{
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvadd.xyzw vf6, vf4, vf5\n\tsqc2 vf6, 0(%0)"
        : : "r"(out), "r"(left), "r"(right));
}

/* ee_vadd_inplace_xyzw_wait: add a four-lane vector to aligned destination.
   Models lqc2 vf1,dst; lqc2 vf2,addend; vadd.xyzw vf1,vf1,vf2;
   vnop x3; sqc2 vf1,dst. The waits belong to this original VU pipeline form.
   Evidence: the sole in-place occurrence of this seven-instruction sequence
   in .text is MoveArrow 0x2554a4..0x2554bc. GPR addresses remain compiler allocated;
   VF1/VF2 are scratch, both inputs are read before the 16-byte result is stored. */
static __inline__ void ee_vadd_inplace_xyzw_wait(void *destination, const void *addend)
{
    __asm__ volatile("lqc2 vf1, 0(%0)\n\tlqc2 vf2, 0(%1)\n\tvadd.xyzw vf1, vf1, vf2\n\t"
        "vnop\n\tvnop\n\tvnop\n\tsqc2 vf1, 0(%0)"
        : : "r"(destination), "r"(addend) : "memory");
}

/* ee_vadd_clamp02: out = clamp(left + right, 0, 2) per lane (VF0 = (0,0,0,1)).
   Models: lqc2 vf4 ; lqc2 vf5 ; vadd.xyzw vf6,vf4,vf5 ; vadd.xyzw vf2,vf0,vf0 ;
           vmaxx.xyzw vf6,vf6,vf0x ; vminiw.xyzw vf6,vf6,vf2w ; sqc2 vf6
   Evidence: 5 occurrences (incdec_light_cof family), identical registers. */
static __inline__ void ee_vadd_clamp02(void *out, const void *left, const void *right)
{
    __asm__ volatile(
        "lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\t"
        "vadd.xyzw vf6, vf4, vf5\n\tvadd.xyzw vf2, vf0, vf0\n\t"
        "vmaxx.xyzw vf6, vf6, vf0\n\tvminiw.xyzw vf6, vf6, vf2\n\t"
        "sqc2 vf6, 0(%0)"
        : : "r"(out), "r"(left), "r"(right) : "memory");
}

/* ee_vscale_xyz: out.xyz = src.xyz * factor, out.w = src.w.
   Models: lqc2 vf4,0(src) ; mfc1 t0,f ; qmtc2 t0,vf5 ; vmulx.xyz vf4,vf4,vf5x ; sqc2 vf4,0(out)
   Evidence: 15 occurrences; every `qmtc2 rX,vf5` in game code (18/18) uses t0. */
static __inline__ void ee_vscale_xyz(void *out, const void *source, float factor)
{
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, vf5\n\tvmulx.xyz vf4, vf4, vf5\n\tsqc2 vf4, 0(%0)"
        : : "r"(out), "r"(source), "f"(factor) : "$8", "memory");
}

/* ee_vdot3: returns left.xyz . right.xyz as a float.
   Models: lqc2 vf4 ; lqc2 vf5 ; vmul.xyz vf5,vf4,vf5 ; vaddy.x vf5,vf5,vf5y ;
           vaddz.x vf5,vf5,vf5z ; qmfc2 t0,vf5 ; mtc1 t0,f
   Evidence: 32 occurrences; every `qmfc2 rX,vf5` in game code (32/32) uses t0. */
static __inline__ float ee_vdot3(const void *left, const void *right)
{
    float result;
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvmul.xyz vf5, vf4, vf5\n\tvaddy.x vf5, vf5, vf5\n\tvaddz.x vf5, vf5, vf5\n\tqmfc2 $8, vf5\n\tmtc1 $8, %0"
        : "=f"(result) : "r"(left), "r"(right) : "$8", "memory");
    return result;
}

/* This dot product loads exactly two quadwords and only writes registers.
   A byte record keeps both read operands in the alias-all memory class in
   EE GCC 2.9. The SearchPoly2 second guard keeps an unrelated counter live. */
typedef struct __attribute__((aligned(16))) {
    unsigned char bytes[16];
} ee_dot3_memory;
static __inline__ float ee_vdot3_readonly(const void *left, const void *right)
{
    float result;
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvmul.xyz vf5, vf4, vf5\n\tvaddy.x vf5, vf5, vf5\n\tvaddz.x vf5, vf5, vf5\n\tqmfc2 $8, vf5\n\tmtc1 $8, %0"
        : "=f"(result) : "r"(left), "r"(right),
          "m"(*(const ee_dot3_memory *)left), "m"(*(const ee_dot3_memory *)right) : "$8");
    return result;
}

/* ee_unit_matrix: store the 4x4 identity (VF0 = (0,0,0,1) rotated by VMR32).
   Models: vsub.xyzw vf4,vf0,vf0 ; vadd.w vf4,vf4,vf0 ; vmr32.xyzw vf5,vf4 ;
           vmr32.xyzw vf6,vf5 ; vmr32.xyzw vf7,vf6 ; sqc2 vf4,48 ; sqc2 vf5,32 ;
           sqc2 vf6,16 ; sqc2 vf7,0
   Evidence: 116 occurrences, identical registers and store order (sceVu0UnitMatrix shape). */
static __inline__ void ee_unit_matrix(void *matrix)
{
    __asm__ volatile(
        "vsub.xyzw vf4, vf0, vf0\n\t"
        "vadd.w vf4, vf4, vf0\n\t"
        "vmr32.xyzw vf5, vf4\n\t"
        "vmr32.xyzw vf6, vf5\n\t"
        "vmr32.xyzw vf7, vf6\n\t"
        "sqc2 vf4, 48(%0)\n\t"
        "sqc2 vf5, 32(%0)\n\t"
        "sqc2 vf6, 16(%0)\n\t"
        "sqc2 vf7, 0(%0)"
        : : "r"(matrix) : "memory");
}

/* ee_unit_matrix_nomem: ee_unit_matrix without the "memory" clobber (same reason and rule as ee_copy16_nomem):
   the clobber makes postreload reload_cse forget the register copy of the spilled matrix address; Bri_init keeps
   daddu a1,v1,zero for sceVu0RotMatrix. Same instruction text. Use only where it gives a byte MATCH. */
static __inline__ void ee_unit_matrix_nomem(void *matrix)
{
    __asm__ volatile(
        "vsub.xyzw vf4, vf0, vf0\n\t"
        "vadd.w vf4, vf4, vf0\n\t"
        "vmr32.xyzw vf5, vf4\n\t"
        "vmr32.xyzw vf6, vf5\n\t"
        "vmr32.xyzw vf7, vf6\n\t"
        "sqc2 vf4, 48(%0)\n\t"
        "sqc2 vf5, 32(%0)\n\t"
        "sqc2 vf6, 16(%0)\n\t"
        "sqc2 vf7, 0(%0)"
        : : "r"(matrix));
}

/* ------------------------------------------------------------------------------------------
 * Scalar helpers through COP1 <-> EE t1/t2 <-> VU0
 * ------------------------------------------------------------------------------------------ */

/* ee_vu0_sqrt: square root through VU0 Q.
   Models: mfc1 t1,f ; qmtc2 t1,vf1 ; vsqrt Q,vf1x ; vwaitq ; cfc2 t1,$vi22 ; mtc1 t1,f
   Evidence: 44 occurrences; `cfc2 rX,$vi22` (read Q) uses t1 at all 83 game-code sites.
   (Distance code has 41 more VSQRTs on vf4 inside longer sequences; not covered here.)
   Toolchain note: the original encodes `vsqrt Q,vf1x` as 0x4a2103bd (bit 21 set). Only the
   990721 and 2.10-ee-001003 assemblers emit that; the 991111/991111a/991111-01 assemblers emit
   0x4a0103bd, so a unit using this primitive needs one of the former (990721 also inserts a
   NOP after CFC2). No SDK-assisted MATCH uses this primitive yet: evidence-only, unverified.
   Encoding exception (root decision, PROCESS.md 3): the 991111-family assemblers turn
   `vsqrt Q, vf1x` into 0x4a0103bd, which is not a valid VSQRT (binutils 2.44 mips:5900 decodes it
   as `c2 0x103bd`); the original and GNU as 2.10-ee-001003-1 emit 0x4a2103bd, which binutils 2.44
   decodes as exactly `vsqrt $Q,$vf1x`. No available assembler gives that encoding together with
   the 991111a FP-compare NOPs, so the instruction is emitted as its canonical word EE_VSQRT_Q_VF1X.
   This is the same instruction the text names, not copied function bytes. */
#define EE_VSQRT_Q_VF1X ".word 0x4a2103bd  # vsqrt Q, vf1x (canonical encoding)"
static __inline__ float ee_vu0_sqrt(float value)
{
    float result;
    __asm__ volatile("mfc1 $9, %1\n\tqmtc2 $9, vf1\n\t" EE_VSQRT_Q_VF1X "\n\tvwaitq\n\tcfc2 $9, $22\n\tmtc1 $9, %0"
        : "=f"(result) : "f"(value) : "$9");
    return result;
}

/* ee_fabs_mask: |value| by clearing the IEEE sign bit in EE registers.
   Models: mfc1 t2,f ; lui t1,0x7fff ; ori t1,t1,0xffff ; and t2,t2,t1 ; mtc1 t2,f
   Evidence: 138 occurrences in game code, all t1/t2 (the 20 compiler-made 0x7fffffff
   masks in library code use v0/v1/a0/s2). Exact C-only code has none. */
static __inline__ float ee_fabs_mask(float value)
{
    float result;
    __asm__ volatile("mfc1 $10, %1\n\tlui $9, 0x7fff\n\tori $9, $9, 0xffff\n\tand $10, $10, $9\n\tmtc1 $10, %0"
        : "=f"(result) : "f"(value) : "$9", "$10");
    return result;
}

/* ------------------------------------------------------------------------------------------
 * Calls into the resident VU0 microprogram (VU0_MPG_Start, loaded by InitVU; constants in
 * VF21..31 set by init_vu0_regs). VCALLMS is a single COP2 macro instruction; QMFC2.I waits
 * for the microprogram. The routines are the game's own and are not reimplemented here.
 * All VU scratch state is outside the EE compiler's allocator. t1 is the transfer register:
 * in game code all 437 `qmfc2.i rX,vf1`, all 464 `qmtc2 rX,vf1` and all 85 `qmtc2 rX,vf2` use t1.
 * ------------------------------------------------------------------------------------------ */

/* ee_vu0_sin: Models: mfc1 t1,f ; qmtc2 t1,vf1 ; vcallms 0x0 ; qmfc2.i t1,vf1 ; mtc1 t1,f
   Evidence: 63 occurrences, always t1. Entry 0x0 -> SIN_PROC. */
static __inline__ float ee_vu0_sin(float angle)
{
    float result;
    __asm__ volatile(
        "mfc1 $9, %1\n\tqmtc2 $9, vf1\n\t"
        "vcallms 0x0\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0"
        : "=f"(result) : "f"(angle) : "$9", "memory");
    return result;
}

/* ee_vu0_sin_nomem: ee_vu0_sin without the "memory" clobber (same reason and rule as ee_copy16_nomem):
   the clobber sets loop.c's unknown_address_altered, so it cannot hoist the field loads around it;
   anim_move_vertex_main hoists a->flags and its masks out of the row loop. Same instruction text.
   Use only where it gives a byte MATCH. */
static __inline__ float ee_vu0_sin_nomem(float angle)
{
    float result;
    /* FAKEMATCH: not a device; volatile asm as in ee_vu0_sin, only the memory clobber is dropped. */
    __asm__ volatile(
        "mfc1 $9, %1\n\tqmtc2 $9, vf1\n\t"
        "vcallms 0x0\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0"
        : "=f"(result) : "f"(angle) : "$9");
    return result;
}

/* ee_vu0_cos: Models: mfc1 t1,f ; qmtc2 t1,vf1 ; vcallms 0x10 ; qmfc2.i t1,vf1 ; mtc1 t1,f
   Evidence: 59 occurrences, always t1. Entry 0x10 -> COS_PROC. */
static __inline__ float ee_vu0_cos(float angle)
{
    float result;
    __asm__ volatile(
        "mfc1 $9, %1\n\tqmtc2 $9, vf1\n\t"
        "vcallms 0x10\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0"
        : "=f"(result) : "f"(angle) : "$9", "memory");
    return result;
}

/* ee_vu0_sincos: Models: mfc1 t1,f ; qmtc2 t1,vf1 ; vcallms 0x20 ; qmfc2.i t1,vf1 ;
   mtc1 t1,fs ; qmfc2 t1,vf2 ; mtc1 t1,fc
   Evidence: 41 occurrences, always t1. Entry 0x20 -> SIN_COS_PROC (sin in VF1.x, cos in VF2.x). */
static __inline__ void ee_vu0_sincos(float angle, float *sine, float *cosine)
{
    float s, c;
    __asm__ volatile(
        "mfc1 $9, %2\n\tqmtc2 $9, vf1\n\t"
        "vcallms 0x20\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0\n\t"
        "qmfc2 $9, vf2\n\tmtc1 $9, %1"
        : "=f"(s), "=f"(c) : "f"(angle) : "$9", "memory");
    *sine = s; *cosine = c;
}

/* ee_vu0_sincos_nomem: ee_vu0_sincos without the "memory" clobber (same reason and rule as
   ee_copy16_nomem; Daniel, 11-19 16:11Z). */
static __inline__ void ee_vu0_sincos_nomem(float angle, float *sine, float *cosine)
{
    float s, c;
    __asm__ volatile(
        "mfc1 $9, %2\n\tqmtc2 $9, vf1\n\t"
        "vcallms 0x20\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0\n\t"
        "qmfc2 $9, vf2\n\tmtc1 $9, %1"
        : "=f"(s), "=f"(c) : "f"(angle) : "$9");
    *sine = s; *cosine = c;
}

/* ee_vu0_atan2: Models: mfc1 t1,y ; qmtc2 t1,vf1 ; mfc1 t1,x ; qmtc2 t1,vf2 ; vcallms 0x30 ;
   qmfc2.i t1,vf1 ; mtc1 t1,f
   Evidence: 83 occurrences, always t1. Entry 0x30 -> ATAN2_PROC. */
static __inline__ float ee_vu0_atan2(float y, float x)
{
    float angle;
    __asm__ volatile(
        "mfc1 $9, %1\n\tqmtc2 $9, vf1\n\t"
        "mfc1 $9, %2\n\tqmtc2 $9, vf2\n\t"
        "vcallms 0x30\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0"
        : "=f"(angle) : "f"(y), "f"(x) : "$9", "memory");
    return angle;
}

/* ee_vu0_rotzyx_trans: matrix = T(translation) * Rz*Ry*Rx(angles) via resident routine 0x50.
   Models: lqc2 vf1,0(angles) ; lqc2 vf2,0(trans) ; vcallms 0x50 ; qmfc2.i t1,vf1 ;
           sqc2 vf16,0 ; sqc2 vf17,16 ; sqc2 vf18,32 ; sqc2 vf19,48
   Evidence: 16 occurrences, identical registers. */
static __inline__ void ee_vu0_rotzyx_trans(void *matrix, const void *angles, const void *translation)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%1)\n\tlqc2 vf2, 0(%2)\n\t"
        "vcallms 0x50\n\tqmfc2.i $9, vf1\n\t"
        "sqc2 vf16, 0(%0)\n\tsqc2 vf17, 16(%0)\n\t"
        "sqc2 vf18, 32(%0)\n\tsqc2 vf19, 48(%0)"
        : : "r"(matrix), "r"(angles), "r"(translation) : "$9", "memory");
}

/* ee_vu0_rot_matrix_{x,y,z}: dst = R_axis(angle) * src via resident ROT_MATRIX_X/Y/Z.
   Models: lqc2 vf16..vf19,0..48(src) ; mfc1 t1,f ; qmtc2 t1,vf1 ; vcallms 0x60|0x70|0x80 ;
           qmfc2.i t1,vf1 ; sqc2 vf16..vf19,0..48(dst)
   Evidence: 174 occurrences over the three entries, identical registers. */
#define EE_VU0_AXIS_ROTATOR(NAME, ENTRY) \
static __inline__ void NAME(void *dst, const void *src, float angle) { \
    __asm__ volatile( \
        "lqc2 vf16,0(%1)\n\tlqc2 vf17,16(%1)\n\t" \
        "lqc2 vf18,32(%1)\n\tlqc2 vf19,48(%1)\n\t" \
        "mfc1 $9,%2\n\tqmtc2 $9,vf1\n\tvcallms " ENTRY "\n\t" \
        "qmfc2.i $9,vf1\n\t" \
        "sqc2 vf16,0(%0)\n\tsqc2 vf17,16(%0)\n\t" \
        "sqc2 vf18,32(%0)\n\tsqc2 vf19,48(%0)" \
        : : "r"(dst), "r"(src), "f"(angle) : "$9", "memory"); \
}
EE_VU0_AXIS_ROTATOR(ee_vu0_rot_matrix_x, "0x60")
EE_VU0_AXIS_ROTATOR(ee_vu0_rot_matrix_y, "0x70")
EE_VU0_AXIS_ROTATOR(ee_vu0_rot_matrix_z, "0x80")
#undef EE_VU0_AXIS_ROTATOR

/* ------------------------------------------------------------------------------------------
 * View-volume clipping against the two world->clip matrices held in VF1..VF8
 * (stageclp.c, wave 2 macro pass 2; requests from n2). The original keeps GsWCMATRIX1 in
 * VF1..VF4 and GsWCMATRIX2 in VF5..VF8 between calls (set_mat2vu0reg / init_stglink_pointer
 * load them, the clip helpers read them), so these primitives deliberately leave VF1..VF8 live.
 * CLIP flags are read from $vi18 after five VNOPs (the VCLIP result latency) at every site.
 * ------------------------------------------------------------------------------------------ */

/* ee_vu0_load_wc_matrices: VF1..VF4 = m1 rows, VF5..VF8 = m2 rows.
   Models: lqc2 vf1,0(m1) ; lqc2 vf2,16(m1) ; lqc2 vf3,32(m1) ; lqc2 vf4,48(m1) ;
           lqc2 vf5,0(m2) ; lqc2 vf6,16(m2) ; lqc2 vf7,32(m2) ; lqc2 vf8,48(m2)
   Evidence: 6 occurrences in 5 functions (set_mat2vu0reg, init_stglink_pointer, mark_field2,
   fix_object_clip2, general_object_clip2 x2), identical registers and order. */
static __inline__ void ee_vu0_load_wc_matrices(const void *m1, const void *m2)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%0)\n\tlqc2 vf2, 16(%0)\n\tlqc2 vf3, 32(%0)\n\tlqc2 vf4, 48(%0)\n\t"
        "lqc2 vf5, 0(%1)\n\tlqc2 vf6, 16(%1)\n\tlqc2 vf7, 32(%1)\n\tlqc2 vf8, 48(%1)"
        : : "r"(m1), "r"(m2) : "memory");
}

/* ee_vu0_clip2_wcm1 / ee_vu0_clip2_wcm2: transform two points by the matrix in VF1..VF4
   (wcm1) or VF5..VF8 (wcm2) and return the CLIP flags of both (`vclipw.xyz` against w).
   Models (wcm1): lqc2 vf9,0(a) ; lqc2 vf10,0(b) ;
           vmulax.xyzw ACC,vf1,vf9x ; vmadday.xyzw ACC,vf2,vf9y ; vmaddaz.xyzw ACC,vf3,vf9z ;
           vmaddw.xyzw vf12,vf4,vf9w ; vclipw.xyz vf12,vf12w ;
           (same for vf10 -> vf13) ; vnop x5 ; cfc2 rX,$vi18
   wcm2 reads VF5..VF8 instead of VF1..VF4. The result register rX is allocated (v0/v1 seen).
   Evidence: wcm1 3 occurrences (Vu0ViewVolumeClipWCMATRIX1, mark_field2 x2), wcm2 3
   (Vu0ViewVolumeClipWCMATRIX2, mark_field2 x2), identical VF registers and VNOP count. */
#define EE_VU0_CLIP2_WCM(NAME, R0, R1, R2, R3) \
static __inline__ int NAME(const void *a, const void *b) { \
    int flags; \
    __asm__ volatile( \
        "lqc2 vf9, 0(%1)\n\tlqc2 vf10, 0(%2)\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf9x\n\tvmadday.xyzw ACC, " R1 ", vf9y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf9z\n\tvmaddw.xyzw vf12, " R3 ", vf9w\n\t" \
        "vclipw.xyz vf12, vf12w\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf10x\n\tvmadday.xyzw ACC, " R1 ", vf10y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf10z\n\tvmaddw.xyzw vf13, " R3 ", vf10w\n\t" \
        "vclipw.xyz vf13, vf13w\n\t" \
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 %0, $vi18" \
        : "=r"(flags) : "r"(a), "r"(b) : "memory"); \
    return flags; \
}
EE_VU0_CLIP2_WCM(ee_vu0_clip2_wcm1, "vf1", "vf2", "vf3", "vf4")
EE_VU0_CLIP2_WCM(ee_vu0_clip2_wcm2, "vf5", "vf6", "vf7", "vf8")
#undef EE_VU0_CLIP2_WCM

/* ee_vu0_bbox_corners: the eight corners of the box spanned by lo (VF9) and hi (VF15), built
   by per-lane copies (vmulw by VF0w = 1.0) into VF9..VF16 for ee_vu0_clip_bbox8_wcm{1,2}.
   Models: lqc2 vf9,0(lo) ; lqc2 vf15,0(hi) ;
           vmulw.yzw vf10,vf9,vf0w ; vmulw.x vf10,vf15,vf0w ; vmulw.xzw vf11,vf15,vf0w ;
           vmulw.y vf11,vf9,vf0w ; vmulw.xyw vf12,vf9,vf0w ; vmulw.z vf12,vf15,vf0w ;
           vmulw.xzw vf13,vf9,vf0w ; vmulw.y vf13,vf15,vf0w ; vmulw.xyw vf14,vf15,vf0w ;
           vmulw.z vf14,vf9,vf0w ; vmulw.yzw vf16,vf15,vf0w ; vmulw.x vf16,vf9,vf0w
   Evidence: 3 occurrences (vu0_getBoundingBoxVec, fix_object_clip2, general_object_clip2),
   identical registers and order. */
static __inline__ void ee_vu0_bbox_corners(const void *lo, const void *hi)
{
    __asm__ volatile(
        "lqc2 vf9, 0(%0)\n\tlqc2 vf15, 0(%1)\n\t"
        "vmulw.yzw vf10, vf9, vf0w\n\tvmulw.x vf10, vf15, vf0w\n\t"
        "vmulw.xzw vf11, vf15, vf0w\n\tvmulw.y vf11, vf9, vf0w\n\t"
        "vmulw.xyw vf12, vf9, vf0w\n\tvmulw.z vf12, vf15, vf0w\n\t"
        "vmulw.xzw vf13, vf9, vf0w\n\tvmulw.y vf13, vf15, vf0w\n\t"
        "vmulw.xyw vf14, vf15, vf0w\n\tvmulw.z vf14, vf9, vf0w\n\t"
        "vmulw.yzw vf16, vf15, vf0w\n\tvmulw.x vf16, vf9, vf0w"
        : : "r"(lo), "r"(hi) : "memory");
}

/* ee_vu0_clip_bbox8_wcm1 / _wcm2: CLIP-test the eight corners VF9..VF16 (w taken as 1 via
   VF0w) against the matrix in VF1..VF4 / VF5..VF8. The CLIP register keeps the last four
   tests (24 bits), so the flags of corners 0-3 are read in the middle of the block and those
   of corners 4-7 at its end; *first gets the former, *second the latter.
   Models (wcm1): for k in vf9..vf12: vmulax.xyzw ACC,vf1,vkx ; vmadday.xyzw ACC,vf2,vky ;
           vmaddaz.xyzw ACC,vf3,vkz ; vmaddw.xyzw vf17,vf4,vf0w ; vclipw.xyz vf17,vf17w ;
           vf13: vmulax/vmadday/vmaddaz ; vmaddw.xyzw vf18,vf4,vf0w ;
           vmulax.xyzw ACC,vf1,vf14x ; cfc2 rA,$vi18 ; vclipw.xyz vf18,vf18w ;
           vf14 (rest), vf15, vf16 into vf18 with vclipw ; vnop x5 ; cfc2 rB,$vi18
   Evidence: wcm1 3 occurrences (vu0_clip4boundingBox4WCMATRIX1, fix_object_clip2,
   general_object_clip2), wcm2 3 (vu0_clip4boundingBox4WCMATRIX2 and the same two), identical
   VF registers and cfc2 position; rA/rB are allocated (v0/v1, a1/a0 seen). */
#define EE_VU0_CLIP_BBOX8_WCM(NAME, R0, R1, R2, R3) \
static __inline__ void NAME(int *first, int *second) { \
    int a, b; \
    __asm__ volatile( \
        "vmulax.xyzw ACC, " R0 ", vf9x\n\tvmadday.xyzw ACC, " R1 ", vf9y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf9z\n\tvmaddw.xyzw vf17, " R3 ", vf0w\n\tvclipw.xyz vf17, vf17w\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf10x\n\tvmadday.xyzw ACC, " R1 ", vf10y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf10z\n\tvmaddw.xyzw vf17, " R3 ", vf0w\n\tvclipw.xyz vf17, vf17w\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf11x\n\tvmadday.xyzw ACC, " R1 ", vf11y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf11z\n\tvmaddw.xyzw vf17, " R3 ", vf0w\n\tvclipw.xyz vf17, vf17w\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf12x\n\tvmadday.xyzw ACC, " R1 ", vf12y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf12z\n\tvmaddw.xyzw vf17, " R3 ", vf0w\n\tvclipw.xyz vf17, vf17w\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf13x\n\tvmadday.xyzw ACC, " R1 ", vf13y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf13z\n\tvmaddw.xyzw vf18, " R3 ", vf0w\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf14x\n\tcfc2 %0, $vi18\n\tvclipw.xyz vf18, vf18w\n\t" \
        "vmadday.xyzw ACC, " R1 ", vf14y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf14z\n\tvmaddw.xyzw vf18, " R3 ", vf0w\n\tvclipw.xyz vf18, vf18w\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf15x\n\tvmadday.xyzw ACC, " R1 ", vf15y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf15z\n\tvmaddw.xyzw vf18, " R3 ", vf0w\n\tvclipw.xyz vf18, vf18w\n\t" \
        "vmulax.xyzw ACC, " R0 ", vf16x\n\tvmadday.xyzw ACC, " R1 ", vf16y\n\t" \
        "vmaddaz.xyzw ACC, " R2 ", vf16z\n\tvmaddw.xyzw vf18, " R3 ", vf0w\n\tvclipw.xyz vf18, vf18w\n\t" \
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 %1, $vi18" \
        : "=&r"(a), "=r"(b) : : "memory"); \
    *first = a; *second = b; \
}
EE_VU0_CLIP_BBOX8_WCM(ee_vu0_clip_bbox8_wcm1, "vf1", "vf2", "vf3", "vf4")
EE_VU0_CLIP_BBOX8_WCM(ee_vu0_clip_bbox8_wcm2, "vf5", "vf6", "vf7", "vf8")
#undef EE_VU0_CLIP_BBOX8_WCM

/* ------------------------------------------------------------------------------------------
 * Collision-object matrix block (ClothObj.cpp; request from n8, root direction wave 2).
 * ------------------------------------------------------------------------------------------ */

/* EE_VU0_LOAD_MATRIX_BLOCK19 (statement macro): VF10..VF13 = m0, VF14..VF17 = m1, VF18..VF21 = m2,
   VF22..VF25 = m3, VF26..VF28 = rows 0..2 of m4 (row 3 of m4 is not loaded).
   Models: lqc2 vf10,0(m0) ; lqc2 vf11,16(m0) ; lqc2 vf12,32(m0) ; lqc2 vf13,48(m0) ;
           (same for m1 -> vf14..17, m2 -> vf18..21, m3 -> vf22..25) ;
           lqc2 vf26,0(m4) ; lqc2 vf27,16(m4) ; lqc2 vf28,32(m4)
   Evidence: 1 occurrence (CCollisionObject::vu0LoadMatrix 0x2e8b18), adopted by root as the
   load block of that method: the five base pointers are compiler-chosen (a2,a1,v0,a0,v1 there)
   and the address setup around it is compiler code. The assembler moves the last LQC2 into the
   return delay slot (both 2.9-ee-991111 and 2.10-ee-001003-1 do). A statement macro, not an
   inline function: passing the five addresses through inline parameters makes GCC 2.9 fold
   the address arithmetic differently (base+offset copies instead of offset then base add). */
#define EE_VU0_LOAD_MATRIX_BLOCK19(m0, m1, m2, m3, m4) \
    __asm__ volatile( \
        "lqc2 vf10, 0(%0)\n\tlqc2 vf11, 16(%0)\n\tlqc2 vf12, 32(%0)\n\tlqc2 vf13, 48(%0)\n\t" \
        "lqc2 vf14, 0(%1)\n\tlqc2 vf15, 16(%1)\n\tlqc2 vf16, 32(%1)\n\tlqc2 vf17, 48(%1)\n\t" \
        "lqc2 vf18, 0(%2)\n\tlqc2 vf19, 16(%2)\n\tlqc2 vf20, 32(%2)\n\tlqc2 vf21, 48(%2)\n\t" \
        "lqc2 vf22, 0(%3)\n\tlqc2 vf23, 16(%3)\n\tlqc2 vf24, 32(%3)\n\tlqc2 vf25, 48(%3)\n\t" \
        "lqc2 vf26, 0(%4)\n\tlqc2 vf27, 16(%4)\n\tlqc2 vf28, 32(%4)" \
        : : "r"(m0), "r"(m1), "r"(m2), "r"(m3), "r"(m4) : "memory")

/* EE_VU0_COLLISION_PROJECT_FLAGS (statement macro): project position and position + velocity through
   the matrices EE_VU0_LOAD_MATRIX_BLOCK19 left in VF18..VF21 and VF10..VF13, store both projections
   and their difference, and return the CLIP flags split into the previous (bits 6..11) and current
   (bits 0..5) point.
   Models: lqc2 vf1,0(position) ; lqc2 vf2,0(velocity) ; vmulax/vmadday/vmaddaz/vmaddw vf4 by VF18..21 ;
           vadd.xyz vf8,vf1,vf2 ; the same chain by VF10..13 into vf5 ; sqc2 vf4,0(previous) ;
           vclipw.xyz vf4,vf0w ; vclipw.xyz vf5,vf0w ; vsub.xyzw vf6,vf4,vf5 ; sqc2 vf5,0(current) ;
           vnop ; vmove.xyzw vf7,vf5 ; vnop ; sqc2 vf6,0(delta) ; cfc2 rA,$vi18 ; andi rB,rA,0x3f ;
           andi rA,rA,0xfc0
   Evidence: 1 occurrence (CCylinderCollisionObject::CollideWithParticle 0x2e8628, s2 helper hI, whole
   object MATCH). Reopened under WORKFLOW_V2 decision 10 (Daniel, 11-26 00:17Z; the coordinator's
   11-25 "lead only" NO is withdrawn). Devices, so a unit using it is tier exact-macro and names them:
   the two scalar andi sit in the asm text, and the asm is neither volatile nor clobbers memory
   although it writes three vectors. The case for that form is hI's sched2 priority argument
   (s2 round report, r107); the C-only forms stayed at 33. */
#define EE_VU0_COLLISION_PROJECT_FLAGS(prev_flags, cur_flags, position, velocity, previous, current, delta) \
    __asm__( \
        "lqc2 vf1, 0(%2)\n\tlqc2 vf2, 0(%3)\n\t" \
        "vmulax.xyzw ACC, vf18, vf1x\n\tvadd.xyz vf8, vf1, vf2\n\t" \
        "vmadday.xyzw ACC, vf19, vf1y\n\tvmaddaz.xyzw ACC, vf20, vf1z\n\tvmaddw.xyzw vf4, vf21, vf0w\n\t" \
        "vmulax.xyzw ACC, vf10, vf8x\n\tvmadday.xyzw ACC, vf11, vf8y\n\tvmaddaz.xyzw ACC, vf12, vf8z\n\tvmaddw.xyzw vf5, vf13, vf0w\n\t" \
        "sqc2 vf4, 0(%4)\n\tvclipw.xyz vf4, vf0w\n\tvclipw.xyz vf5, vf0w\n\tvsub.xyzw vf6, vf4, vf5\n\t" \
        "sqc2 vf5, 0(%5)\n\tvnop\n\tvmove.xyzw vf7, vf5\n\tvnop\n\tsqc2 vf6, 0(%6)\n\tcfc2 %0, $vi18\n\tandi %1, %0, 0x3f\n\tandi %0, %0, 0xfc0" \
        : "=r"(prev_flags), "=r"(cur_flags) \
        : "r"(position), "r"(velocity), "r"(previous), "r"(current), "r"(delta))

/* ------------------------------------------------------------------------------------------
 * EE_EXIT_HANDLER (statement macro): return from an interrupt handler, Sony SDK ExitHandler().
 * Models: sync ; ei   (0000000f, 42000038 with assembler 991111a)
 * Evidence: 3 occurrences in .text (0x200c60, 0x200cb8, 0x201074), all in main_callback; no
 * registers. Encoding verified by root against main_callback 0x200c60/0x200c64.
 * ------------------------------------------------------------------------------------------ */
#define EE_EXIT_HANDLER() __asm__ volatile("sync\n\tei")

/* ------------------------------------------------------------------------------------------
 * Matrix x vector, full-vector scale and in-place normalize (wave 2 macro pass 2; requests
 * from n7 (renew_frame_horse) and the census list). Same VF scratch set as ee_vsub_xyzw.
 * ------------------------------------------------------------------------------------------ */

/* ee_vu0_apply_matrix: out = m * v (m as four column rows, sceVu0ApplyMatrix shape).
   Models: lqc2 vf4,0(m) ; lqc2 vf5,16(m) ; lqc2 vf6,32(m) ; lqc2 vf7,48(m) ; lqc2 vf8,0(v) ;
           vmulax.xyzw ACC,vf4,vf8x ; vmadday.xyzw ACC,vf5,vf8y ; vmaddaz.xyzw ACC,vf6,vf8z ;
           vmaddw.xyzw vf12,vf7,vf8w ; sqc2 vf12,0(out)
   Evidence: 4 occurrences in 2 functions (set_effects x3, swing_object), identical registers,
   no VNOPs. (calc_unit_matrix's vf1..vf4 / vnop x3 variant and the clip forms are different.) */
static __inline__ void ee_vu0_apply_matrix(void *out, const void *m, const void *v)
{
    __asm__ volatile(
        "lqc2 vf4, 0(%1)\n\tlqc2 vf5, 16(%1)\n\tlqc2 vf6, 32(%1)\n\tlqc2 vf7, 48(%1)\n\t"
        "lqc2 vf8, 0(%2)\n\t"
        "vmulax.xyzw ACC, vf4, vf8x\n\tvmadday.xyzw ACC, vf5, vf8y\n\t"
        "vmaddaz.xyzw ACC, vf6, vf8z\n\tvmaddw.xyzw vf12, vf7, vf8w\n\t"
        "sqc2 vf12, 0(%0)"
        : : "r"(out), "r"(m), "r"(v) : "memory");
}

/* ee_vscale_xyzw: out = src * factor, all four lanes.
   Models: lqc2 vf4,0(src) ; mfc1 t0,f ; qmtc2 t0,vf5 ; vmulx.xyzw vf6,vf4,vf5x ; sqc2 vf6,0(out)
   Evidence: 3 occurrences in 3 functions (SetLightWithLocal, renew_frame_horse, swing_object);
   t0 as for ee_vscale_xyz (every `qmtc2 rX,vf5` in game code uses t0). */
static __inline__ void ee_vscale_xyzw(void *out, const void *source, float factor)
{
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, vf5\n\tvmulx.xyzw vf6, vf4, vf5x\n\tsqc2 vf6, 0(%0)"
        : : "r"(out), "r"(source), "f"(factor) : "$8", "memory");
}

/* ee_vu0_normalize3: out.xyz = in.xyz / |in.xyz|, out.w = 0.
   Models: lqc2 vf4,0(in) ; vmul.xyz vf5,vf4,vf4 ; vaddy.x vf5,vf5,vf5y ; vaddz.x vf5,vf5,vf5z ;
           vsqrt Q,vf5x ; vwaitq ; vaddq.x vf5,vf0,Q ; vdiv Q,vf0w,vf5x ; vsub.xyzw vf7,vf0,vf0 ;
           vwaitq ; vmulq.xyz vf7,vf4,Q ; sqc2 vf7,0(out)
   Evidence: 2 occurrences in 2 functions (swing_object, renew_frame_horse), identical registers;
   both in place (out == in).
   VSQRT uses the canonical-encoding exception (PROCESS.md 3): vsqrt Q,vf5x = 0x4a2503bd, which
   binutils 2.44 (mips:5900) decodes as exactly `vsqrt $Q,$vf5x` (it is also what GNU as
   2.10-ee-001003-1 emits; the 991111-family assemblers emit 0x4a0503bd, decoded `c2 0x503bd`).
   VDIV needs no exception: all assemblers emit the original 0x4a6503bc. */
#define EE_VSQRT_Q_VF5X ".word 0x4a2503bd  # vsqrt Q, vf5x (canonical encoding)"
static __inline__ void ee_vu0_normalize3(void *out, const void *in)
{
    __asm__ volatile(
        "lqc2 vf4, 0(%1)\n\tvmul.xyz vf5, vf4, vf4\n\tvaddy.x vf5, vf5, vf5y\n\tvaddz.x vf5, vf5, vf5z\n\t"
        EE_VSQRT_Q_VF5X "\n\tvwaitq\n\tvaddq.x vf5, vf0, Q\n\tvdiv Q, vf0w, vf5x\n\t"
        "vsub.xyzw vf7, vf0, vf0\n\tvwaitq\n\tvmulq.xyz vf7, vf4, Q\n\tsqc2 vf7, 0(%0)"
        : : "r"(out), "r"(in) : "memory");
}

/* ee_vu0_rotzyx: homogeneous Rz*Ry*Rx from the original resident VU entry 0x40.
   InitVU loads the routine; init_vu0_regs establishes VF21..24 and VF28..31.
   VF1.xyz holds angles, VF16..19 return matrix columns; QMFC2.I synchronizes.
   Evidence: resident ROTZYX_MATRIX at VU byte 0xb08 and SetArrow2's caller
   at 0x25533c..0x255354. Matrix/angles are 16-byte aligned. The resident VU
   scratch state is outside the EE allocator; CPU t1 and memory are clobbered. */
static __inline__ void ee_vu0_rotzyx(void *matrix, const void *angles)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%1)\n\tvcallms 0x40\n\tqmfc2.i $9, vf1\n\t"
        "sqc2 vf16, 0(%0)\n\tsqc2 vf17, 16(%0)\n\tsqc2 vf18, 32(%0)\n\tsqc2 vf19, 48(%0)"
        : : "r"(matrix), "r"(angles) : "$9", "memory");
}

/* ee_vu0_copy_matrix: dst = src (4x4) through VF1, row by row.
   Models: lqc2 vf1,0(src) ; sqc2 vf1,0(dst) ; lqc2 vf1,16(src) ; sqc2 vf1,16(dst) ;
           lqc2 vf1,32(src) ; sqc2 vf1,32(dst) ; lqc2 vf1,48(src) ; sqc2 vf1,48(dst)
   Evidence: 1 occurrence (get_lw 0x210038, root-coordinate case), requested with the matrix
   product below; single-site like EE_VU0_LOAD_MATRIX_BLOCK19 (root decision). */
static __inline__ void ee_vu0_copy_matrix(void *dst, const void *src)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%1)\n\tsqc2 vf1, 0(%0)\n\tlqc2 vf1, 16(%1)\n\tsqc2 vf1, 16(%0)\n\t"
        "lqc2 vf1, 32(%1)\n\tsqc2 vf1, 32(%0)\n\tlqc2 vf1, 48(%1)\n\tsqc2 vf1, 48(%0)"
        : : "r"(dst), "r"(src) : "memory");
}

/* ee_vu0_mul_matrix: out = left * right (4x4, unrolled; sceVu0MulMatrix semantics).
   Models: lqc2 vf1..vf4,0..48(left) ; lqc2 vf5..vf8,0..48(right) ;
           for k = 5..8: vmulax.xyzw ACC,vf1,vfkx ; vmadday.xyzw ACC,vf2,vfky ;
                         vmaddaz.xyzw ACC,vf3,vfkz ; vmaddw.xyzw vf(k+4),vf4,vfkw ;
           sqc2 vf9,0(out) ; sqc2 vf10,16(out) ; sqc2 vf11,32(out) ; sqc2 vf12,48(out)
   Evidence: 1 occurrence (get_lw 0x210038; request from n3). The libvu0 sceVu0MulMatrix at
   0x300b48 is a different, looped body, so this is the game's own unrolled form; single-site
   (root decision). */
static __inline__ void ee_vu0_mul_matrix(void *out, const void *left, const void *right)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%1)\n\tlqc2 vf2, 16(%1)\n\tlqc2 vf3, 32(%1)\n\tlqc2 vf4, 48(%1)\n\t"
        "lqc2 vf5, 0(%2)\n\tlqc2 vf6, 16(%2)\n\tlqc2 vf7, 32(%2)\n\tlqc2 vf8, 48(%2)\n\t"
        "vmulax.xyzw ACC, vf1, vf5x\n\tvmadday.xyzw ACC, vf2, vf5y\n\tvmaddaz.xyzw ACC, vf3, vf5z\n\tvmaddw.xyzw vf9, vf4, vf5w\n\t"
        "vmulax.xyzw ACC, vf1, vf6x\n\tvmadday.xyzw ACC, vf2, vf6y\n\tvmaddaz.xyzw ACC, vf3, vf6z\n\tvmaddw.xyzw vf10, vf4, vf6w\n\t"
        "vmulax.xyzw ACC, vf1, vf7x\n\tvmadday.xyzw ACC, vf2, vf7y\n\tvmaddaz.xyzw ACC, vf3, vf7z\n\tvmaddw.xyzw vf11, vf4, vf7w\n\t"
        "vmulax.xyzw ACC, vf1, vf8x\n\tvmadday.xyzw ACC, vf2, vf8y\n\tvmaddaz.xyzw ACC, vf3, vf8z\n\tvmaddw.xyzw vf12, vf4, vf8w\n\t"
        "sqc2 vf9, 0(%0)\n\tsqc2 vf10, 16(%0)\n\tsqc2 vf11, 32(%0)\n\tsqc2 vf12, 48(%0)"
        : : "r"(out), "r"(left), "r"(right) : "memory");
}

/* ee_vu0_store_vumem: store the qword at vec into VU0 data memory at qword address (int)addr.
   Models: lqc2 vf1,0(vec) ; mfc1 t1,addr ; qmtc2 t1,vf2 ; vftoi0.xyzw vf2,vf2 ; vnop x3 ;
           vmtir vi1,vf2x ; vnop x3 ; vsqi.xyzw vf1,(vi1++)
   Evidence: 1 occurrence (SetFogOff 0x20ff88; request from n8). init_charsel 0x295ec8 has the
   same store with `viadd vi1,vi0,vi1 ; vnop x2` in place of the second `vnop x3`, a different
   instruction text that this primitive does not model. t1 is the program-wide COP1->VU0 transfer
   register (all 85 `qmtc2 rX,vf2` in game code use t1). Single-site (root decision). */
static __inline__ void ee_vu0_store_vumem(const void *vec, float addr)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%0)\n\tmfc1 $9, %1\n\tqmtc2 $9, vf2\n\tvftoi0.xyzw vf2, vf2\n\t"
        "vnop\n\tvnop\n\tvnop\n\tvmtir vi1, vf2x\n\tvnop\n\tvnop\n\tvnop\n\tvsqi.xyzw vf1, (vi1++)"
        : : "r"(vec), "f"(addr) : "$9", "memory");
}

/* ==========================================================================================
 * Sony SDK / gcc header inline asm (wave 4 macro pass 3; requests from lib agents L1, L2, L5).
 * PROCESS.md 3: the inline asm of Sony eekernel.h (DI/EI/sync), of the VU device and libvu0
 * sources (cfc2/ctc2 of VU integer/control registers, qmfc2/qmtc2, vlqi/vsqi) and of gcc
 * longlong.h (umul_ppmm) is modelled as reviewed primitives. Each one is a single instruction
 * or the fixed instruction text of one SDK macro; GPRs are compiler-allocated unless stated.
 * Occurrence counts are over the whole original .text (these are library sequences).
 * ========================================================================================== */

/* EE_DI (statement macro): Sony eekernel.h DI(): disable interrupts and retry until Status.EIE
   (bit 16) reads back clear (R5900 DI erratum: a DI can be lost while an interrupt is taken).
   Models: lui rM,0x1 ; [GCC loop alignment .p2align 3: one padding nop when needed] ;
           L: di ; sync.p ; mfc0 rS,$12 ; and rS,rS,rM ; nop ; bne rS,$0,L ; <delay slot>
   The asm is the five-instruction loop body; the trailing nop is the R5900 short-loop
   workaround and is present at every occurrence. The loop itself is C, as in the SDK macro:
   the 0x10000 operand is loop-invariant, so GCC hoists `lui rM,0x1` out of the loop and
   schedules it freely (also into a preceding delay slot), aligns the loop label to 8 bytes
   (the padding nop of sbrk and new_iob), and fills the bne delay slot from the fall-through
   code (li a0,2 in kpmVoBufIncCount, lui a2,0x1000 in setD3_CHCR) or leaves a nop.
   Evidence: 21 occurrences (DisableIntc, EnableIntc, DisableDmac, EnableDmac, SetAlarm,
   ReleaseAlarm, _sceRpcGetPacket, sceSifInitCmd, sceSifInitRpc, sceSifRegisterRpc,
   sceSifRemoveRpc, sceSifSetRpcQueue, sceSifRemoveRpcQueue, sceSifGetNextRequest,
   sceSifExecRequest, kpmVoBufIncCount, setD3_CHCR, setD4_CHCR, new_iob, sbrk, sceTtyWrite);
   rS = v0, rM = v1 at all 21 as allocated (no register is fixed here).
   Note: unlike the other primitives this one holds a NOP (the SDK's own short-loop NOP, inside
   the asm) and a C loop (no asm branch). Build notes: the 991111 frontends pad the loop with
   their own short-loop NOPs (they count the asm as one insn), so DI units use cc 990721; with as
   2.10-ee-001003-1 the GCC-filled noreorder `bne` is accepted because the loop holds that NOP.
   Proved by: kpmVoBufIncCount, setD3_CHCR, setD4_CHCR, sceSifGetNextRequest, new_iob. */
#define EE_DI() \
    do { \
        unsigned int __ee_di_stat; \
        do { \
            __asm__ volatile("di\n\tsync.p\n\tmfc0 %0, $12\n\tand %0, %0, %1\n\tnop" \
                : "=r"(__ee_di_stat) : "r"(0x10000)); \
        } while (__ee_di_stat); \
    } while (0)

/* EE_EI (statement macro): Sony eekernel.h EI().
   Models: ei   (42000038)
   Evidence: closes every EE_DI region above; also _sceSifCmdIntrHdlr (entry) and the exit path
   of kpmVblankHandler. EE_EXIT_HANDLER is the separate `sync ; ei` handler-return form.
   Note: when EI is the last statement before a plain return, the original has `ei` in the jr
   delay slot; only assembler 2.10-ee-001003-1 swaps it there (the 991111 family never does).
   Proved by: the EE_DI functions above (kpmVoBufIncCount, setD3_CHCR, setD4_CHCR and
   sceSifGetNextRequest with ei in the jr delay slot; new_iob with two EI exits). */
#define EE_EI() __asm__ volatile("ei")

/* EE_SYNC (statement macro): Sony eekernel.h / kernel-library `sync` (SYNC.L).
   Models: sync   (0000000f)
   Evidence: right after the kernel-call jal in iEnableIntc, iDisableIntc, iEnableDmac,
   iDisableDmac, iSetAlarm, iReleaseAlarm, DisableIntc, EnableIntc, DisableDmac, EnableDmac,
   SetAlarm, ReleaseAlarm; and in graphdev sceGsSetDefLoadImage, sceGsSetDefStoreImage,
   sceGsResetPath. Proved by: iEnableIntc, iDisableIntc, iEnableDmac, iDisableDmac, iSetAlarm,
   iReleaseAlarm, sceGsResetPath (byte-identical). */
#define EE_SYNC() __asm__ volatile("sync")

/* EE_SYSCALL (expression macro): inline EE kernel call by number, result in v0.
   Models: li v1,NUM ; syscall ; move v0,v0
   v1 (call number) and v0 (result) are the EE kernel-call ABI registers; the result variable is
   bound to v0 because all 3 occurrences read `move v0,v0` even where GCC would otherwise pick
   another register (allocated output gives `move a0,v0` at the 2nd and 3rd sites).
   Evidence: 3 occurrences, all `li v1,-47` (iGetThreadId), in iWakeupThread (thread.c).
   GCC never copies a loop exit test that holds an asm with operands, so a loop on the result is
   written as if + do/while where the original shows the test both before and inside the loop.
   Proved by: iWakeupThread. */
#define EE_SYSCALL(num) \
    ({ register int __ee_sc_ret __asm__("$2"); \
       __asm__ volatile("li $3, %1\n\tsyscall\n\tmove %0, $2" \
           : "=r"(__ee_sc_ret) : "i"(num) : "$3", "memory"); \
       __ee_sc_ret; })

/* EE_CFC2_VI(dst, n) / EE_CTC2_VI(x, n) (statement macros): read / write VU0 integer or
   control register $vi<n> (vi0-vi15 integers; vi16 status, vi17 MAC, vi18 clipping, vi20 R,
   vi21 I, vi22 Q, vi26 TPC, vi27 CMSAR0, vi28 FBRST, vi29 VPU-STAT, vi31 CMSAR1).
   n must be a literal number; dst is an lvalue the asm writes directly (as `"=r"(var)` in the SDK
   source: an expression form through a temporary costs an extra register copy in sceDevVu0Sync).
   Models: cfc2 rX,$vi<n> / ctc2 rX,$vi<n>  (rX allocated)
   The read is a plain (non-volatile) asm with an output, as in the original: the scheduler moves
   it across unrelated stores (sceVu0MemWriteQ has `cfc2 a2,$vi1` between the two `sd` of its stack
   copy, and sceVu0MemReadQ keeps the vlqi result in a register past the restore), which a volatile
   asm, a scheduling barrier in GCC 2.9, cannot reproduce (scores 11 and 4 with volatile). A
   non-volatile read is CSE'd and hoisted out of loops, so it is not for polling a register in a
   loop. The write has no outputs and is therefore volatile.
   Evidence: devvu0.c / devvu1.c (vi0-vi22, vi26, vi28, vi29, vi31), graphdev sceGsSyncPath
   (vi29), sceVu0MemWriteQ/ReadQ (vi1). Proved by (byte-identical): sceDevVu0CheckBusy, Reset,
   Pause, PutDBit, PutTBit, GetDBit, GetTBit, Sync, GetTpc, GetCnd (vi0-vi18, vi20-vi22, vi26, vi28,
   vi29); sceVuCheckBusy, sceDevVu1Reset, Pause, PutDBit, PutTBit, GetDBit, GetTBit, Sync, Exec
   (vi28, vi29, vi31); sceVu0MemWriteQ, sceVu0MemReadQ (vi1). */
#define EE_CFC2_VI(dst, n) __asm__("cfc2 %0, $vi" #n : "=r"(dst))
#define EE_CTC2_VI(x, n) __asm__ volatile("ctc2 %0, $vi" #n : : "r"(x))

/* EE_QMFC2_VF(dst, n) / EE_QMTC2_VF(x, n) (statement macros): 128-bit move from / to VU0
   float register $vf<n> through an allocated EE GPR (n literal; dst a 128-bit lvalue, read as
   a non-volatile asm like EE_CFC2_VI).
   Models: qmfc2 rX,$vf<n> / qmtc2 rX,$vf<n>
   EE_VSQI_VF1_VI1 / EE_VLQI_VF1_VI1 (statement macros): store / load $vf1 to / from VU0 data
   memory at $vi1, post-incrementing $vi1.  Models: vsqi.xyzw $vf1,($vi1++) / vlqi.xyzw $vf1,($vi1++)
   Evidence: sceVu0MemWriteQ / sceVu0MemReadQ (devvu1.c): the saved vi1/vf1, the data and the
   address are compiler-allocated (a2, a1, v0, a0) and compiler code (stack copy, andi of the
   u_short address) is scheduled between the COP2 moves, so the body is separate asm statements
   (not one block). Proved by: sceVu0MemWriteQ, sceVu0MemReadQ. */
#define EE_QMFC2_VF(dst, n) __asm__("qmfc2 %0, $vf" #n : "=r"(dst))
#define EE_QMTC2_VF(x, n) __asm__ volatile("qmtc2 %0, $vf" #n : : "r"(x))
#define EE_VSQI_VF1_VI1() __asm__ volatile("vsqi.xyzw $vf1, ($vi1++)" : : : "memory")
#define EE_VLQI_VF1_VI1() __asm__ volatile("vlqi.xyzw $vf1, ($vi1++)" : : : "memory")

/* EE_VU0_FBRST_RESET (statement macro): libvu0.c sceVpu0Reset's VU0 reset: set FBRST.RS0
   (bit 1) of $vi28 and wait for COP2 with sync.p.
   Models: cfc2 t0,$vi28 ; ori t0,t0,0x2 ; ctc2 t0,$vi28 ; sync.p
   t0 ($8) is written in the SDK asm text, not allocated: with an allocated scratch GCC picks
   a different register (score 3). Evidence: 1 occurrence (sceVpu0Reset 0x3017d8; single-site,
   like EE_VU0_LOAD_MATRIX_BLOCK19). Proved by: sceVpu0Reset. */
#define EE_VU0_FBRST_RESET() \
    __asm__ volatile("cfc2 $8, $vi28\n\tori $8, $8, 0x2\n\tctc2 $8, $vi28\n\tsync.p" : : : "$8")

/* EE_VU1_FBRST_RESET(reg) (statement macro): graphdev.c sceGsResetPath's VU1 reset: set
   FBRST.RS1 (bit 9) of $vi28 and wait for COP2 with sync.p, through the C variable reg, which
   the SDK asm uses as both input and output (the original initialises it to 0 first: the
   `move a0,zero` before the sequence).
   Models: cfc2 rX,$vi28 ; ori rX,rX,0x200 ; ctc2 rX,$vi28 ; sync.p   (rX allocated: a0)
   The SYNC before it in sceGsResetPath is a separate EE_SYNC (a single asm with both does not
   reproduce the register choice). Evidence: 1 occurrence (sceGsResetPath 0x2fc7e0).
   Proved by: sceGsResetPath. */
#define EE_VU1_FBRST_RESET(reg) \
    __asm__ volatile("cfc2 %0, $vi28\n\tori %0, %0, 0x200\n\tctc2 %0, $vi28\n\tsync.p" \
        : "=r"(reg) : "0"(reg))

/* EE_UMUL_PPMM (statement macro): gcc 2.95 longlong.h umul_ppmm for MIPS:
   (w1:w0) = u * v, unsigned 32x32->64, result read from HI/LO by the compiler.
   Models: multu u,v ; (compiler) mflo w0 ; mfhi w1   - the asm text, constraints ("=l", "=h",
   "d", "d") and the non-volatile asm are exactly longlong.h's. Use: `#define umul_ppmm
   EE_UMUL_PPMM` before including include/libgcc2.h, which then also builds __umulsidi3 from it
   as longlong.h does. Evidence: libgcc2 __muldi3 (via __umulsidi3), __divdi3, __moddi3,
   __udivdi3, __umoddi3 (via __udivmoddi4); proved by all five (byte-identical). */
#define EE_UMUL_PPMM(w1, w0, u, v) \
    __asm__ ("multu %2,%3" \
             : "=l" ((unsigned int) (w0)), \
               "=h" ((unsigned int) (w1)) \
             : "d" ((unsigned int) (u)), \
               "d" ((unsigned int) (v)))

/* ==========================================================================================
 * Wave 5 (root): game-code VU0 sequences requested by wave-5 agents.
 * ========================================================================================== */

/* EE_VU0_INIT_REGS(sc, cc, m1, at, pi2, pi, mpi, hpi) (statement macro): vu0lib.c init_vu0_regs's
   preload of the VU0 constant registers used by the sin/cos/atan2 macros: vf31 = (0,0,0,1),
   vf28 sin coefficients, vf29 cos coefficients, vf30 = -1, vf25-27 atan coefficients (3 rows),
   vf21 = 2pi, vf22 = pi, vf23 = -pi, vf24 = pi/2. Each argument is the address of a 16-byte
   row (at: 3 rows); the base registers are compiler-allocated "r" operands (sp, a4, a3, a2, a1,
   a0, v1, v0 in the original), the VF registers are fixed by the VU0 register convention the
   other vu0 macros rely on.
   Models: vsub.xyzw vf31,vf0,vf0 ; lqc2 vf28,0(r0) ; lqc2 vf29,0(r1) ; lqc2 vf30,0(r2) ;
           lqc2 vf25,0(r3) ; lqc2 vf26,16(r3) ; lqc2 vf27,32(r3) ; lqc2 vf21,0(r4) ;
           lqc2 vf22,0(r5) ; lqc2 vf23,0(r6) ; lqc2 vf24,0(r7) ; vaddw.xyzw vf31,vf31,vf0w
   Evidence: 1 occurrence (init_vu0_regs 0x247d78-0x247da4; `vaddw.xyzw $vf31` occurs once in
   .text). Proved by: init_vu0_regs (byte-identical, owned .rodata MATCH). */
#define EE_VU0_INIT_REGS(sc, cc, m1, at, pi2, pi, mpi, hpi) \
    __asm__ volatile( \
        "vsub.xyzw $vf31, $vf0, $vf0\n\t" \
        "lqc2 $vf28, 0(%0)\n\tlqc2 $vf29, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\t" \
        "lqc2 $vf25, 0(%3)\n\tlqc2 $vf26, 16(%3)\n\tlqc2 $vf27, 32(%3)\n\t" \
        "lqc2 $vf21, 0(%4)\n\tlqc2 $vf22, 0(%5)\n\tlqc2 $vf23, 0(%6)\n\tlqc2 $vf24, 0(%7)\n\t" \
        "vaddw.xyzw $vf31, $vf31, $vf0w" \
        : : "r"(sc), "r"(cc), "r"(m1), "r"(at), "r"(pi2), "r"(pi), "r"(mpi), "r"(hpi))

/* ee_vu0_apply_matrix_trans (requested by wave-6 big5d; byte-identical user: calc_unit_matrix):
   out = m * n[3] (the translation row, offset 48, of a second matrix n), via vf1..vf4 / vf8.
   Models: lqc2 vf1,0(m) ; lqc2 vf2,16(m) ; lqc2 vf3,32(m) ; lqc2 vf4,48(m) ; lqc2 vf8,48(n) ;
           vmulax.xyzw ACC,vf1,vf8x ; vmadday.xyzw ACC,vf2,vf8y ; vmaddaz.xyzw ACC,vf3,vf8z ;
           vmaddw.xyzw vf12,vf4,vf8w ; vnop ; vnop ; vnop ; sqc2 vf12,0(out)
   Evidence: 1 occurrence (calc_unit_matrix 0x211510); GPRs compiler-allocated.
   Proved by: calc_unit_matrix. */
static __inline__ void ee_vu0_apply_matrix_trans(void *out, const void *m, const void *n)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%1)\n\tlqc2 vf2, 16(%1)\n\tlqc2 vf3, 32(%1)\n\tlqc2 vf4, 48(%1)\n\t"
        "lqc2 vf8, 48(%2)\n\t"
        "vmulax.xyzw ACC, vf1, vf8x\n\tvmadday.xyzw ACC, vf2, vf8y\n\t"
        "vmaddaz.xyzw ACC, vf3, vf8z\n\tvmaddw.xyzw vf12, vf4, vf8w\n\t"
        "vnop\n\tvnop\n\tvnop\n\tsqc2 vf12, 0(%0)"
        : : "r"(out), "r"(m), "r"(n) : "memory");
}

/* EE_COPY_MATRIX3_VF0ROW(dst, src) (statement macro): copy rows 0-2 of a 4x4 float matrix and set
   row 3 to VF0 = (0,0,0,1), as one block in the style of sceVu0CopyMatrix (lq/sq through fixed
   a2,a3,t0,t1 in the asm text).
   Models: lq $6,0(src) ; lq $7,16(src) ; lq $8,32(src) ; qmfc2 $9,$vf0 ;
           sq $6,0(dst) ; sq $7,16(dst) ; sq $8,32(dst) ; sq $9,48(dst)
   Evidence: 1 occurrence (init_env_packet 0x2273fc; dst = sp, src = s0); the fixed $6-$9 and the
   argument setup staying after the stores show a single volatile asm block.
   Proved by: init_env_packet. */
#define EE_COPY_MATRIX3_VF0ROW(dst, src) \
    __asm__ volatile("lq $6, 0(%1)\n\tlq $7, 16(%1)\n\tlq $8, 32(%1)\n\tqmfc2 $9, $vf0\n\t" \
        "sq $6, 0(%0)\n\tsq $7, 16(%0)\n\tsq $8, 32(%0)\n\tsq $9, 48(%0)" \
        : : "r"(dst), "r"(src) : "$6", "$7", "$8", "$9", "memory")

/* EE_COPY_MATRIX(dst, src) (statement macro): copy a whole 4x4 float matrix as one block, the
   inline body of sceVu0CopyMatrix (lq/sq through fixed a2,a3,t0,t1 in the asm text).
   Models: lq $6,0(src) ; lq $7,16(src) ; lq $8,32(src) ; lq $9,48(src) ;
           sq $6,0(dst) ; sq $7,16(dst) ; sq $8,32(dst) ; sq $9,48(dst)
   Evidence: SetArrow2 bank copy (round 2, lane D). Full-matrix sibling of EE_COPY_MATRIX3_VF0ROW. */
#define EE_COPY_MATRIX(dst, src) \
    __asm__ volatile("lq $6, 0(%1)\n\tlq $7, 16(%1)\n\tlq $8, 32(%1)\n\tlq $9, 48(%1)\n\t" \
        "sq $6, 0(%0)\n\tsq $7, 16(%0)\n\tsq $8, 32(%0)\n\tsq $9, 48(%0)" \
        : : "r"(dst), "r"(src) : "$6", "$7", "$8", "$9", "memory")

/* ee_vu0_store_vumem_viadd (requested by wave-6 big5d; byte-identical user: init_charsel):
   the ee_vu0_store_vumem sequence with `viadd vi1,vi0,vi1` and two vnops in place of the
   second three-vnop run.
   Models: lqc2 vf1,0(vec) ; mfc1 t1,f ; qmtc2 t1,vf2 ; vftoi0.xyzw vf2,vf2 ; vnop x3 ;
           vmtir vi1,vf2x ; viadd vi1,vi0,vi1 ; vnop ; vnop ; vsqi.xyzw vf1,(vi1++)
   Evidence: 1 occurrence (init_charsel 0x295ffc); t1 as in ee_vu0_store_vumem.
   Proved by: init_charsel. */
static __inline__ void ee_vu0_store_vumem_viadd(const void *vec, float addr)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%0)\n\tmfc1 $9, %1\n\tqmtc2 $9, vf2\n\tvftoi0.xyzw vf2, vf2\n\t"
        "vnop\n\tvnop\n\tvnop\n\tvmtir vi1, vf2x\n\tviadd vi1, vi0, vi1\n\tvnop\n\tvnop\n\t"
        "vsqi.xyzw vf1, (vi1++)"
        : : "r"(vec), "f"(addr) : "$9", "memory");
}

/* ==========================================================================================
 * wave 5 lib-LA: further Sony SDK eekernel.h sequences (EE_MFC0_STATUS).
 * Same documentation standard as the wave-4 section above.
 * Not added: EE_NOPDELAY. The libcdvd/libkernel bind-retry wait (lui 0x10 ; li -1 ; addiu -1 ;
 * 5 x nop ; bne ; addiu) is the plain C loop `i = 0x100000; while (i--);`: its 2-insn noreorder
 * body is padded to 7 insns by as 2.9-ee-991111a's short-loop workaround, exactly the five NOPs
 * (sceSifExecRequest reaches score 14 with it, the remaining diff being register allocation).
 * ========================================================================================== */

/* EE_MFC0_STATUS(dst) (statement macro): read the COP0 Status register ($12) into the lvalue
   dst, as the SDK's `asm volatile("mfc0 %0, $12" : "=r"(x))` before a conditional DI()
   (Status.EIE, bit 16). dst is written directly by the asm (as EE_CFC2_VI): an expression form
   through a temporary gives `mfc0 v1,$12 ; and s0,v1,v0` (score 2 in DisableIntc).
   Models: mfc0 rX,$12   (rX allocated)
   Volatile: it reads a register the hardware changes (and DI/EI change), so it must neither be
   CSE'd nor moved across the EE_DI/EE_EI asm.
   Evidence: 7 occurrences outside the EE_DI loop body, all `mfc0 s0,$12 ; lui v0,0x1 ;
   and s0,s0,v0` at function entry: sbrk 0x32544c, DisableIntc 0x3255fc, EnableIntc 0x325664,
   DisableDmac 0x3256cc, EnableDmac 0x325734, SetAlarm 0x3257a0, ReleaseAlarm 0x32580c
   (s0 as allocated: the masked value lives across the kernel call; no register is fixed here).
   Proved by: sbrk, DisableIntc, EnableIntc, DisableDmac, EnableDmac, SetAlarm, ReleaseAlarm
   (all 7 occurrences, byte-identical). */
#define EE_MFC0_STATUS(dst) __asm__ volatile("mfc0 %0, $12" : "=r"(dst))

/* ==========================================================================================
 * wave 5 lib-LB (requests from lib agent LB; devvu0.c and graphdev.c of the Sony EE SDK).
 * Same documentation standard as the wave-4 SDK section above; occurrence counts are over the
 * whole original .text.
 * ========================================================================================== */

/* EE_VCALLMSR_VI27 (statement macro): start VU0 micro program at CMSAR0 (devvu0.c).
   Models: vcallmsr $vi27   (4a00d839)
   Evidence: 1 occurrence in .text (sceDevVu0Exec 0x2ff42c, in the jr delay slot after
   `ctc2 a0,$vi27`, which is the separate EE_CTC2_VI(addr, 27)). No GPR.
   Proved by: sceDevVu0Exec. */
#define EE_VCALLMSR_VI27() __asm__ volatile("vcallmsr $vi27")

/* EE_CFC2_VI_POLL(dst, n) (statement macro): volatile read of VU0 integer / control register
   $vi<n> (n literal) into the lvalue dst, for polling a status register in a loop (graphdev.c
   sceGsSyncPath, VU1 busy wait on VPU-STAT).
   Models: cfc2 rX,$vi<n>   (rX allocated: a2 at all three sceGsSyncPath sites)
   EE_CFC2_VI above is non-volatile on purpose (it must be scheduled across stores), so GCC
   CSEs it with the read before the loop and hoists it out of the loop: the polled re-read is
   lost (one cfc2 instead of two, score 217 with everything else equal). The SDK asm here is
   `asm volatile`, written once before the loop and once at the end of the loop body (GCC never
   copies a loop exit test that holds an asm with operands, see EE_SYSCALL).
   Evidence: sceGsSyncPath 0x2fcc8c (before the loop), 0x2fccac (in the loop), 0x2fce88 (the
   mode != 0 status path; same asm statement in the SDK source). The other $vi29 reads in .text
   (devvu0/devvu1 0x2ff280, 0x2ff3e0, 0x2ff690, 0x2ff890) are single non-polling reads proved
   with EE_CFC2_VI.
   Proved by: sceGsSyncPath. */
#define EE_CFC2_VI_POLL(dst, n) __asm__ volatile("cfc2 %0, $vi" #n : "=r"(dst))

/* EE_SQC2_VF(n, base, off) (statement macro): store VU0 float register $vf<n> (n literal) to
   off(base), off a literal byte offset; base is a compiler-allocated GPR.
   Models: sqc2 $vf<n>,off(rB)
   EE_SQC2_VF0_VF31(base) (statement macro): the devvu0.c register dump, $vf0..$vf31 to
   base+0x000..base+0x1f0, as 32 separate one-instruction asm statements.
   Models: sqc2 $vf0,0x0(rB) ; sqc2 $vf1,0x10(rB) ; ... ; sqc2 $vf31,0x1f0(rB)
   Evidence: 1 occurrence of the block in .text (sceDevVu0PutCnd 0x2ff544..0x2ff5c0, rB = s0,
   a copy of the cnd pointer kept in s1; no other sqc2 of $vf31, and no lqc2 $vf0..$vf31 block,
   exists in .text). Separate statements, not one asm block: the base copy then has 32 uses,
   so global-alloc gives it s0 ahead of cnd (s1) as in the original; a single block with one
   use swaps s0/s1 (score 58-69).
   Proved by: sceDevVu0PutCnd. */
#define EE_SQC2_VF(n, base, off) \
    __asm__ volatile("sqc2 $vf" #n ", " #off "(%0)" : : "r"(base) : "memory")
#define EE_SQC2_VF0_VF31(base) \
    do { \
        EE_SQC2_VF(0, base, 0x0); EE_SQC2_VF(1, base, 0x10); EE_SQC2_VF(2, base, 0x20); \
        EE_SQC2_VF(3, base, 0x30); EE_SQC2_VF(4, base, 0x40); EE_SQC2_VF(5, base, 0x50); \
        EE_SQC2_VF(6, base, 0x60); EE_SQC2_VF(7, base, 0x70); EE_SQC2_VF(8, base, 0x80); \
        EE_SQC2_VF(9, base, 0x90); EE_SQC2_VF(10, base, 0xa0); EE_SQC2_VF(11, base, 0xb0); \
        EE_SQC2_VF(12, base, 0xc0); EE_SQC2_VF(13, base, 0xd0); EE_SQC2_VF(14, base, 0xe0); \
        EE_SQC2_VF(15, base, 0xf0); EE_SQC2_VF(16, base, 0x100); EE_SQC2_VF(17, base, 0x110); \
        EE_SQC2_VF(18, base, 0x120); EE_SQC2_VF(19, base, 0x130); EE_SQC2_VF(20, base, 0x140); \
        EE_SQC2_VF(21, base, 0x150); EE_SQC2_VF(22, base, 0x160); EE_SQC2_VF(23, base, 0x170); \
        EE_SQC2_VF(24, base, 0x180); EE_SQC2_VF(25, base, 0x190); EE_SQC2_VF(26, base, 0x1a0); \
        EE_SQC2_VF(27, base, 0x1b0); EE_SQC2_VF(28, base, 0x1c0); EE_SQC2_VF(29, base, 0x1d0); \
        EE_SQC2_VF(30, base, 0x1e0); EE_SQC2_VF(31, base, 0x1f0); \
    } while (0)

/* ==========================================================================================
 * wave 6 big4: CClothObj::CalcNormalVector (ClothObj.cpp) software-pipelined VU0 normal loop.
 * Same documentation standard as the wave-4/5 sections above. VF registers are fixed by the
 * VU0 convention of the loop (vf1-vf4 corners, vf5/vf6 edges, vf7 cross product, vf8/vf9 squared
 * length, vf10/vf11 delay line, vf12 normal); every GPR is a compiler-allocated "r" operand.
 * The loop is a 4-stage pipeline: iteration k loads/subtracts quad k, crosses quad k-1, takes
 * the rsqrt of quad k-2 and stores the normal of quad k-3 through `out` (a 4-entry ring of
 * destination pointers kept in C). The C loop, ring indexing and address setup are compiler code.
 * No "memory" clobber (unlike the older VU0 macros): the original hoists the loop-invariant
 * loads data->count and data->flags out of the loop across these asm statements, which GCC 2.9
 * loop.c refuses to do across a memory clobber (CalcNormalVector score 157 with it, 150 without,
 * the difference being exactly those two hoisted loads). The asm stays volatile, so it is never
 * deleted or reordered against the other asm statements of the loop.
 * ROOT REVIEW: proven - CalcNormalVector__9CClothObj is byte-identical through these macros (wave 6 big4d).
 * ========================================================================================== */

/* EE_VU0_NORMAL_PIPE_INIT (statement macro): clear the pipeline's output register.
   Models: vmulx.xyzw vf12,vf0,vf0x   (4be00318)
   Evidence: 1 occurrence in .text (CalcNormalVector__9CClothObj 0x2e61cc, before the loop);
   no GPR.
   Proved by: CalcNormalVector__9CClothObj. */
#define EE_VU0_NORMAL_PIPE_INIT() __asm__ volatile("vmulx.xyzw vf12, vf0, vf0x")

/* EE_VU0_NORMAL_PIPE_STEP(out, p0, p1, p2, p3) (statement macro): one steady-state iteration.
   vf5 = *p1 - *p0, vf6 = *p3 - *p2 (new quad); vf7 = vf5' x vf6' (previous quad);
   vf8 = vf7*vf7 with vf8.x += vf8.y; vf9.x = vf8'.x + vf8'.z; Q = 1/sqrt(vf9'.x);
   vf12 = vf11 * Q (vf11 = vf10' = vf7'' delay line); *out = vf12 (normal of quad k-3).
   Models: vopmula.xyz ACC,vf6,vf5 ; lqc2 vf1,0(p0) ; vopmsub.xyz vf7,vf5,vf6 ; lqc2 vf2,0(p1) ;
           vaddz.x vf9,vf8,vf8z ; lqc2 vf3,0(p2) ; vmulq.xyz vf12,vf11,Q ; lqc2 vf4,0(p3) ;
           vsub.xyzw vf5,vf2,vf1 ; vmul.xyz vf8,vf7,vf7 ; vrsqrt Q,vf0w,vf9x ;
           vmove.xyz vf11,vf10 ; vsub.xyzw vf6,vf4,vf3 ; vmove.xyz vf10,vf7 ;
           sqc2 vf12,0(out) ; vaddy.x vf8,vf8,vf8y
   Evidence: 1 occurrence in .text (CalcNormalVector__9CClothObj 0x2e62b4-0x2e62f0; out = v1,
   p0..p3 = t6, a2, a3, a1 as allocated). vopmula occurs 3 times in .text, two of them here.
   Proved by: CalcNormalVector__9CClothObj. */
#define EE_VU0_NORMAL_PIPE_STEP(out, p0, p1, p2, p3) \
    __asm__ volatile( \
        "vopmula.xyz ACC, vf6, vf5\n\tlqc2 vf1, 0(%1)\n\t" \
        "vopmsub.xyz vf7, vf5, vf6\n\tlqc2 vf2, 0(%2)\n\t" \
        "vaddz.x vf9, vf8, vf8z\n\tlqc2 vf3, 0(%3)\n\t" \
        "vmulq.xyz vf12, vf11, Q\n\tlqc2 vf4, 0(%4)\n\t" \
        "vsub.xyzw vf5, vf2, vf1\n\tvmul.xyz vf8, vf7, vf7\n\t" \
        "vrsqrt Q, vf0w, vf9x\n\tvmove.xyz vf11, vf10\n\t" \
        "vsub.xyzw vf6, vf4, vf3\n\tvmove.xyz vf10, vf7\n\t" \
        "sqc2 vf12, 0(%0)\n\tvaddy.x vf8, vf8, vf8y" \
        : : "r"(out), "r"(p0), "r"(p1), "r"(p2), "r"(p3))

/* EE_VU0_NORMAL_PIPE_DRAIN(out) (statement macro): one drain iteration after the last quad
   (no new loads; waits for the rsqrt of the previous iteration).
   Models: vopmula.xyz ACC,vf6,vf5 ; vopmsub.xyz vf7,vf5,vf6 ; vaddz.x vf9,vf8,vf8z ; vwaitq ;
           vmulq.xyz vf12,vf11,Q ; vmul.xyz vf8,vf7,vf7 ; vrsqrt Q,vf0w,vf9x ;
           vmove.xyz vf11,vf10 ; vmove.xyz vf10,vf7 ; sqc2 vf12,0(out) ; vaddy.x vf8,vf8,vf8y
   Evidence: 1 occurrence in .text (CalcNormalVector__9CClothObj 0x2e634c-0x2e6374; out = v1
   as allocated); the vwaitq is in the original at this (only) occurrence.
   Proved by: CalcNormalVector__9CClothObj. */
#define EE_VU0_NORMAL_PIPE_DRAIN(out) \
    __asm__ volatile( \
        "vopmula.xyz ACC, vf6, vf5\n\tvopmsub.xyz vf7, vf5, vf6\n\t" \
        "vaddz.x vf9, vf8, vf8z\n\tvwaitq\n\tvmulq.xyz vf12, vf11, Q\n\t" \
        "vmul.xyz vf8, vf7, vf7\n\tvrsqrt Q, vf0w, vf9x\n\t" \
        "vmove.xyz vf11, vf10\n\tvmove.xyz vf10, vf7\n\t" \
        "sqc2 vf12, 0(%0)\n\tvaddy.x vf8, vf8, vf8y" \
        : : "r"(out))

/* ==========================================================================================
 * wave 6 big2: EulerClothObj.cpp interaction blocks (root authority for this task; analysis by
 * wave-5 g2c). Each primitive is the single inline-asm statement of one CEuler*Interaction
 * method; VF registers are fixed, every GPR and FPR is an operand allocated by the compiler.
 * Occurrence counts are over the whole original .text (objdump -m mips:5900).
 * ROOT REVIEW: EE_VU0_EULER_SPRING is proven (Calculate__23CEulerSpringInteraction exact-macro).
 * EE_VU0_EULER_GLOBAL_FORCE is proven (Calculate__23CEulerGlobalInteraction exact-macro, wave 6 big2b; operand
 * form unchanged, the original register choice comes from the C statement order).
 * ========================================================================================== */

/* EE_VU0_EULER_GLOBAL_FORCE (statement macro): force[i].xyz = gravity.xyz
       + coef.y * (wind - position[i]).xyz
       + velocity[i].xyz * coef.x * (velocity[i] . (wind - position[i])).xyz,  i = 0 .. count-1
   (CEulerGlobalInteraction::Calculate: gravity plus wind drag on every particle).
   Models: lqc2 vf29,0(gravity) ; lqc2 vf30,0(wind) ; lqc2 vf31,0(coef) ;
           lqc2 vf2,0(position) ; lqc2 vf3,0(velocity) ;
       1:  vsub.xyz vf5,vf30,vf2 ; addi count,count,-1 ; vmulx.xyz vf7,vf3,vf31x ;
           addi position,position,16 ; vnop ; addi velocity,velocity,16 ;
           vmulaw.xyz ACC,vf29,vf0w ; vmul.xyz vf6,vf3,vf5 ; vmadday.xyz ACC,vf5,vf31y ;
           vmaddax.xyz ACC,vf7,vf6x ; vmadday.xyz ACC,vf7,vf6y ; vmaddz.xyz vf4,vf7,vf6z ;
           lqc2 vf2,0(position) ; lqc2 vf3,0(velocity) ; sqc2 vf4,0(force) ;
           bnez count,1b ; addi force,force,16 (delay slot) ; vnop
   Evidence: 1 occurrence, CEulerGlobalInteraction::Calculate 0x2eaa68 (block 0x2eab00-0x2eab58;
   vmulaw.xyz ACC,vf29,vf0w occurs nowhere else). Original operands: count t0, position a2,
   velocity v1, force v0, gravity t1, wind sp, coef a3.
   Hand-scheduled noreorder block (PROCESS.md 3, single asm block): the loop uses `addi` (GCC
   emits addiu), interleaves the counter/pointer bumps with VU0 ops, puts the force bump in the
   bnez delay slot and ends with a VNOP no compiler emits. It is the one primitive with a branch.
   The pointer and counter operands are inputs that the block advances, as in the original (a
   7-operand asm cannot declare them "+r": GCC 2.9 allows at most 10 operands): the statement
   must be the last use of force, position, velocity and count. */
#define EE_VU0_EULER_GLOBAL_FORCE(force, position, velocity, count, gravity, wind, coef) \
    __asm__ volatile( \
        "lqc2 vf29, 0(%4)\n\tlqc2 vf30, 0(%5)\n\tlqc2 vf31, 0(%6)\n\t" \
        "lqc2 vf2, 0(%1)\n\tlqc2 vf3, 0(%2)\n\t" \
        ".set noreorder\n" \
        "1:\n\t" \
        "vsub.xyz vf5, vf30, vf2\n\taddi %3, %3, -1\n\t" \
        "vmulx.xyz vf7, vf3, vf31x\n\taddi %1, %1, 16\n\t" \
        "vnop\n\taddi %2, %2, 16\n\t" \
        "vmulaw.xyz ACC, vf29, vf0w\n\tvmul.xyz vf6, vf3, vf5\n\t" \
        "vmadday.xyz ACC, vf5, vf31y\n\tvmaddax.xyz ACC, vf7, vf6x\n\t" \
        "vmadday.xyz ACC, vf7, vf6y\n\tvmaddz.xyz vf4, vf7, vf6z\n\t" \
        "lqc2 vf2, 0(%1)\n\tlqc2 vf3, 0(%2)\n\tsqc2 vf4, 0(%0)\n\t" \
        "bnez %3, 1b\n\taddi %0, %0, 16\n\t" \
        "vnop\n\t" \
        ".set reorder" \
        : : "r"(force), "r"(position), "r"(velocity), "r"(count), \
            "r"(gravity), "r"(wind), "r"(coef) : "memory")

/* EE_VU0_EULER_SPRING (statement macro): damped spring between particles 0 and 1.
   d = pos1 - pos0, dv = vel1 - vel0, coef = (-rest length, stiffness, damping, -1);
   F.xyz = stiffness * d * (1 - length / |d|) + damping * d * (d . dv) / |d|^2;
   force0.xyz += F, force1.xyz -= F. `coef` is also the 16-byte scratch for 1/|d|^2.
   Models: lqc2 vf1,0(pos0) ; lqc2 vf3,0(pos1) ; lqc2 vf2,0(vel0) ; lqc2 vf4,0(vel1) ;
           vsub.xyzw vf5,vf3,vf1 ; lqc2 vf31,0(coef) ; vsub.xyzw vf6,vf4,vf2 ;
           vmul.xyz vf7,vf5,vf5 ; vmul.xyz vf8,vf5,vf6 ; vmulz.xyz vf10,vf5,vf31z ; vnop ;
           vaddy.x vf7,vf7,vf7y ; vmulax.xyz ACC,vf10,vf8x ; vmadday.xyz ACC,vf10,vf8y ;
           vmaddz.xyz vf10,vf10,vf8z ; vaddz.x vf7,vf7,vf7z ; vmulay.xyz ACC,vf5,vf31y ;
           vmuly.xyz vf11,vf5,vf31y ; vrsqrt Q,vf31x,vf7x ;
           sqc2 vf7,0(coef) ; lwc1 fd,0(coef) ; div.s fq,one,fd ; swc1 fq,0(coef) ;
           lqc2 vf7,0(coef) ; vmaddax.xyz ACC,vf10,vf7x ; vwaitq ; vmaddq.xyz vf11,vf11,Q ;
           lqc2 vf12,0(force0) ; lqc2 vf13,0(force1) ; vadd.xyz vf12,vf12,vf11 ;
           vsub.xyz vf13,vf13,vf11 ; sqc2 vf12,0(force0) ; sqc2 vf13,0(force1)
   Evidence: 1 occurrence, CEulerSpringInteraction::Calculate 0x2eab70 (block 0x2eabf0-0x2eac70;
   vrsqrt Q,vf31x,vf7x and vmaddq.xyz vf11,vf11,Q occur nowhere else). Original operands:
   pos0 t1, pos1 t2, vel0 t0, vel1 a1, coef sp, force0 v1, force1 v0, one f0 (lui/mtc1 1.0
   before the block), fd f1, fq f2. The div.s at 0x2eac44 is the only one of the 431 div.s in
   .text without the `nop; nop` prefix (see ee_div_s), so it is part of the asm text, not
   compiler output; fd/fq are early-clobber FPR outputs (quotient first). */
#define EE_VU0_EULER_SPRING(pos0, pos1, vel0, vel1, coef, force0, force1, one) \
    { \
        float ee_spring_q, ee_spring_d; \
        __asm__ volatile( \
            "lqc2 vf1, 0(%2)\n\tlqc2 vf3, 0(%3)\n\tlqc2 vf2, 0(%4)\n\tlqc2 vf4, 0(%5)\n\t" \
            "vsub.xyzw vf5, vf3, vf1\n\tlqc2 vf31, 0(%6)\n\tvsub.xyzw vf6, vf4, vf2\n\t" \
            "vmul.xyz vf7, vf5, vf5\n\tvmul.xyz vf8, vf5, vf6\n\tvmulz.xyz vf10, vf5, vf31z\n\tvnop\n\t" \
            "vaddy.x vf7, vf7, vf7y\n\tvmulax.xyz ACC, vf10, vf8x\n\tvmadday.xyz ACC, vf10, vf8y\n\t" \
            "vmaddz.xyz vf10, vf10, vf8z\n\tvaddz.x vf7, vf7, vf7z\n\tvmulay.xyz ACC, vf5, vf31y\n\t" \
            "vmuly.xyz vf11, vf5, vf31y\n\tvrsqrt Q, vf31x, vf7x\n\t" \
            "sqc2 vf7, 0(%6)\n\tlwc1 %1, 0(%6)\n\tdiv.s %0, %9, %1\n\tswc1 %0, 0(%6)\n\tlqc2 vf7, 0(%6)\n\t" \
            "vmaddax.xyz ACC, vf10, vf7x\n\tvwaitq\n\tvmaddq.xyz vf11, vf11, Q\n\t" \
            "lqc2 vf12, 0(%7)\n\tlqc2 vf13, 0(%8)\n\tvadd.xyz vf12, vf12, vf11\n\tvsub.xyz vf13, vf13, vf11\n\t" \
            "sqc2 vf12, 0(%7)\n\tsqc2 vf13, 0(%8)" \
            : "=&f"(ee_spring_q), "=&f"(ee_spring_d) \
            : "r"(pos0), "r"(pos1), "r"(vel0), "r"(vel1), "r"(coef), "r"(force0), "r"(force1), "f"(one) \
            : "memory"); \
    }

/* ==========================================================================================
 * wave 6 big7 (stageclp.c requests from big7; same documentation standard as wave 4/5).
 * ========================================================================================== */

/* EE_VU0_LOAD_WC_MATRICES(m1, m2) (statement macro): the statement form of
   ee_vu0_load_wc_matrices above (same asm text, operands and clobber): VF1..VF4 = m1 rows,
   VF5..VF8 = m2 rows. Bases are compiler-allocated "r" operands.
   Models: lqc2 vf1,0(m1) ; lqc2 vf2,16(m1) ; lqc2 vf3,32(m1) ; lqc2 vf4,48(m1) ;
           lqc2 vf5,0(m2) ; lqc2 vf6,16(m2) ; lqc2 vf7,32(m2) ; lqc2 vf8,48(m2)
   Why a statement form: GCC 2.9 cross-jumping compares ASM_OPERANDS including their source
   line (see EE_VSUB_XYZW below), so the two draw-list flushes of general_object_clip2 that
   both expand the inline function are merged into one copy; the original keeps both.
   Evidence: general_object_clip2 0x252350 holds two complete copies of the flush
   (0x252504 and 0x252960, bases a0/v1, each after its own `jal draw_stage_by_link_base`),
   same VF registers and order as the 6 occurrences listed for the inline form; with the inline
   form the two are merged (general_object_clip2 189, 56 with this macro).
   Proved by: vertex_anim_object_clip2 0x253738 (byte-identical through STAGE_PUSH_LINK in
   include/037_stageclp.h). */
#define EE_VU0_LOAD_WC_MATRICES(m1, m2) \
    __asm__ volatile( \
        "lqc2 vf1, 0(%0)\n\tlqc2 vf2, 16(%0)\n\tlqc2 vf3, 32(%0)\n\tlqc2 vf4, 48(%0)\n\t" \
        "lqc2 vf5, 0(%1)\n\tlqc2 vf6, 16(%1)\n\tlqc2 vf7, 32(%1)\n\tlqc2 vf8, 48(%1)" \
        : : "r"(m1), "r"(m2) : "memory")

/* EE_VU0_XZ_BOUNDS5(out, p0, p1, p2, p3, p4) (statement macro): x/z bounding rectangle of five
   points (stage_clip_and_draw: the four far-plane corners and the camera position).
   out = (max x, min z, max z, min x): x/z of out are the max over p0..p4, y/w are taken from the
   min vector by VMR32.yw. Bases are compiler-allocated "r" operands (sp, a0, v1, v0, s1 and out
   a1 in the original; out is the last operand because its address is formed last, 0x252b04).
   Models: lqc2 vf1,0(p0) ; lqc2 vf2,0(p1) ; lqc2 vf3,0(p2) ; lqc2 vf4,0(p3) ; lqc2 vf5,0(p4) ;
           vmax.xz vf6,vf1,vf2 ; vmax.xz vf6,vf6,vf3 ; vmax.xz vf6,vf6,vf4 ; vmax.xz vf6,vf6,vf5 ;
           vmini.xz vf7,vf1,vf2 ; vmini.xz vf7,vf7,vf3 ; vmini.xz vf7,vf7,vf4 ;
           vmini.xz vf7,vf7,vf5 ; vmr32.yw vf6,vf7 ; sqc2 vf6,0(out)
   Evidence: 1 occurrence (stage_clip_and_draw 0x252b08-0x252b44); `vmax.xz`, `vmini.xz` and
   `vmr32.yw` occur nowhere else in .text.
   Proved by: stage_clip_and_draw 0x2529e0 (byte-identical, wave 6 big7c). */
#define EE_VU0_XZ_BOUNDS5(out, p0, p1, p2, p3, p4) \
    __asm__ volatile( \
        "lqc2 vf1, 0(%0)\n\tlqc2 vf2, 0(%1)\n\tlqc2 vf3, 0(%2)\n\tlqc2 vf4, 0(%3)\n\tlqc2 vf5, 0(%4)\n\t" \
        "vmax.xz vf6, vf1, vf2\n\tvmax.xz vf6, vf6, vf3\n\tvmax.xz vf6, vf6, vf4\n\tvmax.xz vf6, vf6, vf5\n\t" \
        "vmini.xz vf7, vf1, vf2\n\tvmini.xz vf7, vf7, vf3\n\tvmini.xz vf7, vf7, vf4\n\tvmini.xz vf7, vf7, vf5\n\t" \
        "vmr32.yw vf6, vf7\n\tsqc2 vf6, 0(%5)" \
        : : "r"(p0), "r"(p1), "r"(p2), "r"(p3), "r"(p4), "r"(out) : "memory")

/* EE_VU0_SCALE_CLAMP_FTOI0(out, in, k) (statement macro): out = ftoi0(clamp(in * k.x, 0, k.y))
   on all four fields (stage_clip_and_draw: world bounds to draw-cell indices); out is an int[4].
   Bases are compiler-allocated "r" operands (in a1, k v0, out v1 in the original).
   Models: lqc2 vf1,0(in) ; lqc2 vf2,0(k) ; vmulx.xyzw vf1,vf1,vf2x ; vmaxx.xyzw vf1,vf1,vf0x ;
           vminiy.xyzw vf1,vf1,vf2y ; vftoi0.xyzw vf1,vf1 ; sqc2 vf1,0(out)
   Evidence: 1 occurrence (stage_clip_and_draw 0x252b60-0x252b7c); `vminiy.xyzw` occurs nowhere
   else in .text.
   Proved by: stage_clip_and_draw 0x2529e0 (byte-identical, wave 6 big7c). */
#define EE_VU0_SCALE_CLAMP_FTOI0(out, in, k) \
    __asm__ volatile( \
        "lqc2 vf1, 0(%1)\n\tlqc2 vf2, 0(%2)\n\tvmulx.xyzw vf1, vf1, vf2x\n\tvmaxx.xyzw vf1, vf1, vf0x\n\t" \
        "vminiy.xyzw vf1, vf1, vf2y\n\tvftoi0.xyzw vf1, vf1\n\tsqc2 vf1, 0(%0)" \
        : : "r"(out), "r"(in), "r"(k) : "memory")

/* ==========================================================================================
 * wave 6 big2e: CDiagonalHalfProjectionMatrix3N::Apply blocks inlined into CEulerClothObj::Tick
 * (EulerClothObj.cpp; root authority for this task; analysis by wave-6 big2d). VF registers are
 * fixed, every GPR is an operand allocated by the compiler. Occurrence counts are over the whole
 * original .text (objdump -m mips:5900).
 * ROOT REVIEW: the _NM forms below (EE_VU0_HALF_PROJECT_FLAG_NM, EE_VU0_PROJECT_XYZ_NM, EE_SQC2_VF_NM)
 * are proven by Tick__14CEulerClothObjf 0x2ea488 (check.py MATCH, wave 6 big2f). The clobbering forms
 * EE_VU0_HALF_PROJECT_FLAG / EE_VU0_PROJECT_XYZ carry the same instruction text but have NO
 * byte-identical user: they remain provisional (kept only for the probes at the end of this file).
 * ========================================================================================== */

/* EE_VU0_HALF_PROJECT_FLAG(flag, dir, vec) (statement macro): freedom-2 constraint of one particle.
   VF1 = *dir, VF2 = *vec, VF5.xyz = vec.xyz - dir.xyz * (dir . vec), VF5.w = vec.w,
   VF6.x = dir . vec; flag = the MAC flags of that last add (non-zero when dir . vec <= 0).
   The caller then stores VF5 (flag set) or VF2 (flag clear) back with EE_SQC2_VF.
   Models: lqc2 vf1,0(dir) ; lqc2 vf2,0(vec) ; vmul.xyz vf4,vf1,vf2 ; vmove.xyzw vf5,vf2 ; vnop ;
           vadda.xyz ACC,vf2,vf0 ; vaddz.x vf6,vf4,vf4z ; vmsubax.xyz ACC,vf1,vf4x ;
           vmsubay.xyz ACC,vf1,vf4y ; vmsubz.xyz vf5,vf1,vf4z ; vaddy.x vf6,vf6,vf4y ;
           vnop x5 ; cfc2 flag,$vi17
   Evidence: 1 occurrence, CEulerClothObj::Tick 0x2ea488 (block 0x2ea868-0x2ea8a8; dir a1,
   vec a0, flag v0). vmove.xyzw vf5,vf2, vadda.xyz ACC,vf2,vf0 and vmsubz.xyz vf5,vf1,vf4z occur
   nowhere else; cfc2 $vi17 occurs twice (the other is devvu0.c 0x2ff468). The flag is read in
   the block itself (five vnop then cfc2), and the stores after it are separate compiler-placed
   sqc2 (a branch on the flag between them), so the block ends at the cfc2. */
#define EE_VU0_HALF_PROJECT_FLAG(flag, dir, vec) \
    __asm__ volatile( \
        "lqc2 vf1, 0(%1)\n\tlqc2 vf2, 0(%2)\n\tvmul.xyz vf4, vf1, vf2\n\tvmove.xyzw vf5, vf2\n\tvnop\n\t" \
        "vadda.xyz ACC, vf2, vf0\n\tvaddz.x vf6, vf4, vf4z\n\tvmsubax.xyz ACC, vf1, vf4x\n\t" \
        "vmsubay.xyz ACC, vf1, vf4y\n\tvmsubz.xyz vf5, vf1, vf4z\n\tvaddy.x vf6, vf6, vf4y\n\t" \
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 %0, $vi17" \
        : "=r"(flag) : "r"(dir), "r"(vec) : "memory")

/* EE_VU0_PROJECT_XYZ(dir, vec) (statement macro): freedom-1 constraint of one particle,
   vec.xyz = dir.xyz * (dir . vec) (vec.w kept).
   Models: lqc2 vf1,0(dir) ; lqc2 vf2,0(vec) ; vmul.xyz vf4,vf1,vf2 ; vnop x3 ;
           vmulax.xyz ACC,vf1,vf4x ; vmadday.xyz ACC,vf1,vf4y ; vmaddz.xyz vf2,vf1,vf4z ;
           vnop x3 ; sqc2 vf2,0(vec)
   Evidence: 1 occurrence, CEulerClothObj::Tick 0x2ea488 (block 0x2ea8cc-0x2ea8fc; dir a1,
   vec a0); vmaddz.xyz vf2,vf1,vf4z occurs nowhere else. */
#define EE_VU0_PROJECT_XYZ(dir, vec) \
    __asm__ volatile( \
        "lqc2 vf1, 0(%0)\n\tlqc2 vf2, 0(%1)\n\tvmul.xyz vf4, vf1, vf2\n\tvnop\n\tvnop\n\tvnop\n\t" \
        "vmulax.xyz ACC, vf1, vf4x\n\tvmadday.xyz ACC, vf1, vf4y\n\tvmaddz.xyz vf2, vf1, vf4z\n\t" \
        "vnop\n\tvnop\n\tvnop\n\tsqc2 vf2, 0(%1)" \
        : : "r"(dir), "r"(vec) : "memory")

/* wave 6 big2f: no-memory-clobber variants (PROCESS.md 3, wave-6 ruling on `_NM` macros).
   Same instruction text as EE_VU0_HALF_PROJECT_FLAG / EE_VU0_PROJECT_XYZ / EE_SQC2_VF, without the
   "memory" clobber. Evidence: in CEulerClothObj::Tick 0x2ea488 the original keeps the Apply loop
   count (lw 0x8(a2) once, before the loop) and the force base (a3 copy) in registers across both
   VU0 blocks and across the sqc2 vf5/vf2 stores of the freedom-2 case; with the clobbering forms
   cc1 reloads both after every block. The asm still reads memory through its "r" pointer
   operands (lqc2) and writes 0(vec) (sqc2): callers must not keep *vec / *base in registers across
   these macros (Tick only touches them through the asm).
   Proved by: CEulerClothObj::Tick 0x2ea488 (check.py MATCH, wave 6 big2f; all three _NM macros used).
   Existing users of the clobbering forms are unchanged (PROCESS.md: _NM only where shown to match). */
#define EE_VU0_HALF_PROJECT_FLAG_NM(flag, dir, vec) \
    __asm__ volatile( \
        "lqc2 vf1, 0(%1)\n\tlqc2 vf2, 0(%2)\n\tvmul.xyz vf4, vf1, vf2\n\tvmove.xyzw vf5, vf2\n\tvnop\n\t" \
        "vadda.xyz ACC, vf2, vf0\n\tvaddz.x vf6, vf4, vf4z\n\tvmsubax.xyz ACC, vf1, vf4x\n\t" \
        "vmsubay.xyz ACC, vf1, vf4y\n\tvmsubz.xyz vf5, vf1, vf4z\n\tvaddy.x vf6, vf6, vf4y\n\t" \
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 %0, $vi17" \
        : "=r"(flag) : "r"(dir), "r"(vec))
#define EE_VU0_PROJECT_XYZ_NM(dir, vec) \
    __asm__ volatile( \
        "lqc2 vf1, 0(%0)\n\tlqc2 vf2, 0(%1)\n\tvmul.xyz vf4, vf1, vf2\n\tvnop\n\tvnop\n\tvnop\n\t" \
        "vmulax.xyz ACC, vf1, vf4x\n\tvmadday.xyz ACC, vf1, vf4y\n\tvmaddz.xyz vf2, vf1, vf4z\n\t" \
        "vnop\n\tvnop\n\tvnop\n\tsqc2 vf2, 0(%1)" \
        : : "r"(dir), "r"(vec))
/* EE_SQC2_VF_NM(n, base, off): EE_SQC2_VF without the "memory" clobber.
   Models: sqc2 $vf<n>,off(rB). Evidence: Tick 0x2ea488 sqc2 vf5,0(a0) / sqc2 vf2,0(a0) in the
   freedom-2 case, with the Apply count/force base live in registers across them (see above). */
#define EE_SQC2_VF_NM(n, base, off) __asm__ volatile("sqc2 $vf" #n ", " #off "(%0)" : : "r"(base))

/* ------------------------------------------------------------------------------------------
 * Legacy spellings used by the SDK-assisted track, so its sources rebuild with only their
 * include line changed (tools/rebuild_sdk_assisted.py). New code uses the ee_* names.
 * sdk_copy16 defaults to the indivisible form; units whose original helper was the
 * asm-load/native-store form are built with -Dsdk_copy16=ee_copy16_split.
 * ------------------------------------------------------------------------------------------ */
#ifndef EE_NO_LEGACY_SDK_NAMES
#ifndef sdk_copy16
/* ------------------------------------------------------------------------------------------
 * ee_div_s: single-precision divide with the R5900 FPU hazard prefix.
 * Models: nop ; nop ; div.s fd,fs,ft   (registers allocated by the compiler)
 * Evidence: 430 of the 431 div.s in game .text, and all 331 in game C (0x200000-0x2c78c0), are
 * preceded by exactly two NOPs. Among the available frontends only 2.9-ee-991111-01 emits that
 * prefix (its div.s template is ".set noreorder; nop; nop; div.s"), but the surrounding game
 * code is otherwise 990721 code generation. Root test (wave 1, 026_unitalgo, 990721/G8/as991111a):
 * leader_algo_attack_unit 0x237968 and leader_algo_retreat_unit 0x238730 become byte-identical
 * with only `/` replaced by ee_div_s; leader_algo_evacuate_unit keeps one scheduling difference.
 * Deliberately NOT volatile: identical divides may be CSE'd and the scheduler may move it, as for
 * a native div.s (the volatile form made attack_unit worse). Use it for every float division in
 * units compiled with a frontend that does not emit the prefix itself (990721, 991111).
 * ------------------------------------------------------------------------------------------ */
static __inline__ float ee_div_s(float numerator, float denominator)
{
    float quotient;
    __asm__("nop\n\tnop\n\tdiv.s %0, %1, %2" : "=f"(quotient) : "f"(numerator), "f"(denominator));
    return quotient;
}

/* ------------------------------------------------------------------------------------------
 * VU0 distance between two points (root, wave 2; request from n1).
 * ee_vu0_dist3d(a, b) = |b - a| over x,y,z;  ee_vu0_dist2d(a, b) = |b - a| over x,z.
 * Models (3D): lqc2 vf1,0(a) ; lqc2 vf2,0(b) ; vsub.xyzw vf3,vf2,vf1 ; vnop x3 ;
 *   vmuly.x vf5x,vf31x,vf3y ; vmulz.x vf6x,vf31x,vf3z ; vnop ; vmulax.x ACCx,vf3x,vf3x ;
 *   vmadday.x ACCx,vf5x,vf3y ; vmaddz.x vf4x,vf6x,vf3z ; vnop x3 ; vsqrt Q,vf4x ; vwaitq ;
 *   cfc2 t1,$vi22 ; mtc1 t1,f.   2D drops the vmuly/vmadday terms (vmulz, vnop x2, vmulax, vmaddz).
 * Evidence (config/cop2_census.json): 3D 11 functions / 16,504 B (DistVector3D 0x2082d0 is
 * exactly this sequence plus jr), 2D 10 functions / 21,080 B; always vf1-vf6, vf31 and t1.
 * vf31 is the program-wide VU0 constant register (x = 1.0) set by init_vu0_regs.
 * VSQRT uses the canonical-encoding exception (PROCESS.md 3): vsqrt Q,vf4x = 0x4a2403bd,
 * which binutils 2.44 decodes as exactly `vsqrt $Q,$vf4x`.
 * ------------------------------------------------------------------------------------------ */
#define EE_VSQRT_Q_VF4X ".word 0x4a2403bd  # vsqrt Q, vf4x (canonical encoding)"
static __inline__ float ee_vu0_dist3d(const void *a, const void *b)
{
    float result;
    __asm__ volatile("lqc2 vf1, 0(%1)\n\tlqc2 vf2, 0(%2)\n\tvsub.xyzw vf3, vf2, vf1\n\tvnop\n\tvnop\n\tvnop\n\t"
        "vmuly.x vf5, vf31, vf3y\n\tvmulz.x vf6, vf31, vf3z\n\tvnop\n\tvmulax.x ACC, vf3, vf3x\n\t"
        "vmadday.x ACC, vf5, vf3y\n\tvmaddz.x vf4, vf6, vf3z\n\tvnop\n\tvnop\n\tvnop\n\t"
        EE_VSQRT_Q_VF4X "\n\tvwaitq\n\tcfc2 $9, $22\n\tmtc1 $9, %0"
        : "=f"(result) : "r"(a), "r"(b) : "$9", "memory");
    return result;
}
static __inline__ float ee_vu0_dist2d(const void *a, const void *b)
{
    float result;
    __asm__ volatile("lqc2 vf1, 0(%1)\n\tlqc2 vf2, 0(%2)\n\tvsub.xyzw vf3, vf2, vf1\n\tvnop\n\tvnop\n\tvnop\n\t"
        "vmulz.x vf6, vf31, vf3z\n\tvnop\n\tvnop\n\tvmulax.x ACC, vf3, vf3x\n\t"
        "vmaddz.x vf4, vf6, vf3z\n\tvnop\n\tvnop\n\tvnop\n\t"
        EE_VSQRT_Q_VF4X "\n\tvwaitq\n\tcfc2 $9, $22\n\tmtc1 $9, %0"
        : "=f"(result) : "r"(a), "r"(b) : "$9", "memory");
    return result;
}

/* ------------------------------------------------------------------------------------------
 * Statement-macro forms (root review, wave 1 request from m4).
 * Same asm text, operands and clobbers as the inline primitives above. GCC 2.9 cross-jumping
 * compares ASM_OPERANDS including their source line, so identical tails expanded from one
 * inline function in two branches are merged into one copy. The original keeps both copies
 * (CollisionDetectCobj 0x24f050/0x24f07c, GetHeight around 0x251340/0x25137c), i.e. its
 * asm came from call-site macro expansions. Use these forms only where the original shows
 * such duplicated tails; otherwise use the inline functions.
 * ------------------------------------------------------------------------------------------ */
#define EE_VSUB_XYZW(out, left, right) \
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvsub.xyzw vf6, vf4, vf5\n\tsqc2 vf6, 0(%0)" \
        : : "r"(out), "r"(left), "r"(right) : "memory")
#define EE_VADD_XYZW(out, left, right) \
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvadd.xyzw vf6, vf4, vf5\n\tsqc2 vf6, 0(%0)" \
        : : "r"(out), "r"(left), "r"(right) : "memory")
#define EE_COPY16(destination, source) \
    __asm__ volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(destination), "r"(source) : "$8", "memory")

#define sdk_copy16 ee_copy16
#endif
#define sdk_sub_vector ee_vsub_xyzw
#define sdk_add_vector ee_vadd_xyzw
#define sdk_add_clamp02_vector ee_vadd_clamp02
#define sdk_scale_xyz ee_vscale_xyz
#define sdk_dot3 ee_vdot3
#define sdk_unit_matrix ee_unit_matrix
#define sdk_identity_matrix ee_unit_matrix
#define sdk_sqrt ee_vu0_sqrt
#define sdk_abs ee_fabs_mask
#define sdk_sin_micro ee_vu0_sin
#define sdk_cos_micro ee_vu0_cos
#define sdk_sincos_micro ee_vu0_sincos
#define sdk_atan2_micro ee_vu0_atan2
#define sdk_rotzyx_trans_micro ee_vu0_rotzyx_trans
#define sdk_rotate_matrix_x_micro ee_vu0_rot_matrix_x
#define sdk_rotate_matrix_y_micro ee_vu0_rot_matrix_y
#define sdk_rotate_matrix_z_micro ee_vu0_rot_matrix_z
#endif

/* Shared moving-cylinder collision primitives (reviewed root addition).
 * Original: CollideWithParticle__24CCylinderCollisionObjectR7CVectorT1T1f, 0x2e8628.
 * Every pointer and scalar bit pattern is a compiler-allocated GPR operand.
 * Matrix state is the established EE_VU0_LOAD_MATRIX_BLOCK19 convention:
 * VF10..13 current inverse, VF14..17 current world, VF18..21 previous inverse,
 * VF22..25 previous world, VF26..28 normal transform. Blocks preserve those matrices.
 * Memory clobbers cover pointer reads/stores; all scratch VF and ACC/I/CLIP state is explicit below.
 */

/* 0x2e8650..0x2e86a0: VF4=previousInverse*position;
 * VF5=currentInverse*(position+velocity); VF6=VF4-VF5; VF7=VF5.
 * Store these to previous/current/delta; clip = concatenated VF4/VF5 AABB clip flags
 * (current in low six bits, previous in bits 6..11). Clobbers VF1,2,4,5,6,7,8, ACC, CLIP.
 */
#define EE_VU0_COLLISION_PROJECT(clip, position, velocity, previous, current, delta) \
 __asm__ volatile( \
 "lqc2 vf1, 0(%1)\n\tlqc2 vf2, 0(%2)\n\t" \
 "vmulax.xyzw ACC, vf18, vf1x\n\tvadd.xyz vf8, vf1, vf2\n\t" \
 "vmadday.xyzw ACC, vf19, vf1y\n\tvmaddaz.xyzw ACC, vf20, vf1z\n\tvmaddw.xyzw vf4, vf21, vf0w\n\t" \
 "vmulax.xyzw ACC, vf10, vf8x\n\tvmadday.xyzw ACC, vf11, vf8y\n\tvmaddaz.xyzw ACC, vf12, vf8z\n\tvmaddw.xyzw vf5, vf13, vf0w\n\t" \
 "sqc2 vf4, 0(%3)\n\tvclipw.xyz vf4, vf0w\n\tvclipw.xyz vf5, vf0w\n\tvsub.xyzw vf6, vf4, vf5\n\t" \
 "sqc2 vf5, 0(%4)\n\tvnop\n\tvmove.xyzw vf7, vf5\n\tvnop\n\tsqc2 vf6, 0(%5)\n\tcfc2 %0, $vi18" \
 : "=r"(clip) : "r"(position), "r"(velocity), "r"(previous), "r"(current), "r"(delta) : "memory")

/* Precise-memory variant: the three 16-byte outputs and both 16-byte inputs
 * are explicit operands. No blanket memory clobber. The original cylinder
 * prologue moves unrelated register-save stores across this sequence; the
 * conservative PROJECT form prevents that. Coprocessor instructions are unchanged. */
#define EE_VU0_COLLISION_PROJECT_NM(clip, position, velocity, previous, current, delta) \
 __asm__ volatile( \
 "lqc2 vf1, 0(%4)\n\tlqc2 vf2, 0(%5)\n\t" \
 "vmulax.xyzw ACC, vf18, vf1x\n\tvadd.xyz vf8, vf1, vf2\n\t" \
 "vmadday.xyzw ACC, vf19, vf1y\n\tvmaddaz.xyzw ACC, vf20, vf1z\n\tvmaddw.xyzw vf4, vf21, vf0w\n\t" \
 "vmulax.xyzw ACC, vf10, vf8x\n\tvmadday.xyzw ACC, vf11, vf8y\n\tvmaddaz.xyzw ACC, vf12, vf8z\n\tvmaddw.xyzw vf5, vf13, vf0w\n\t" \
 "sqc2 vf4, %1\n\tvclipw.xyz vf4, vf0w\n\tvclipw.xyz vf5, vf0w\n\tvsub.xyzw vf6, vf4, vf5\n\t" \
 "sqc2 vf5, 0(%6)\n\tvnop\n\tvmove.xyzw vf7, vf5\n\tvnop\n\tsqc2 vf6, 0(%7)\n\tcfc2 %0, $vi18" \
 : "=r"(clip), "=m"(*(ee_u128 *)(previous)), "=m"(*(ee_u128 *)(current)), "=m"(*(ee_u128 *)(delta)) \
 : "r"(position), "r"(velocity), "r"(current), "r"(delta), \
   "m"(*(const ee_u128 *)(position)), "m"(*(const ee_u128 *)(velocity)))

/* 0x2e8810..0x2e8834, excluding CPU branch: scale VF5.yz into contact VF7.yz,
 * keep VF7.xw, clear normal VF3.xw through vmr32, store contact. Bits are float scale bits.
 * Clobbers I, VF7.yz, VF3.xw; reads VF5 and old VF7.xw. */
#define EE_VU0_CYLINDER_RADIAL_PROJECT(contact, scale_bits) \
 __asm__ volatile("vnop\n\tctc2 %1, $vi21\n\tvnop\n\tvmuli.yz vf7, vf5, I\n\t" \
 "vmr32.xw vf3, vf0\n\tvnop\n\tvnop\n\tvnop\n\tsqc2 vf7, 0(%0)" \
 : : "r"(contact), "r"(scale_bits) : "memory")

/* 0x2e8848,0x2e8850: original negative cap projection.
 * VF7.x=-1 and VF3=VF0-VF0.w=(-1,-1,-1,0), literally as the original.
 * Do not replace the normal's y/z with zero: that would change original behavior. */
#define EE_VU0_CYLINDER_NEGATIVE_CAP() \
 __asm__ volatile("vsubw.x vf7, vf0, vf0w\n\tvsubw.xyzw vf3, vf0, vf0w")

/* 0x2e886c,0x2e8874: VF7.x=+1; normal VF3=*normal (16-byte aligned). */
#define EE_VU0_CYLINDER_POSITIVE_CAP(normal) \
 __asm__ volatile("vaddw.x vf7, vf0, vf0w\n\tlqc2 vf3, 0(%0)" : : "r"(normal) : "memory")

/* 0x2e88e0..0x2e88f8, repeated 0x2e8960..0x2e8978 and 0x2e89c8..0x2e89e0:
 * VF7 = VF4*t + VF5*(1-t). Inputs are IEEE float bit patterns; clobbers I,ACC,VF7.
 */
#define EE_VU0_COLLISION_LERP(t_bits, complement_bits) \
 __asm__ volatile("vnop\n\tctc2 %0, $vi21\n\tvnop\n\tvmulai.xyzw ACC, vf4, I\n\t" \
 "ctc2 %1, $vi21\n\tvnop\n\tvmaddi.xyzw vf7, vf5, I" : : "r"(t_bits), "r"(complement_bits))

/* 0x2e88fc..0x2e890c: clear VF3.xw (radial-normal x and w), store candidate VF7.
 * Clobbers VF3.xw, writes 16 bytes; VF7 unchanged. */
#define EE_VU0_CYLINDER_RADIAL_CANDIDATE(contact) \
 __asm__ volatile("vmr32.xw vf3, vf0\n\tvnop\n\tvnop\n\tvnop\n\tsqc2 vf7, 0(%0)" \
 : : "r"(contact) : "memory")

/* 0x2e8980 and 0x2e89e4: normal VF3=*normal. */
#define EE_VU0_COLLISION_LOAD_NORMAL(normal) \
 __asm__ volatile("lqc2 vf3, 0(%0)" : : "r"(normal) : "memory")

/* 0x2e8a3c..0x2e8a48: normal VF3.yz = contact VF7.yz * inverse radius;
 * preserve VF3.xw established by RADIAL_PROJECT/CANDIDATE. Clobbers I,VF3.yz. */
#define EE_VU0_CYLINDER_RADIAL_NORMAL(scale_bits) \
 __asm__ volatile("vnop\n\tctc2 %0, $vi21\n\tvnop\n\tvmuli.yz vf3, vf7, I" : : "r"(scale_bits))

/* 0x2e8a50..0x2e8adc: transform local contact through current/previous world matrices;
 * collider motion=worldCurrent-worldPrevious. Transform local normal through VF26..28.
 * position=worldPrevious; normal=transformed normal;
 * velocity=colliderMotion + damping*(oldVelocity-colliderMotion), with its normal component removed.
 * Reads VF7 contact, VF3 local normal and loaded matrix convention; clobbers I,ACC,VF1,2,3,8,9.
 * All three output vectors are aligned and receive 16-byte stores; damping is float bits.
 */
#define EE_VU0_COLLISION_RESPONSE(position, velocity, normal, damping_bits) \
 __asm__ volatile( \
 "lqc2 vf9, 0(%1)\n\tvmulax.xyzw ACC, vf14, vf7x\n\tctc2 %3, $vi21\n\t" \
 "vmadday.xyzw ACC, vf15, vf7y\n\tvmaddaz.xyzw ACC, vf16, vf7z\n\tvmaddw.xyzw vf8, vf17, vf0w\n\t" \
 "vmulax.xyzw ACC, vf22, vf7x\n\tvmadday.xyzw ACC, vf23, vf7y\n\tvmaddaz.xyzw ACC, vf24, vf7z\n\tvmaddw.xyzw vf1, vf25, vf0w\n\t" \
 "vsub.xyz vf2, vf8, vf1\n\tvmulax.xyz ACC, vf26, vf3x\n\tvmadday.xyz ACC, vf27, vf3y\n\tvmaddz.xyz vf3, vf28, vf3z\n\t" \
 "vsub.xyz vf9, vf9, vf2\n\tsqc2 vf1, 0(%0)\n\tvnop\n\tvnop\n\tvnop\n\tsqc2 vf3, 0(%2)\n\t" \
 "vmuli.xyz vf9, vf9, I\n\tvnop\n\tvnop\n\tvnop\n\tvmul.xyz vf8, vf9, vf3\n\tvnop\n\tvnop\n\t" \
 "vadda.xyz ACC, vf2, vf9\n\tvmsubax.xyz ACC, vf3, vf8x\n\tvmsubay.xyz ACC, vf3, vf8y\n\tvmsubz.xyz vf2, vf3, vf8z\n\t" \
 "vnop\n\tvnop\n\tvnop\n\tvnop\n\tsqc2 vf2, 0(%1)" \
 : : "r"(position), "r"(velocity), "r"(normal), "r"(damping_bits) : "memory")

/* ------------------------------------------------------------------------------------------
 * Probe functions: tools/cop2_census.py compiles this header with -DEE_MACROS_PROBE and
 * reads each primitive's emitted instruction sequence back to mark census coverage.
 * Never defined in game builds.
 * ------------------------------------------------------------------------------------------ */
#ifdef EE_MACROS_PROBE
unsigned int ee_probe_collision_project(const void *p,const void *v,void *a,void *b,void *d) { unsigned int c; EE_VU0_COLLISION_PROJECT(c,p,v,a,b,d); return c; }
unsigned int ee_probe_collision_project_nm(const void *p,const void *v,void *a,void *b,void *d) { unsigned int c; EE_VU0_COLLISION_PROJECT_NM(c,p,v,a,b,d); return c; }
void ee_probe_cylinder_radial_project(void *c,unsigned int s) { EE_VU0_CYLINDER_RADIAL_PROJECT(c,s); }
void ee_probe_cylinder_negative_cap(void) { EE_VU0_CYLINDER_NEGATIVE_CAP(); }
void ee_probe_cylinder_positive_cap(const void *n) { EE_VU0_CYLINDER_POSITIVE_CAP(n); }
void ee_probe_collision_lerp(unsigned int t,unsigned int c) { EE_VU0_COLLISION_LERP(t,c); }
void ee_probe_cylinder_radial_candidate(void *c) { EE_VU0_CYLINDER_RADIAL_CANDIDATE(c); }
void ee_probe_collision_load_normal(const void *n) { EE_VU0_COLLISION_LOAD_NORMAL(n); }
void ee_probe_cylinder_radial_normal(unsigned int s) { EE_VU0_CYLINDER_RADIAL_NORMAL(s); }
void ee_probe_collision_response(void *p,void *v,void *n,unsigned int d) { EE_VU0_COLLISION_RESPONSE(p,v,n,d); }
void ee_probe_copy16(void *d, const void *s) { ee_copy16(d, s); }
void ee_probe_copy16_split(void *d, const void *s) { ee_copy16_split(d, s); }
void ee_probe_vsub_xyzw(void *o, const void *l, const void *r) { ee_vsub_xyzw(o, l, r); }
void ee_probe_vadd_xyzw(void *o, const void *l, const void *r) { ee_vadd_xyzw(o, l, r); }
void ee_probe_vadd_inplace_xyzw_wait(void *d, const void *a) { ee_vadd_inplace_xyzw_wait(d, a); }
void ee_probe_vadd_clamp02(void *o, const void *l, const void *r) { ee_vadd_clamp02(o, l, r); }
void ee_probe_vscale_xyz(void *o, const void *s, float f) { ee_vscale_xyz(o, s, f); }
float ee_probe_vdot3(const void *l, const void *r) { return ee_vdot3(l, r); }
void ee_probe_unit_matrix(void *m) { ee_unit_matrix(m); }
float ee_probe_vu0_sqrt(float v) { return ee_vu0_sqrt(v); }
float ee_probe_fabs_mask(float v) { return ee_fabs_mask(v); }
float ee_probe_vu0_sin(float a) { return ee_vu0_sin(a); }
float ee_probe_vu0_cos(float a) { return ee_vu0_cos(a); }
void ee_probe_vu0_sincos(float a, float *s, float *c) { ee_vu0_sincos(a, s, c); }
float ee_probe_vu0_atan2(float y, float x) { return ee_vu0_atan2(y, x); }
void ee_probe_vu0_rotzyx_trans(void *m, const void *a, const void *t) { ee_vu0_rotzyx_trans(m, a, t); }
void ee_probe_vu0_rotzyx(void *m, const void *a) { ee_vu0_rotzyx(m, a); }
void ee_probe_vu0_rot_matrix_x(void *d, const void *s, float a) { ee_vu0_rot_matrix_x(d, s, a); }
void ee_probe_vu0_rot_matrix_y(void *d, const void *s, float a) { ee_vu0_rot_matrix_y(d, s, a); }
void ee_probe_vu0_rot_matrix_z(void *d, const void *s, float a) { ee_vu0_rot_matrix_z(d, s, a); }
void ee_probe_vu0_load_wc_matrices(const void *a, const void *b) { ee_vu0_load_wc_matrices(a, b); }
int ee_probe_vu0_clip2_wcm1(const void *a, const void *b) { return ee_vu0_clip2_wcm1(a, b); }
int ee_probe_vu0_clip2_wcm2(const void *a, const void *b) { return ee_vu0_clip2_wcm2(a, b); }
void ee_probe_vu0_bbox_corners(const void *a, const void *b) { ee_vu0_bbox_corners(a, b); }
void ee_probe_vu0_clip_bbox8_wcm1(int *a, int *b) { ee_vu0_clip_bbox8_wcm1(a, b); }
void ee_probe_vu0_clip_bbox8_wcm2(int *a, int *b) { ee_vu0_clip_bbox8_wcm2(a, b); }
void ee_probe_vu0_load_matrix_block19(void *a, void *b, void *c, void *d, void *e) { EE_VU0_LOAD_MATRIX_BLOCK19(a, b, c, d, e); }
void ee_probe_vu0_apply_matrix(void *o, const void *m, const void *v) { ee_vu0_apply_matrix(o, m, v); }
void ee_probe_vscale_xyzw(void *o, const void *s, float f) { ee_vscale_xyzw(o, s, f); }
void ee_probe_vu0_normalize3(void *o, const void *i) { ee_vu0_normalize3(o, i); }
void ee_probe_vu0_copy_matrix(void *d, const void *s) { ee_vu0_copy_matrix(d, s); }
void ee_probe_vu0_mul_matrix(void *o, const void *l, const void *r) { ee_vu0_mul_matrix(o, l, r); }
void ee_probe_vu0_store_vumem(const void *v, float a) { ee_vu0_store_vumem(v, a); }
void ee_probe_di_ei(void) { EE_DI(); EE_EI(); }
void ee_probe_sync(void) { EE_SYNC(); }
unsigned int ee_probe_cfc2_vi(void) { unsigned int v; EE_CFC2_VI(v, 29); return v; }
void ee_probe_ctc2_vi(unsigned int x) { EE_CTC2_VI(x, 28); }
ee_u128 ee_probe_qmfc2_vf(void) { ee_u128 v; EE_QMFC2_VF(v, 1); return v; }
void ee_probe_qmtc2_vf(ee_u128 x) { EE_QMTC2_VF(x, 1); }
void ee_probe_vsqi_vf1_vi1(void) { EE_VSQI_VF1_VI1(); }
void ee_probe_vlqi_vf1_vi1(void) { EE_VLQI_VF1_VI1(); }
void ee_probe_vu0_fbrst_reset(void) { EE_VU0_FBRST_RESET(); }
void ee_probe_vu0_init_regs(void) { float a[4], b[4], c[4], d[12], e[4], f[4], g[4], h[4]; EE_VU0_INIT_REGS(a, b, c, d, e, f, g, h); }
void ee_probe_vu0_apply_matrix_trans(void *o, const void *m, const void *n) { ee_vu0_apply_matrix_trans(o, m, n); }
void ee_probe_vu0_store_vumem_viadd(const void *v, float a) { ee_vu0_store_vumem_viadd(v, a); }
void ee_probe_copy_matrix3_vf0row(void *d, const void *s) { EE_COPY_MATRIX3_VF0ROW(d, s); }
void ee_probe_vu1_fbrst_reset(void) { unsigned int r = 0; EE_VU1_FBRST_RESET(r); }
unsigned int ee_probe_mfc0_status(void) { unsigned int s; EE_MFC0_STATUS(s); return s; }
void ee_probe_vcallmsr_vi27(void) { EE_VCALLMSR_VI27(); }
void ee_probe_sqc2_vf0_vf31(void *p) { EE_SQC2_VF0_VF31(p); }
unsigned int ee_probe_cfc2_vi_poll(void) { unsigned int v; EE_CFC2_VI_POLL(v, 29); return v; }
void ee_probe_vu0_load_wc_matrices_stmt(const void *a, const void *b) { EE_VU0_LOAD_WC_MATRICES(a, b); }
void ee_probe_vu0_xz_bounds5(void *o, const void *a, const void *b, const void *c, const void *d, const void *e) { EE_VU0_XZ_BOUNDS5(o, a, b, c, d, e); }
void ee_probe_vu0_scale_clamp_ftoi0(void *o, const void *i, const void *k) { EE_VU0_SCALE_CLAMP_FTOI0(o, i, k); }
void ee_probe_vu0_normal_pipe_init(void) { EE_VU0_NORMAL_PIPE_INIT(); }
void ee_probe_vu0_normal_pipe_step(void *o, const void *a, const void *b, const void *c, const void *d) { EE_VU0_NORMAL_PIPE_STEP(o, a, b, c, d); }
void ee_probe_vu0_normal_pipe_drain(void *o) { EE_VU0_NORMAL_PIPE_DRAIN(o); }
void ee_probe_vu0_euler_global_force(void *f, void *p, void *v, int n, void *g, void *w, void *k) { EE_VU0_EULER_GLOBAL_FORCE(f, p, v, n, g, w, k); }
void ee_probe_vu0_euler_spring(void *p0, void *p1, void *v0, void *v1, void *k, void *f0, void *f1) { EE_VU0_EULER_SPRING(p0, p1, v0, v1, k, f0, f1, 1.0f); }
int ee_probe_vu0_half_project_flag(const void *d, void *v) { int f; EE_VU0_HALF_PROJECT_FLAG(f, d, v); return f; }
void ee_probe_vu0_project_xyz(const void *d, void *v) { EE_VU0_PROJECT_XYZ(d, v); }
#endif

#endif /* PS2 */
#endif /* DW2_EE_MACROS_H */
