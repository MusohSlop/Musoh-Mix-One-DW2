/* m2c draft: remaining register/loop matching work. The original stores the
   palette format as a full 64-bit value beside the two dimensions and returns
   the complete 64-bit GS texture descriptor. */
#define NULL 0
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned int s128 __attribute__((mode(TI)));
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

M2C_UNK FlushCache();                        /* extern */
void SetDraw(int);                           /* extern */
void WaitLoadImage(void);                            /* extern */
void free(void*);                               /* extern */
void get_buff_w();             /* extern */
void *memcpy(void*,const void*,unsigned int);                /* extern */
void *pMalloc(unsigned int);                                 /* extern */
M2C_UNK sceGsExecLoadImage();      /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];

typedef struct {
    u32 size;
    u16 x, y, width;
    s16 height;
} TimClutBlock;

/* The GS format controls the VRAM address step between palettes. */
static __inline__ s32 PaletteStride(s32 width, s32 height, s32 format)
{
    switch (format) {
    case 0: case 1: case 0x30: case 0x31:
        return width * height;
    case 2: case 0xA: case 0x32: case 0x3A:
        return width * height / 2;
    case 0x13:
        return width * height / 4;
    case 0x14:
        return width * height / 8;
    }
    return 0;
}

u64 LoadClut0ToAdr(TimClutBlock *arg0, u32 arg1, s16 arg2, u64 arg3, s64 arg4, u64 *arg5) {
    struct { u16 width, height; u64 format; } sp __attribute__((aligned(16)));
    u64 *sp10;
    void *sp14;
    s64 sp18;
    s32 sp20;
    u64 sp28;
    s32 sp30;
    u64 sp38;
    u64 sp40;
    u64 sp48;
    s16 temp_a4;
    s16 temp_a5_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 biased_width, rounded_width;
    s32 temp_a1;
    s32 temp_a5;
    s32 temp_s3;
    s32 var_a0;
    s32 var_a3;
    s32 var_s0;
    s32 var_s8;
    s32 var_v0;
    s64 temp_s0;
    s64 temp_s0_2;
    s64 temp_v0_3;
    s64 var_s1;
    u32 temp_v0_2;
    u32 var_s1_2;
    u64 var_s0_2;
    void *temp_s2;
    void *temp_v0;
    void *var_s0_3;

    temp_a1 = arg1 & 7;
    var_s8 = 0;
    temp_s3 = arg0->size;
    sp20 = arg0->height;
    sp.format = arg4;
    sp10 = arg5;
    switch (temp_a1) {
    case 0:
        sp.width = 8;
        temp_s0 = (s64)(s32)sp.format;
        sp.height = 2;
        var_s1 = temp_s0;
        get_buff_w(temp_s0, &sp.width, &sp.height);
        var_s8 = 1;
        break;
    case 1:
        var_s8 = 16;
        sp.width = 16;
        temp_s0 = (s64)(s32)sp.format;
        sp.height = 16;
        get_buff_w(temp_s0, &sp.width, &sp.height);
        var_s1 = temp_s0;
        break;
    default:
        var_s1 = (s64)(s32)arg4;
        break;
    }
    var_s0 = temp_s3 - 12;
    temp_v0 = pMalloc(var_s0);
    sp14 = temp_v0;
    memcpy(temp_v0, arg0 + 1, var_s0);
    temp_s2 = pMalloc(0x20);
    var_a3 = PaletteStride(sp.width, sp.height, (s32)var_s1);
    var_s0_2 = arg3;
    biased_width = sp.width + 0x3F;
    sp18 = (s64) var_a3;
    rounded_width = biased_width;
    if (rounded_width < 0)
        rounded_width = sp.width + 126;
    sp28 = (u64)rounded_width >> 6;
    var_a0 = 0;
    sp40 = var_s0_2 >> 6;
    sp48 = (u64)(s64)arg2 << 48;
    sp38 = sp.format << 0x33;
    if (sp20 > 0) {
        sp30 = var_s8 * 2;
        do {
            var_s1_2 = 0;
            if (var_s8 != 0) {
                /* These register inputs are fixed for all tiles in this palette. */
                s16 dest_base = (s16)(var_s0_2 >> 6);
                s16 dest_blocks = (s16)sp28;
                s16 dest_format = (s16)sp.format;
                var_s0_3 = sp14 + (var_a0 * sp30 * 0x10);
                do {
                    M2C_FIELD(temp_s2, s64 *, 0) = (s64) M2C_FIELD(var_s0_3, s64 *, 0);
                    temp_a5 = (s32) (var_s1_2 + (var_s1_2 >> 0x1F)) >> 1;
                    M2C_FIELD(temp_s2, s64 *, 8) = (s64) M2C_FIELD(var_s0_3, s64 *, 8);
                    temp_a5_2 = temp_a5 * 2;
                    temp_a4 = (var_s1_2 - (temp_a5 * 2)) * 8;
                    M2C_FIELD(temp_s2, s64 *, 0x10) = (s64) M2C_FIELD(var_s0_3, s64 *, 0x10);
                    var_s1_2 += 1;
                    temp_v0_3 = M2C_FIELD(var_s0_3, s64 *, 0x18);
                    var_s0_3 += 0x20;
                    M2C_FIELD(temp_s2, s64 *, 0x18) = temp_v0_3;
                    sceGsSetDefLoadImage(LoadImageEnv, dest_base, dest_blocks, dest_format, temp_a4, temp_a5_2, 8, 2);
                    FlushCache(0);
                    SetDraw(0);
                    sceGsExecLoadImage(LoadImageEnv, temp_s2);
                    WaitLoadImage();
                    SetDraw(1);
                } while ((s32) var_s1_2 < var_s8);
            }
            var_a0 += 1;
            var_s0_2 += sp18;
        } while (var_a0 < sp20);
    }
    free(temp_s2);
    free(sp14);
    if (sp10 != NULL) {
        *sp10 = var_s0_2;
    }
    {
        u64 base_and_load = (sp40 << 37) | (1ULL << 63);
        u64 index_and_format = (sp48 << 8) | sp38;
        return base_and_load | index_and_format;
    }
}
