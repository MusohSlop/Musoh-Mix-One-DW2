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
s32 attack_action(void *arg0) {
    f32 temp_f0;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f5;
    s16 temp_v0_6;
    s16 temp_v1_5;
    s32 *temp_v1_3;
    s32 temp_t4;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a7;
    s32 var_t5;
    s32 var_t6;
    s32 var_v0;
    u16 temp_a6;
    u16 temp_v0;
    u16 var_a0;
    u8 temp_a0;
    void *temp_a3;
    void *temp_v1;
    void *temp_v1_4;
    void *var_a4;

    /* Flowgraph is not reducible, falling back to gotos-only mode. */
    var_t5 = 0;
    temp_a3 = arg0 + 0x50;
    temp_t4 = *M2C_FIELD(temp_a3, s32 **, 0x24);
    if (M2C_FIELD(arg0, s16 *, 0x12) < M2C_FIELD(arg0, s16 *, 0x10)) {
        goto block_2;
    }
    var_t5 = (temp_t4 & 0x400000) != 0;
block_2:
    temp_a6 = (u16) M2C_FIELD(temp_a3, s16 *, 0x3C);
    if (M2C_FIELD(temp_a3, s16 *, 0x3C) < 0x80) {
        goto block_4;
    }
    var_f5 = (f32) M2C_FIELD(M2C_FIELD(temp_a3, void **, 0x2C), u8 *, 7);
    goto block_9;
block_4:
    if (temp_t4 & 4) {
        goto block_6;
    }
    var_f5 = M2C_FIELD(arg0, f32 *, 0x50);
    goto block_9;
block_6:
    var_f5 = M2C_FIELD(arg0, f32 *, 0x50) + M2C_FIELD(temp_a3, f32 *, 8);
    goto block_10;
block_8:
    M2C_FIELD(temp_a3, f32 *, 0x14) = (f32) (temp_f3 * 0.5f);
    goto block_59;
block_9:
block_10:
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x50);
    var_t6 = 0;
    if (temp_f0 < var_f5) {
        goto block_12;
    }
    if (var_t5 == 0) {
        goto block_72;
    }
block_12:
    temp_v1 = M2C_FIELD(temp_a3, void **, 0x28);
    var_a4 = temp_v1 + 0x7E0;
    var_a0 = M2C_FIELD(var_a4, u16 *, 4);
    var_a7 = 0x3F;
    if (var_a0 & 0x80) {
        goto loop_46;
    }
    temp_v1_2 = M2C_FIELD(temp_v1, s32 *, 0x7E0);
    if (temp_v1_2 == 0) {
        goto loop_46;
    }
    var_a2 = temp_v1_2;
    if (temp_v1_2 >= 0) {
        goto block_18;
    }
    goto block_50;
block_16:
    var_a2 = M2C_FIELD(var_a4, s32 *, 0);
    if (-M2C_FIELD(var_a4, s32 *, 0) & ((u32) M2C_FIELD(temp_a3, u32 *, 0x194) >> 0xA)) {
        goto loop_46;
    }
    goto block_19;
block_18:
    if ((M2C_FIELD(temp_a3, u32 *, 0x194) & var_a2) != var_a2) {
        goto loop_46;
    }
block_19:
    temp_v0 = M2C_FIELD(var_a4, u16 *, 4);
    temp_v1_3 = M2C_FIELD(temp_a3, s32 **, 0x24);
    if (!(temp_v0 & 1)) {
        goto block_21;
    }
    if (*temp_v1_3 & 0x20) {
        goto loop_46;
    }
block_21:
    temp_v0_2 = *temp_v1_3;
    if (!(temp_v0 & 0x400)) {
        goto block_24;
    }
    if (!(temp_v0_2 & 0x08000000)) {
        goto loop_46;
    }
    goto block_25;
block_24:
    if (temp_v0_2 & 0x08000000) {
        goto loop_46;
    }
block_25:
    var_v0 = temp_v0 & 8;
    if (M2C_FIELD(var_a4, u8 *, 6) != 0x10) {
        goto block_27;
    }
    var_v0 = temp_v0 & 8;
    if (!(M2C_FIELD(temp_a3, u32 *, 0x194) & 0x4000)) {
        goto loop_46;
    }
block_27:
    if (var_v0 == 0) {
        goto block_31;
    }
    if (var_a2 < 0) {
        goto block_31;
    }
    if (var_t5 == 0) {
        goto loop_46;
    }
    var_f5 = temp_f0 + M2C_FIELD(temp_a3, f32 *, 8);
    M2C_FIELD(arg0, s16 *, 0x12) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x12) - 0x64);
    goto block_59;
block_31:
    if (!(temp_v0 & 0x20)) {
        goto block_35;
    }
    if (!(temp_t4 & 0x80)) {
        goto loop_46;
    }
    if (M2C_FIELD(temp_a3, s16 *, 0x1B0) >= 0x78) {
        goto block_59;
    }
    goto loop_46;
block_35:
    if (!(temp_v0 & 0x40)) {
        goto block_42;
    }
    if ((s16) temp_a6 >= 0x80) {
        goto block_42;
    }
    if (!(temp_t4 & 0x20)) {
        goto loop_46;
    }
    temp_f3 = M2C_FIELD(temp_a3, f32 *, 0x14);
    if (temp_f3 >= 0.0f) {
        goto block_40;
    }
    if (!(M2C_FIELD(temp_a3, f32 *, 0x54) <= (M2C_FIELD(temp_a3, f32 *, 0x188) - 50.0f))) {
        goto loop_46;
    }
