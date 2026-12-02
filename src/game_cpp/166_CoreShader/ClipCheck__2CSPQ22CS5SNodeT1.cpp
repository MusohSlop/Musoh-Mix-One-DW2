#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: the clip flags of the two nodes' positions (offset 32) against their own w, as the VU0 block's two VCLIPs
   (port/include/ee_macros_native.h, dw2n_clip_check; its 12 bits, the CLIP register's older tests not kept). */
#include "ee_macros.h"
namespace CS {
struct SNode;
int ClipCheck(SNode *a, SNode *b);
}

int CS::ClipCheck(SNode *a, SNode *b)
{
    return dw2n_clip_check(a, b);
}
#else /* PS2 */
/* CS::ClipCheck(CS::SNode *, CS::SNode *): CLIP flags of the two nodes' positions (offset 32).
 * exact-asm (PROCESS.md 3, whole-function asm): the original body is one hand-written VU0 block
 * (two VCLIPs, five VNOPs for the CLIP latency, CFC2 of $vi18); this sequence occurs nowhere
 * else in game code (config/cop2_census.json), so it is not an ee_macros.h primitive. */
namespace CS {
struct SNode;
int ClipCheck(SNode *a, SNode *b);
}

int CS::ClipCheck(SNode *a, SNode *b)
{
    int flags;
    __asm__ volatile(
        "lqc2 vf10, 32(%1)\n\tlqc2 vf11, 32(%2)\n\t"
        "vclipw.xyz vf10, vf10w\n\tvclipw.xyz vf11, vf11w\n\t"
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 %0, $vi18"
        : "=r"(flags) : "r"(a), "r"(b) : "memory");
    return flags;
}
#endif /* PS2 */
