/* m2c draft (wave 2, n6c): raw field offsets, not yet cleaned up. */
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

s32 GetHeightCobj(s32, s32, M2C_UNK *, void *, f32 *); /* extern */
f32 GetHeightFobj(s32, s32, f32 *, void *, s32);    /* extern */
M2C_UNK sceVu0FTOI0Vector(s32 *, f32 *);            /* extern */
M2C_UNK sceVu0ITOF0Vector(f32 *, s32 *);            /* extern */
M2C_UNK sceVu0Normalize();            /* extern */
M2C_UNK sceVu0OuterProduct(void *, f32 *, f32 *);   /* extern */
M2C_UNK sceVu0ScaleVector(f32 *, f32 *, f32);       /* extern */
extern s32 Stg_basep;

f32 get_height2(f32 *arg0, void *arg1, s32 *arg2, s32 arg3) {
    f32 sp[4] __attribute__((aligned(16)));
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    s32 sp20;
    s32 sp28;
    f32 sp30[2];
    s32 sp40;
    s32 sp44;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    s32 temp_s4;
    s32 temp_s6;
    s32 temp_v0;
    s32 temp_v0_2;
    void *temp_s1;
    void *temp_s3;

    M2C_FIELD(arg1, f32 *, 0) = 0.0f;
    M2C_FIELD(arg1, f32 *, 4) = -1.0f;
    M2C_FIELD(arg1, f32 *, 8) = 0.0f;
    sp40 = arg3;
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    var_f0 = M2C_FIELD(arg1, f32 *, 0);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0);
    if (var_f0 <= temp_f2) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 8);
        if (var_f0 <= temp_f1) {
            if ((temp_f2 <= 80000.0f) && (temp_f1 <= 80000.0f)) {
                sceVu0ScaleVector(sp, arg0, 0.002f);
                sceVu0ScaleVector(&sp10, arg0, 0.0002f);
                sceVu0FTOI0Vector(&sp20, arg0);
                sceVu0FTOI0Vector(&sp20, sp);
                sp44 = sp20;
                sceVu0FTOI0Vector(&sp20, &sp10);
                temp_s1 = Stg_basep + ((sp44 + (sp28 * 0xA1)) * 0x18);
                if (arg2 != NULL) {
                    temp_v0 = GetHeightCobj(sp20, sp28, sp30, arg1, arg0);
                    if (temp_v0 == 0) {
                        *arg2 = 0;
                        goto block_9;
                    }
                    *arg2 = temp_v0;
                    var_f0 = sp30[1];
                } else {
block_9:
                    if (!(M2C_FIELD(temp_s1, u16 *, 0x16) & 7)) {
                        var_f0 = GetHeightFobj(sp20, sp28, arg0, arg1, sp40);
                    } else {
                        temp_v0_2 = sp44 * 0x1F4;
                        temp_s3 = temp_s1 + 0xF18;
                        temp_s4 = sp20 - temp_v0_2;
                        sp20 = temp_v0_2;
                        temp_s6 = sp28 * -0x1F3;
                        sp28 *= 0x1F4;
                        sceVu0ITOF0Vector(sp, &sp20);
                        var_f21 = sp[0];
                        sp[3] = 1.0f;
                        var_f20 = sp[2];
                        sp1C = 1.0f;
                        if (((-temp_s6 * -0x1F4) + ((temp_s4 - 0x1F4) * 0x1F4)) <= 0) {
                            sp[0] = 500.0f;
                            sp[2] = 0.0f;
                            sp10 = 0.0f;
                            sp[1] = M2C_FIELD(temp_s1, f32 *, 0x24) - M2C_FIELD(temp_s1, f32 *, 0xC);
                            sp18 = 500.0f;
                            sp14 = M2C_FIELD(temp_s3, f32 *, 0xC) - M2C_FIELD(temp_s1, f32 *, 0xC);
                            var_f22 = M2C_FIELD(temp_s1, f32 *, 0xC);
                        } else {
                            sp[0] = -500.0f;
                            var_f20 += 500.0f;
                            var_f21 += 500.0f;
                            sp[2] = 0.0f;
                            sp10 = 0.0f;
                            sp[1] = M2C_FIELD(temp_s3, f32 *, 0xC) - M2C_FIELD(temp_s3, f32 *, 0x24);
                            sp18 = -500.0f;
                            sp14 = M2C_FIELD(temp_s1, f32 *, 0x24) - M2C_FIELD(temp_s3, f32 *, 0x24);
                            var_f22 = M2C_FIELD(temp_s3, f32 *, 0x24);
                        }
                        sceVu0OuterProduct(arg1, sp, &sp10);
                        sceVu0Normalize(arg1, arg1);
                        temp_f4 = M2C_FIELD(arg1, f32 *, 4);
                        var_f0 = ((M2C_FIELD(arg1, f32 *, 0) * (var_f21 - M2C_FIELD(arg0, f32 *, 0))) / temp_f4) + var_f22 + ((M2C_FIELD(arg1, f32 *, 8) * (var_f20 - M2C_FIELD(arg0, f32 *, 8))) / temp_f4);
                    }
                }
            }
        }
    }
    return var_f0;
}