block_40:
    if (temp_f3 > 0.0f) {
        goto block_8;
    }
    M2C_FIELD(temp_a3, f32 *, 0x14) = 0.0f;
    goto block_59;
block_42:
    temp_a0 = M2C_FIELD(var_a4, u8 *, 6);
    if (temp_a0 == (s16) temp_a6) {
        goto block_59;
    }
    if (temp_a0 != 0) {
        goto loop_46;
    }
    if ((s16) temp_a6 == 0x8C) {
        goto block_59;
    }
    if ((s16) temp_a6 < 0x80) {
        goto block_59;
    }
loop_46:
    var_a7 -= 1;
    var_a4 -= 0x20;
    if (var_a7 < 0) {
        goto block_72;
    }
    var_a0 = M2C_FIELD(var_a4, u16 *, 4);
    if (var_a0 & 0x80) {
        goto loop_46;
    }
    temp_v0_3 = M2C_FIELD(var_a4, s32 *, 0);
    var_a2 = temp_v0_3;
    if (temp_v0_3 == 0) {
        goto loop_46;
    }
    if (temp_v0_3 >= 0) {
        goto block_18;
    }
block_50:
    if (M2C_FIELD(var_a4, u8 *, 6) == (s16) temp_a6) {
        goto block_52;
    }
    goto block_16;
block_52:
    if (var_a0 & 8) {
        goto block_55;
    }
    goto block_16;
block_55:
    if (M2C_FIELD(arg0, s16 *, 0x12) <= 0) {
        goto block_58;
    }
    goto block_16;
block_58:
block_59:
    if (var_a7 < 0) {
        goto block_72;
    }
    if (!(temp_f0 < var_f5)) {
        goto block_72;
    }
    if (M2C_FIELD(var_a4, u16 *, 4) & 9) {
        goto block_63;
    }
    if (M2C_FIELD(temp_a3, s16 *, 0x3E) != 0x1FF) {
        goto block_72;
    }
block_63:
    temp_v1_4 = M2C_FIELD(temp_a3, void **, 0x30);
    M2C_FIELD(temp_a3, s16 *, 0x3E) = (s16) (var_a7 + 0x80);
    temp_v0_4 = M2C_FIELD(temp_v1_4, s32 *, 4);
    if (temp_v0_4 < 0) {
        goto block_65;
    }
    var_f0 = (f32) temp_v0_4;
    goto block_66;
block_65:
    var_f0 = 2.0f * (f32) ((temp_v0_4 & 1) | ((u32) temp_v0_4 >> 1));
block_66:
    var_f1 = var_f5;
    if (!(var_f0 < var_f5)) {
        goto block_70;
    }
    temp_v0_5 = M2C_FIELD(temp_v1_4, s32 *, 4);
    if (temp_v0_5 < 0) {
        goto block_69;
    }
    var_f1 = (f32) temp_v0_5;
    goto block_70;
block_69:
    var_f1 = 2.0f * (f32) ((temp_v0_5 & 1) | ((u32) temp_v0_5 >> 1));
block_70:
    M2C_FIELD(temp_a3, f32 *, 4) = var_f1;
    var_t6 = 1;
    if (M2C_FIELD(var_a4, u8 *, 6) != 0x10) {
        goto block_72;
    }
    M2C_FIELD(temp_a3, f32 *, 0x1C4) = 100.0f;
    M2C_FIELD(temp_a3, f32 *, 0x1C8) = (f32) M2C_FIELD(temp_a3, f32 *, 0x1C);
    temp_v0_6 = M2C_FIELD(arg0, s16 *, 0x12) - 0x32;
    M2C_FIELD(arg0, s16 *, 0x12) = (s16) ((temp_v0_6 <= -1) ? 0 : temp_v0_6);
block_72:
    if (M2C_FIELD(temp_a3, f32 *, 4) != (temp_f0 + M2C_FIELD(temp_a3, f32 *, 8))) {
        goto block_80;
    }
    temp_v1_5 = M2C_FIELD(temp_a3, s16 *, 0x3E);
    if (temp_v1_5 == 0x1FF) {
        goto block_80;
    }
    if (!(M2C_FIELD(((temp_v1_5 << 5) + M2C_FIELD(temp_a3, void **, 0x28)), u16 *, -0xFFC) & 0x2000)) {
        goto block_80;
    }
    if (M2C_FIELD(temp_a3, u16 *, 0x198) & 2) {
        goto block_80;
    }
    M2C_FIELD(temp_a3, s16 *, 0x3E) = 0x1FF;
    temp_v0_7 = M2C_FIELD(M2C_FIELD(temp_a3, void **, 0x30), s32 *, 4);
    if (temp_v0_7 < 0) {
        goto block_78;
    }
    var_f0_2 = (f32) temp_v0_7;
    goto block_79;
block_78:
    var_f0_2 = 2.0f * (f32) ((temp_v0_7 & 1) | ((u32) temp_v0_7 >> 1));
block_79:
    M2C_FIELD(temp_a3, f32 *, 4) = var_f0_2;
block_80:
    return var_t6;
}
