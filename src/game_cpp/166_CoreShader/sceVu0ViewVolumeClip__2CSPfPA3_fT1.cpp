#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: out = m * v and its clip flags against its w, as the VU0 block computes them (port/include/
   ee_macros_native.h, dw2n_view_volume_clip; the flags of this test only: the caller keeps 0x3f). */
#include "ee_macros.h"
namespace CS {
int sceVu0ViewVolumeClip(float *out, float m[][4], float *v);
}

int CS::sceVu0ViewVolumeClip(float *out, float m[][4], float *v)
{
    return dw2n_view_volume_clip(out, m, v);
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
