/* First draft (m2c --valid-syntax), not yet cleaned up: types are placeholders. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_SYNC() (0)
#define M2C_BREAK() (0)
#define M2C_TRAP_IF(cond) (0)
#define NULL 0
#define M2C_UNK s32
typedef long long s128;
static s8 sp[1024];
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_STRUCT_COPY(dst, src, size) (dst = src)
M2C_UNK GetAmbient();           /* extern */
M2C_UNK SetAmbient();                          /* extern */
M2C_UNK SetLightWithLocal();  /* extern */
s32 fptosi();                               /* extern */
M2C_UNK sceVif1PkRef(); /* extern */
M2C_UNK sceVu0ScaleVector(); /* extern */
M2C_UNK set_stage_light();       /* extern */
extern s32 gGameMode;
extern M2C_UNK gVif1Packet;

void draw_model_vu1(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    M2C_UNK sp20;
    f32 *var_v0_4;
    s16 temp_a0_2;
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_a0;
    s16 var_a0_2;
    s16 var_s1;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_s1_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 var_s1_3;
    s8 *temp_a0;
    s8 *temp_s4;
    s8 *temp_s6;
    s8 *temp_v0;
    s8 *var_s0;
    s8 *var_s0_2;
    s8 *var_s5;

    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    temp_v1 = M2C_FIELD(arg0, u16 *, 0x2C) + 1;
    temp_s4 = M2C_FIELD((arg0 + (*(s32 *)0x70003FFC * 4)), void **, 0x10);
    M2C_FIELD(arg0, u16 *, 0x2C) = (u16) temp_v1;
    if (temp_v1 < 3) {
        var_a3 = 0x7FFE0;
        var_a2 = 0x80;
        M2C_FIELD(temp_s4, s64 *, 0x30) = 0x88;
        var_a1 = 0x6C000004;
        M2C_FIELD(temp_s4, s64 *, 0x20) = (s64) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), s64 *, 0);
        M2C_FIELD(temp_s4, s32 *, 0xDC) = 0x80;
        M2C_FIELD(temp_s4, s32 *, 0xD4) = (s32) (((s64) ((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), u32 *, 4) & 0x7FFE0) << 0x20) >> 0x20) + (M2C_FIELD(arg0, s16 *, 0x21D4) << 6));
        M2C_FIELD(temp_s4, s32 *, 0x4C) = (s32) ((((M2C_FIELD(arg0, s16 *, 0x22) * 4) + 9) << 0x10) | 0x6C000004);
        M2C_FIELD(temp_s4, s32 *, 0xD8) = (s32) M2C_FIELD(arg0, s16 *, 0x22);
    } else if (temp_v1 >= 0x708) {
        M2C_FIELD(arg0, u16 *, 0x2C) = 0x708U;
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u8 *, 0x191) != 0) {
        temp_v1_2 = (s16) M2C_FIELD(arg0, u16 *, 0x2C);
        if (temp_v1_2 < 0x1E) {
            M2C_FIELD(temp_s4, s64 *, 0x30) = 0x44;
            M2C_FIELD(temp_s4, s32 *, 0xDC) = (s32) ((s32) ((s16) M2C_FIELD(arg0, u16 *, 0x2C) << 7) / 30);
        } else if (temp_v1_2 == 0x1E) {
            M2C_FIELD(temp_s4, s64 *, 0x30) = 0x88;
            M2C_FIELD(temp_s4, s32 *, 0xDC) = 0x80;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u8 *, 0x191) = 0U;
        }
    }
    temp_s6 = (*(s32 *)0x70003FFC << 5) + &gVif1Packet;
    GetAmbient(sp, var_a1, var_a2, var_a3);
    if (M2C_FIELD(arg0, s32 *, 0x21D8) != 0) {
        goto block_40;
    }
    temp_a0 = M2C_FIELD(arg0, void **, 8);
    if (M2C_FIELD(temp_a0, u8 *, 0x17) != 0) {
block_40:
        var_s5 = temp_s4 + 0x50;
        var_s0 = temp_s4 + 0x90;
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), f32 *, 0x1C0) > 0.0f) {
            SetAmbient((f32 *)0x336910);
        }
    } else {
        var_s5 = temp_s4 + 0x50;
        var_s0 = temp_s4 + 0x90;
        if (!(gGameMode & 0x400)) {
            sp10 = 0.0f;
            var_s1 = 0;
            sp14 = 0;
            sp18 = 0;
            sp1C = 0;
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 4) {
                temp_a0_2 = M2C_FIELD(temp_a0, s16 *, 0x240);
                var_s1 = temp_a0_2 + 0x14;
                if (((s16) ((temp_a0_2 > -1) ? temp_a0_2 : (temp_a0_2 + 0x1F)) >> 5) & 1) {
                    var_v0 = 0x20 - (temp_a0_2 & 0x1F);
                } else {
                    var_v0 = temp_a0_2 & 0x1F;
                }
                M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
                M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($sp) */);
                M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s0) */);
                sceVu0ScaleVector(&sp20, &sp20, (f32) fptosi(temp_a0_2, (f32) var_v0) / (f32) 0x20);
                M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
                M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s0) */);
                M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($v0) */);
            }
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 8) {
                var_a0 = var_s1;
                if (var_s1 <= 0) {
                    var_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), s16 *, 0x244);
                    var_s1 = var_a0 + 0x14;
                }
                if (((s16) ((var_a0 > -1) ? var_a0 : (var_a0 + 0x1F)) >> 5) & 1) {
                    var_v0_2 = 0x20 - (var_a0 & 0x1F);
                } else {
                    var_v0_2 = var_a0 & 0x1F;
                }
                M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
                M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($sp) */);
                M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s0) */);
                sceVu0ScaleVector(&sp20, &sp20, (f32) fptosi(var_a0, (f32) var_v0_2) / (f32) 0x20);
                M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s3) */);
                M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s0) */);
                M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s3) */);
            }
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u16 *, 0x198) & 0x10) {
                var_a0_2 = var_s1;
                if (var_s1 <= 0) {
                    var_a0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), s16 *, 0x248);
                }
                if (((s16) ((var_a0_2 > -1) ? var_a0_2 : (var_a0_2 + 0x1F)) >> 5) & 1) {
                    var_v0_3 = 0x20 - (var_a0_2 & 0x1F);
                } else {
                    var_v0_3 = var_a0_2 & 0x1F;
                }
                M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($v0) */);
                M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($sp) */);
                M2C_ERROR(/* unknown instruction: vsub.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s0) */);
                sceVu0ScaleVector(&sp20, &sp20, (f32) fptosi(var_a0_2, (f32) var_v0_3) / (f32) 0x20);
                M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s3) */);
                M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($s0) */);
                M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
                M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s3) */);
            }
            M2C_ERROR(/* unknown instruction: lqc2 $vf4, ($s3) */);
            M2C_ERROR(/* unknown instruction: lqc2 $vf5, ($sp) */);
            M2C_ERROR(/* unknown instruction: vadd.xyzw $vf6xyzw, $vf4xyzw, $vf5xyzw */);
            M2C_ERROR(/* unknown instruction: sqc2 $vf6, ($s3) */);
            var_s5 = temp_s4 + 0x50;
            var_s0 = temp_s4 + 0x90;
            var_v0_4 = &sp10;
            var_s1_2 = 2;
            do {
                if (*var_v0_4 >= 256.0f) {
                    *var_v0_4 = 254.72f;
                }
                var_s1_2 -= 1;
                var_v0_4 += 4;
            } while (var_s1_2 >= 0);
            SetAmbient(&sp10);
        }
    }
    if (!(gGameMode & 4) && ((gGameMode & 0x12) != 2)) {
        set_stage_light(M2C_FIELD(arg0, s32 *, 0x21DC), M2C_FIELD(arg0, void **, 0x18) + 0x150, arg0 + 0x2130);
    }
    var_s1_3 = 0;
    SetLightWithLocal(var_s5, var_s0, M2C_FIELD(arg0, void **, 0x18) + 0x150);
    SetAmbient(sp);
    sceVif1PkRef(temp_s6, temp_s4, (M2C_FIELD(arg0, s16 *, 0x22) * 4) + 0xE, 0, 0, 0);
    temp_v0 = M2C_FIELD(arg0, void **, 0x1C);
    var_s0_2 = M2C_FIELD(temp_v0, void **, 0x10);
    if (M2C_FIELD(temp_v0, u32 *, 0xC) != 0) {
        do {
            sceVif1PkRef(temp_s6, M2C_FIELD(var_s0_2, void **, 8), M2C_FIELD(var_s0_2, s32 *, 4), 0, 0, 0);
            var_s1_3 += 1;
            var_s0_2 += 0x10;
        } while (var_s1_3 < (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), u32 *, 0xC));
    }
}
