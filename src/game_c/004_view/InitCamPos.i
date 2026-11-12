typedef unsigned int ee_u128 __attribute__((mode(TI)));
static __inline__ void ee_copy16(void *destination, const void *source)
{
    __asm__ volatile (
        "lq $8, 0(%1)\n\t"
        "sq $8, 0(%0)"
        : : "r" (destination), "r" (source) : "$8", "memory");
}
static __inline__ void ee_copy16_split(void *destination, const void *source)
{
    register ee_u128 value __asm__("$8");
    __asm__ volatile("lq %0, 0(%1)" : "=&r"(value) : "r"(source) : "memory");
    *(ee_u128 *)destination = value;
}
static __inline__ void ee_vsub_xyzw(void *out, const void *left, const void *right)
{
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvsub.xyzw vf6, vf4, vf5\n\tsqc2 vf6, 0(%0)"
        : : "r"(out), "r"(left), "r"(right) : "memory");
}
static __inline__ void ee_vadd_xyzw(void *out, const void *left, const void *right)
{
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvadd.xyzw vf6, vf4, vf5\n\tsqc2 vf6, 0(%0)"
        : : "r"(out), "r"(left), "r"(right) : "memory");
}
static __inline__ void ee_vadd_clamp02(void *out, const void *left, const void *right)
{
    __asm__ volatile(
        "lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\t"
        "vadd.xyzw vf6, vf4, vf5\n\tvadd.xyzw vf2, vf0, vf0\n\t"
        "vmaxx.xyzw vf6, vf6, vf0\n\tvminiw.xyzw vf6, vf6, vf2\n\t"
        "sqc2 vf6, 0(%0)"
        : : "r"(out), "r"(left), "r"(right) : "memory");
}
static __inline__ void ee_vscale_xyz(void *out, const void *source, float factor)
{
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, vf5\n\tvmulx.xyz vf4, vf4, vf5\n\tsqc2 vf4, 0(%0)"
        : : "r"(out), "r"(source), "f"(factor) : "$8", "memory");
}
static __inline__ float ee_vdot3(const void *left, const void *right)
{
    float result;
    __asm__ volatile("lqc2 vf4, 0(%1)\n\tlqc2 vf5, 0(%2)\n\tvmul.xyz vf5, vf4, vf5\n\tvaddy.x vf5, vf5, vf5\n\tvaddz.x vf5, vf5, vf5\n\tqmfc2 $8, vf5\n\tmtc1 $8, %0"
        : "=f"(result) : "r"(left), "r"(right) : "$8", "memory");
    return result;
}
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
static __inline__ float ee_vu0_sqrt(float value)
{
    float result;
    __asm__ volatile("mfc1 $9, %1\n\tqmtc2 $9, vf1\n\tvsqrt Q, vf1x\n\tvwaitq\n\tcfc2 $9, $22\n\tmtc1 $9, %0"
        : "=f"(result) : "f"(value) : "$9");
    return result;
}
static __inline__ float ee_fabs_mask(float value)
{
    float result;
    __asm__ volatile("mfc1 $10, %1\n\tlui $9, 0x7fff\n\tori $9, $9, 0xffff\n\tand $10, $10, $9\n\tmtc1 $10, %0"
        : "=f"(result) : "f"(value) : "$9", "$10");
    return result;
}
static __inline__ float ee_vu0_sin(float angle)
{
    float result;
    __asm__ volatile(
        "mfc1 $9, %1\n\tqmtc2 $9, vf1\n\t"
        "vcallms 0x0\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0"
        : "=f"(result) : "f"(angle) : "$9", "memory");
    return result;
}
static __inline__ float ee_vu0_cos(float angle)
{
    float result;
    __asm__ volatile(
        "mfc1 $9, %1\n\tqmtc2 $9, vf1\n\t"
        "vcallms 0x10\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0"
        : "=f"(result) : "f"(angle) : "$9", "memory");
    return result;
}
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
static __inline__ void ee_vu0_rotzyx_trans(void *matrix, const void *angles, const void *translation)
{
    __asm__ volatile(
        "lqc2 vf1, 0(%1)\n\tlqc2 vf2, 0(%2)\n\t"
        "vcallms 0x50\n\tqmfc2.i $9, vf1\n\t"
        "sqc2 vf16, 0(%0)\n\tsqc2 vf17, 16(%0)\n\t"
        "sqc2 vf18, 32(%0)\n\tsqc2 vf19, 48(%0)"
        : : "r"(matrix), "r"(angles), "r"(translation) : "$9", "memory");
}
static __inline__ void ee_vu0_rot_matrix_x(void *dst, const void *src, float angle) { __asm__ volatile( "lqc2 vf16,0(%1)\n\tlqc2 vf17,16(%1)\n\t" "lqc2 vf18,32(%1)\n\tlqc2 vf19,48(%1)\n\t" "mfc1 $9,%2\n\tqmtc2 $9,vf1\n\tvcallms " "0x60" "\n\t" "qmfc2.i $9,vf1\n\t" "sqc2 vf16,0(%0)\n\tsqc2 vf17,16(%0)\n\t" "sqc2 vf18,32(%0)\n\tsqc2 vf19,48(%0)" : : "r"(dst), "r"(src), "f"(angle) : "$9", "memory"); }
static __inline__ void ee_vu0_rot_matrix_y(void *dst, const void *src, float angle) { __asm__ volatile( "lqc2 vf16,0(%1)\n\tlqc2 vf17,16(%1)\n\t" "lqc2 vf18,32(%1)\n\tlqc2 vf19,48(%1)\n\t" "mfc1 $9,%2\n\tqmtc2 $9,vf1\n\tvcallms " "0x70" "\n\t" "qmfc2.i $9,vf1\n\t" "sqc2 vf16,0(%0)\n\tsqc2 vf17,16(%0)\n\t" "sqc2 vf18,32(%0)\n\tsqc2 vf19,48(%0)" : : "r"(dst), "r"(src), "f"(angle) : "$9", "memory"); }
static __inline__ void ee_vu0_rot_matrix_z(void *dst, const void *src, float angle) { __asm__ volatile( "lqc2 vf16,0(%1)\n\tlqc2 vf17,16(%1)\n\t" "lqc2 vf18,32(%1)\n\tlqc2 vf19,48(%1)\n\t" "mfc1 $9,%2\n\tqmtc2 $9,vf1\n\tvcallms " "0x80" "\n\t" "qmfc2.i $9,vf1\n\t" "sqc2 vf16,0(%0)\n\tsqc2 vf17,16(%0)\n\t" "sqc2 vf18,32(%0)\n\tsqc2 vf19,48(%0)" : : "r"(dst), "r"(src), "f"(angle) : "$9", "memory"); }
typedef union {
    ee_u128 q;
    float f[4];
    struct { float x, y, z, w; } v;
} ViewVec;
typedef struct View {
    ViewVec up;
    ViewVec zd;
    ViewVec rot;
    ViewVec pos;
    ViewVec at;
    ViewVec v50;
    ViewVec v60;
    ViewVec v70;
    ViewVec v80;
    float f90;
    float fov;
    int i98;
    int i9c;
    int ia0;
    int ia4;
    int mode;
    float fac;
    float fb0;
    int tail[3];
} View;
typedef float VuVector[4] __attribute__((aligned(16)));
typedef float VuMatrix[4][4] __attribute__((aligned(16)));
extern void sceVu0ApplyMatrix(VuVector v0, VuMatrix m, VuVector v1);
extern View GameView;
extern View StackView[4];
extern int StackViewID;
extern int ViewDebFlag;
extern int gGameMode;
void InitCamPos(VuVector target, VuVector rot)
{
    static VuVector view_pos = { 0.0f, 0.0f, 500.0f, 0.0f };
    VuMatrix m;
    ee_unit_matrix(m);
    ee_vu0_rot_matrix_y(m, m, rot[1]);
    sceVu0ApplyMatrix(view_pos, m, view_pos);
    view_pos[1] = target[1] + 150.0f;
}
