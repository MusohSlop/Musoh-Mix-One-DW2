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
M2C_UNK init_gourtex(); /* extern */
extern s8 GT_TAG[];
extern volatile s32 gResV_div;
extern volatile s32 gScreenX;
extern volatile s32 gScreenY;

void GSPRM_InitGourTexPacket(void *arg0, void *arg2, s32 arg3, void *arg4) {
    s32 temp_v1;
    s64 temp_s7;
    s64 temp_t4;

    temp_s7 = (s64)0x8000 << 0x18;
    temp_v1 = M2C_FIELD(arg2, s32 *, 0x1C);
    M2C_FIELD(arg0, s64 *, 0) = (s64) (((s64)0x10000000 << 0x20) | 7);
    M2C_FIELD(arg0, s64 *, 8) = 0xE;
    M2C_FIELD(arg0, s64 *, 0x18) = 0x15;
    M2C_FIELD(arg0, s64 *, 0x50) = temp_s7;
    M2C_FIELD(arg0, s64 *, 0x30) = temp_s7;
    M2C_FIELD(arg0, s64 *, 0x10) = (s64) (((s64) temp_v1 << 5) | (((s64) temp_v1 << 6) | 1));
    M2C_FIELD(arg0, s64 *, 0x28) = 9;
    M2C_FIELD(arg0, s64 *, 0x38) = 0x43;
    M2C_FIELD(arg0, s64 *, 0x48) = 0x49;
    M2C_FIELD(arg0, s64 *, 0x58) = 0x3B;
    M2C_FIELD(arg0, s64 *, 0x60) = 0x5000F;
    M2C_FIELD(arg0, s64 *, 0x68) = 0x48;
    M2C_FIELD(arg0, s64 *, 0x78) = 0x45;
    M2C_FIELD(arg0, s64 *, 0x20) = 0;
    M2C_FIELD(arg0, s64 *, 0x40) = 0;
    M2C_FIELD(arg0, s64 *, 0x70) = 0;
    M2C_FIELD(arg0, s64 *, 0x80) = (s64) (M2C_FIELD(GT_TAG, s64 *, 0) + 1);
    M2C_FIELD(arg0, s64 *, 0x88) = (s64) ((M2C_FIELD(GT_TAG, s64 *, 8) & ~0xF) | 7);
    init_gourtex(arg0 + 0x90, 1, GT_TAG, 0x43, 0x49);
    temp_t4 = (s64)0x8000 << 0x11;
    M2C_FIELD(arg0, s16 *, 0xB0) = (s16) ((gScreenX + M2C_FIELD(arg2, u16 *, 0)) * 0x10);
    M2C_FIELD(arg0, s32 *, 0xB4) = arg3;
    M2C_FIELD(arg0, s16 *, 0xB2) = (s16) ((gScreenY + ((s32) M2C_FIELD(arg2, s32 *, 4) / (s32) gResV_div)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xC8) = (s16) ((gScreenX + (M2C_FIELD(arg2, u16 *, 0) + M2C_FIELD(arg2, u16 *, 0x10))) * 0x10);
    M2C_FIELD(arg0, s32 *, 0xCC) = arg3;
    M2C_FIELD(arg0, s16 *, 0xCA) = (s16) ((gScreenY + ((s32) M2C_FIELD(arg2, s32 *, 4) / (s32) gResV_div)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xE0) = (s16) ((gScreenX + M2C_FIELD(arg2, u16 *, 0)) * 0x10);
    M2C_FIELD(arg0, s32 *, 0xE4) = arg3;
    M2C_FIELD(arg0, s16 *, 0xE2) = (s16) ((gScreenY + ((s32) (M2C_FIELD(arg2, s32 *, 4) + M2C_FIELD(arg2, s32 *, 0x14)) / (s32) gResV_div)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xF8) = (s16) ((gScreenX + (M2C_FIELD(arg2, u16 *, 0) + M2C_FIELD(arg2, u16 *, 0x10))) * 0x10);
    M2C_FIELD(arg0, s32 *, 0xFC) = arg3;
    M2C_FIELD(arg0, s16 *, 0xFA) = (s16) ((gScreenY + ((s32) (M2C_FIELD(arg2, s32 *, 4) + M2C_FIELD(arg2, s32 *, 0x14)) / (s32) gResV_div)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xA8) = (s16) ((u16) M2C_FIELD(arg2, s32 *, 8) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xAA) = (s16) ((u16) M2C_FIELD(arg2, s32 *, 0xC) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xC0) = (s16) (((u16) M2C_FIELD(arg2, s32 *, 8) + M2C_FIELD(arg2, u16 *, 0x10)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xC2) = (s16) ((u16) M2C_FIELD(arg2, s32 *, 0xC) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xD8) = (s16) ((u16) M2C_FIELD(arg2, s32 *, 8) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xDA) = (s16) (((u16) M2C_FIELD(arg2, s32 *, 0xC) + (u16) M2C_FIELD(arg2, s32 *, 0x14)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xF0) = (s16) (((u16) M2C_FIELD(arg2, s32 *, 8) + M2C_FIELD(arg2, u16 *, 0x10)) * 0x10);
    M2C_FIELD(arg0, s64 *, 0x20) = (s64) (((s64) M2C_FIELD(arg2, s32 *, 8) * 0x10) | ((s64)((M2C_FIELD(arg2, s32 *, 0xC) + M2C_FIELD(arg2, s32 *, 0x14)) - 1) << 0x22) | ((((M2C_FIELD(arg2, s32 *, 8) + (s32) M2C_FIELD(arg2, u16 *, 0x10)) - 1) << 0xE) | 0xA) | ((s64) M2C_FIELD(arg2, s32 *, 0xC) << 0x18));
    M2C_FIELD(arg0, s16 *, 0xF2) = (s16) (((u16) M2C_FIELD(arg2, s32 *, 0xC) + (u16) M2C_FIELD(arg2, s32 *, 0x14)) * 0x10);
    M2C_FIELD(arg0, s64 *, 0xA0) = (s64) (M2C_FIELD(arg4, s32 *, 0) | temp_t4 | (((s64) M2C_FIELD(arg4, s32 *, 8) << 0x10) | ((s64) M2C_FIELD(arg4, s32 *, 4) << 8)) | ((s64) M2C_FIELD(arg4, s32 *, 0xC) << 0x18));
    M2C_FIELD(arg0, s64 *, 0xB8) = (s64) (M2C_FIELD(arg4, s32 *, 0x10) | temp_t4 | (((s64) M2C_FIELD(arg4, s32 *, 0x18) << 0x10) | ((s64) M2C_FIELD(arg4, s32 *, 0x14) << 8)) | ((s64) M2C_FIELD(arg4, s32 *, 0x1C) << 0x18));
    M2C_FIELD(arg0, s64 *, 0xE8) = (s64) (M2C_FIELD(arg4, s32 *, 0x30) | temp_t4 | (((s64) M2C_FIELD(arg4, s32 *, 0x38) << 0x10) | ((s64) M2C_FIELD(arg4, s32 *, 0x34) << 8)) | ((s64) M2C_FIELD(arg4, s32 *, 0x3C) << 0x18));
    M2C_FIELD(arg0, s64 *, 0xD0) = (s64) (M2C_FIELD(arg4, s32 *, 0x20) | temp_t4 | (((s64) M2C_FIELD(arg4, s32 *, 0x28) << 0x10) | ((s64) M2C_FIELD(arg4, s32 *, 0x24) << 8)) | ((s64) M2C_FIELD(arg4, s32 *, 0x2C) << 0x18));
}
