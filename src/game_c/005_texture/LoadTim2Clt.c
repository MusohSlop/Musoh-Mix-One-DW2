/* m2c draft: the original reads force from the fifth argument register (t0);
   the fourth format argument is ignored and its local slot is reused for count.
   Palette descriptors and the result are64-bit. Remaining register matching work. */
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
void SetDraw(int);                           /* extern */
void WaitLoadImage(void);                            /* extern */
M2C_UNK sceGsExecLoadImage();         /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
extern s8 LoadImageEnv[];
extern unsigned char *gulClutData;

u64 LoadTim2Clt(void *arg0, void *arg1, s32 arg2, s32 unused, s32 arg4) {
    void *env = LoadImageEnv;
    M2C_UNK var_s2;
    M2C_UNK var_s3;
    s32 temp_a2;
    unsigned char *temp_v0;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_s4;
    s64 var_a5, saved_linear;
    u32 var_s1;
    u64 temp_a1, base, mode;
    u8 var_a0;
    void *temp_v0_2;
    void *temp_v1;

    var_a5 = 0;
    var_s3 = 0;
    var_s2 = 0;
    unused = 0;
    var_a0 = 4;
    if (arg4 == 0) {
        var_a0 = M2C_FIELD(arg1, u8 *, 0x13);
    }
    switch (var_a0) {
    case 4:
        if (!(M2C_FIELD(arg1, u8 *, 0x12) & 0x80)) {
            var_s3 = 8;
            var_s2 = 2;
        } else {
            var_a5 = 1;
            var_s3 = 16;
            var_s2 = 1;
        }
        unused = M2C_FIELD(arg1, u16 *, 0xE) >> 4;
        break;
    case 5:
        if (!(M2C_FIELD(arg1, u8 *, 0x12) & 0x80)) {
            var_s3 = 16;
            var_s2 = 16;
        } else {
            var_a5 = 1;
            var_s3 = 256;
            var_s2 = 1;
        }
        unused = M2C_FIELD(arg1, u16 *, 0xE) >> 8;
        break;
    }
    var_s4 = arg2 << 5;
    saved_linear = var_a5;
    if (unused != 0) {
        var_s1 = unused;
        var_s0 = var_s4;
        do {
            temp_v0_2 = var_s0 + gulClutData;
            temp_a2 = M2C_FIELD(temp_v0_2, s32 *, 8);
            temp_a1 = M2C_FIELD(temp_v0_2, u64 *, 0);
            var_s0 += 0x20;
            temp_v1_2 = (temp_a2 + 63) / 64;
            var_s1 -= 1;
            sceGsSetDefLoadImage(env, (s16) ((temp_a1 >> 6) & 0xFFFF), (s16) (temp_v1_2 & 0xFFFF), M2C_FIELD(temp_v0_2, s16 *, 0x10), 0, 0, var_s3, var_s2);
            FlushCache(0);
            SetDraw(0);
            sceGsExecLoadImage(env, arg0);
            WaitLoadImage();
            SetDraw(1);
        } while (var_s1 != 0);
    }
    temp_v1 = var_s4 + gulClutData;
    base = M2C_FIELD(temp_v1, u64 *, 0);
    mode = (s64)M2C_FIELD(temp_v1, s32 *, 0x10);
    return ((base >> 6) << 37) | (0x8000ULL << 48) | ((saved_linear << 55) | (mode << 51));
}
