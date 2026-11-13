/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define NULL 0
M2C_UNK FlushCache();                        /* extern */
M2C_UNK SetDraw();                           /* extern */
M2C_UNK WaitLoadImage();                            /* extern */
M2C_UNK free();                          /* extern */
M2C_UNK memcpy();                /* extern */
void *pMalloc();                       /* extern */
M2C_UNK sceGsExecLoadImage();      /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];
extern s32 gulClutData;

s32 LoadClut0(void *arg0, s32 arg1, s16 arg2, s32 arg3) {
    s32 sp0;
    s32 sp4;
    s64 sp8;
    s16 temp_a4;
    s16 temp_a5_2;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a5;
    s32 temp_s0;
    s32 temp_s4;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_s5;
    s32 var_v0;
    s64 temp_v1_3;
    u32 var_s1;
    void *temp_s2;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v1;
    void *var_s0;

    temp_a1 = arg1 & 7;
    var_s5 = 0;
    sp0 = (s32) M2C_FIELD(arg0, s16 *, 0xA);
    switch (temp_a1) {                              /* irregular */
    case 1:
        var_s5 = 0x10;
        break;
    case 0:
        var_s5 = 1;
        break;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0) - 0xC;
    sp8 = (s64) arg2 << 0x30;
    sp4 = arg3 << 5;
    temp_v0 = pMalloc(temp_s0, temp_a1, arg2 << 0x10);
    memcpy(temp_v0, arg0 + 0xC, temp_s0);
    temp_s2 = pMalloc(0x20);
    var_a1 = 0;
    if (sp0 > 0) {
        var_v0 = arg3;
        do {
            temp_a2 = var_v0 << 5;
            var_s1 = 0;
            temp_v0_2 = M2C_FIELD((temp_a2 + gulClutData), s32 *, 8);
            temp_v1_2 = temp_v0_2 + 0x3F;
            if (var_s5 != 0) {
                temp_s4 = (((s32) ((temp_v1_2 > -1) ? temp_v1_2 : (temp_v0_2 + 0x7E)) >> 6) & 0xFFFF) << 0x10;
                var_s0 = temp_v0 + (var_a1 * (var_s5 * 2) * 0x10);
                do {
                    M2C_FIELD(temp_s2, s64 *, 0) = (s64) M2C_FIELD(var_s0, s64 *, 0);
                    temp_a5 = (s32) (var_s1 + (var_s1 >> 0x1F)) >> 1;
                    M2C_FIELD(temp_s2, s64 *, 8) = (s64) M2C_FIELD(var_s0, s64 *, 8);
                    temp_a5_2 = temp_a5 * 2;
                    temp_a4 = (var_s1 - (temp_a5 * 2)) * 8;
                    var_s1 += 1;
                    M2C_FIELD(temp_s2, s64 *, 0x10) = (s64) M2C_FIELD(var_s0, s64 *, 0x10);
                    temp_v1_3 = M2C_FIELD(var_s0, s64 *, 0x18);
                    var_s0 += 0x20;
                    M2C_FIELD(temp_s2, s64 *, 0x18) = temp_v1_3;
                    temp_v0_3 = temp_a2 + gulClutData;
                    sceGsSetDefLoadImage(LoadImageEnv, (s16) (((u64) M2C_FIELD(temp_v0_3, u64 *, 0) >> 6) & 0xFFFF), temp_s4 >> 0x10, M2C_FIELD(temp_v0_3, s16 *, 0x10), temp_a4, temp_a5_2, 8, 2);
                    FlushCache(0);
                    SetDraw(0);
                    sceGsExecLoadImage(LoadImageEnv, temp_s2);
                    WaitLoadImage();
                    SetDraw(1);
                } while ((s32) var_s1 < var_s5);
            }
            var_a1 += 1;
            var_v0 = arg3 + var_a1;
        } while (var_a1 < sp0);
    }
    free(temp_s2, var_a1);
    free(temp_v0);
    temp_v1 = sp4 + gulClutData;
    return (((u64) M2C_FIELD(temp_v1, u64 *, 0) >> 6) << 0x25) | (0x8000 << 0x30) | ((sp8 << 8) | ((s64) M2C_FIELD(temp_v1, s32 *, 0x10) << 0x33));
}
