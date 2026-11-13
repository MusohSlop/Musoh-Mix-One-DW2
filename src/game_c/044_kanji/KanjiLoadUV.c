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
M2C_UNK FlushCache();          /* extern */
M2C_UNK sceGsExecLoadImage();            /* extern */
M2C_UNK sceGsSetDefLoadImage(); /* extern */
M2C_UNK sceGsSyncPath();            /* extern */
extern s32 KanjiFont;
extern void *gulTexData;
extern s8 knjfont[];

void KanjiLoadUV(s8 *arg0, s32 arg1, s32 arg2) {
    f32 sp[4] __attribute__((aligned(16)));
    s32 var_a1;
    s32 var_s1;
    s32 var_s2;
    s32 var_s4;
    s8 *var_s3;
    u32 temp_a0;
    u32 temp_v0;
    u32 var_a4;
    u32 var_v0;
    u32 var_v1;
    u8 var_a0;
    u8 var_a2;

    var_a1 = arg1;
    var_s3 = arg0;
    if (*var_s3 != 0) {
        var_a0 = (u8) *var_s3;
loop_2:
        var_a2 = M2C_FIELD(var_s3, u8 *, 1);
        if (((u32) ((var_a0 + 0x80) & 0xFF) < 0x20U) || ((u32) ((var_a0 + 0x20) & 0xFF) < 0x1DU)) {
            temp_a0 = (var_a0 << 8) | var_a2;
            if ((temp_a0 < (u32) M2C_FIELD(knjfont, u32 *, 0)) || (var_a4 = 0, (((u32) M2C_FIELD(knjfont, u32 *, 0x138C) < temp_a0) != 0))) {
                var_s4 = var_a1 + 0x18;
                var_v0 = 0;
                var_s2 = var_a1 << 0x10;
                var_s1 = arg2 << 0x10;
            } else {
                var_a2 = 0x4E4;
                var_s4 = var_a1 + 0x18;
                var_s2 = var_a1 << 0x10;
                var_s1 = arg2 << 0x10;
loop_14:
                if (var_a2 >= var_a4) {
                    var_v1 = (u32) (var_a4 + var_a2) >> 1;
                    temp_v0 = *((var_v1 * 4) + knjfont);
                    if (temp_a0 != temp_v0) {
                        if (temp_v0 >= temp_a0) {
                            var_a2 = var_v1 - 1;
                        } else {
                            var_a4 = var_v1 + 1;
                        }
                        goto loop_14;
                    }
                } else {
                    var_v1 = 0;
                }
                var_v0 = var_v1;
            }
            var_s3 += 1;
            FlushCache(0, var_a1, var_a2, KanjiFont);
            sceGsSetDefLoadImage(sp, (s16) (((u64) M2C_FIELD(gulTexData, u64 *, 0x40) >> 6) & 0xFFFF), 0x10, 0x14, var_s2 >> 0x10, var_s1 >> 0x10, 0x18, 0x18);
            FlushCache(0);
            sceGsExecLoadImage(sp, (var_v0 * 0x120) + KanjiFont);
            sceGsSyncPath(0, 0);
            var_a1 = var_s4;
        }
        var_s3 += 1;
        if (*var_s3 != 0) {
            var_a0 = (u8) *var_s3;
            goto loop_2;
        }
    }
}
