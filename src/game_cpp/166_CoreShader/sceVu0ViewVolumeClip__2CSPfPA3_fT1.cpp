#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: the same VU0 sequence on port/include/dw2_vu0.h (matrix in VF4..VF7, vector VF8, result VF12). */
#include "dw2_vu0.h"
namespace CS {
int sceVu0ViewVolumeClip(float *out, float m[][4], float *v);
}

int CS::sceVu0ViewVolumeClip(float *out, float m[][4], float *v)
{
    dw2_vf_load(4, m[0]);
    dw2_vf_load(5, m[1]);
    dw2_vf_load(6, m[2]);
    dw2_vf_load(7, m[3]);
    dw2_vf_load(8, v);
    dw2_vu_fmac(DW2_VU_MUL, 15, DW2_ACC, 4, 8, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_MADD, 15, DW2_ACC, 5, 8, DW2_BC_Y);
    dw2_vu_fmac(DW2_VU_MADD, 15, DW2_ACC, 6, 8, DW2_BC_Z);
    dw2_vu_fmac(DW2_VU_MADD, 15, 12, 7, 8, DW2_BC_W);
    dw2_vu_clipw(12, 12);
    dw2_vf_store(12, out);
    return (int)dw2_cfc2(18);
}
#else /* PS2 */
/* CS::sceVu0ViewVolumeClip(float *out, float m[][4], float *v): out = m * v, returns the CLIP
 * flags of out against its w.
 * exact-asm (PROCESS.md 3, whole-function asm): the original body is one hand-scheduled VU0
 * block (matrix load into VF4..VF7, vmulax/vmadda chain into VF12, VCLIP, VNOPs around the
 * SQC2, CFC2 of $vi18); this register assignment and wait pattern occur in no other function
 * (config/cop2_census.json), so it is not an ee_macros.h primitive. */
namespace CS {
int sceVu0ViewVolumeClip(float *out, float m[][4], float *v);
}

int CS::sceVu0ViewVolumeClip(float *out, float m[][4], float *v)
{
    int flags;
    __asm__ volatile(
        "lqc2 vf4, 0(%2)\n\tlqc2 vf5, 16(%2)\n\tlqc2 vf6, 32(%2)\n\tlqc2 vf7, 48(%2)\n\t"
        "lqc2 vf8, 0(%3)\n\t"
        "vmulax.xyzw ACC, vf4, vf8x\n\tvmadday.xyzw ACC, vf5, vf8y\n\t"
        "vmaddaz.xyzw ACC, vf6, vf8z\n\tvmaddw.xyzw vf12, vf7, vf8w\n\t"
        "vclipw.xyz vf12, vf12w\n\t"
        "vnop\n\tvnop\n\tvnop\n\tsqc2 vf12, 0(%1)\n\tvnop\n\tcfc2 %0, $vi18"
        : "=r"(flags) : "r"(out), "r"(m), "r"(v) : "memory");
    return flags;
}
#endif /* PS2 */
