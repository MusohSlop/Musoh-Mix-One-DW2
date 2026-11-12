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
typedef struct ItemShadow {
    unsigned char data[0x370];
} ItemShadow;
typedef struct ItemBuf {
    float matrix[4][4];
    int f40, f44, f48;
    float scale;
    int f50, f54;
    int f58;
    short f5c, f5e;
    int f60, f64, f68, f6c;
    ItemShadow shadow;
} ItemBuf;
extern void *sec_read(int, int);
extern void load_tis_file(void *, void *, int, int, int);
extern void free(void *);
extern void *init_all_free_object_data(void *, void *);
extern void InitShadow(ItemShadow *, float);
static void *pgItemModelData = 0;
static ItemBuf gItemBuf[64];
void InitItem(void)
{
    unsigned char textures[512];
    void *file;
    ItemBuf *item;
    int i;
    file = sec_read(0xe7f0, 17);
    load_tis_file(file, textures, 64, 30, 176);
    free(file);
    pgItemModelData = sec_read(0xe756, 154);
    init_all_free_object_data(pgItemModelData, textures);
    for (i = 0; i < 64; i++) {
        item = &gItemBuf[i];
        ee_unit_matrix(item->matrix);
        item->f40 = 0;
        item->f44 = 0;
        item->f48 = 0;
        item->scale = 1.0f;
        item->f50 = 0;
        item->f54 = 0;
        item->f60 = 0;
        item->f5c = 0;
        item->f5e = 0;
        item->f64 = 0;
        item->f68 = 24;
        item->f6c = 0;
        InitShadow(&item->shadow, 20.0f);
    }
}
