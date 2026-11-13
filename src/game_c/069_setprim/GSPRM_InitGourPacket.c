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
M2C_UNK init_gour(); /* extern */
extern s8 GR_TAG[];
extern volatile s32 gResV_div;
extern volatile s32 gScreenX;
extern volatile s32 gScreenY;

void GSPRM_InitGourPacket(void *arg0, void *arg1, s32 arg2, void *arg3) {
    s64 temp_s4;
    s64 temp_s5;

    temp_s5 = (s64)0x8000 << 0x18;
    M2C_FIELD(arg0, s64 *, 0x10) = 1;
    M2C_FIELD(arg0, s64 *, 0x50) = temp_s5;
    M2C_FIELD(arg0, s64 *, 0x78) = 0x45;
    M2C_FIELD(arg0, s64 *, 0x30) = temp_s5;
    M2C_FIELD(arg0, s64 *, 0) = (s64) (((s64)0x10000000 << 0x20) | 7);
    M2C_FIELD(arg0, s64 *, 8) = 0xE;
    M2C_FIELD(arg0, s64 *, 0x18) = 0x15;
    M2C_FIELD(arg0, s64 *, 0x28) = 9;
    M2C_FIELD(arg0, s64 *, 0x38) = 0x43;
    M2C_FIELD(arg0, s64 *, 0x48) = 0x49;
    M2C_FIELD(arg0, s64 *, 0x58) = 0x3B;
    M2C_FIELD(arg0, s64 *, 0x60) = 0x5000F;
    M2C_FIELD(arg0, s64 *, 0x68) = 0x48;
    M2C_FIELD(arg0, s64 *, 0x20) = 0;
    M2C_FIELD(arg0, s64 *, 0x40) = 0;
    M2C_FIELD(arg0, s64 *, 0x70) = 0;
    M2C_FIELD(arg0, s64 *, 0x80) = (s64) (M2C_FIELD(GR_TAG, s64 *, 0) + 1);
    M2C_FIELD(arg0, s64 *, 0x88) = (s64) M2C_FIELD(GR_TAG, s64 *, 8);
    init_gour(arg0 + 0x90, 1, 0x15, 9, GR_TAG, 0x43);
    temp_s4 = (s64)0x8000 << 0x11;
    M2C_FIELD(arg0, s16 *, 0xA0) = (s16) ((gScreenX + M2C_FIELD(arg1, u16 *, 0)) * 0x10);
    M2C_FIELD(arg0, s32 *, 0xA4) = arg2;
    M2C_FIELD(arg0, s16 *, 0xA2) = (s16) ((gScreenY + ((s32) M2C_FIELD(arg1, s32 *, 4) / (s32) gResV_div)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xB0) = (s16) ((gScreenX + M2C_FIELD(arg1, u16 *, 8)) * 0x10);
    M2C_FIELD(arg0, s32 *, 0xB4) = arg2;
    M2C_FIELD(arg0, s16 *, 0xB2) = (s16) ((gScreenY + ((s32) M2C_FIELD(arg1, s32 *, 0xC) / (s32) gResV_div)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xC0) = (s16) ((gScreenX + M2C_FIELD(arg1, u16 *, 0x10)) * 0x10);
    M2C_FIELD(arg0, s32 *, 0xC4) = arg2;
    M2C_FIELD(arg0, s16 *, 0xC2) = (s16) ((gScreenY + ((s32) M2C_FIELD(arg1, s32 *, 0x14) / (s32) gResV_div)) * 0x10);
    M2C_FIELD(arg0, s16 *, 0xD0) = (s16) ((gScreenX + M2C_FIELD(arg1, u16 *, 0x18)) * 0x10);
    M2C_FIELD(arg0, s32 *, 0xD4) = arg2;
    M2C_FIELD(arg0, s64 *, 0x98) = (s64) (M2C_FIELD(arg3, s32 *, 0) | temp_s4 | (((s64) M2C_FIELD(arg3, s32 *, 8) << 0x10) | ((s64) M2C_FIELD(arg3, s32 *, 4) << 8)) | ((s64) M2C_FIELD(arg3, s32 *, 0xC) << 0x18));
    M2C_FIELD(arg0, s64 *, 0xC8) = (s64) (M2C_FIELD(arg3, s32 *, 0x30) | temp_s4 | (((s64) M2C_FIELD(arg3, s32 *, 0x38) << 0x10) | ((s64) M2C_FIELD(arg3, s32 *, 0x34) << 8)) | ((s64) M2C_FIELD(arg3, s32 *, 0x3C) << 0x18));
    M2C_FIELD(arg0, s64 *, 0xA8) = (s64) (M2C_FIELD(arg3, s32 *, 0x10) | temp_s4 | (((s64) M2C_FIELD(arg3, s32 *, 0x18) << 0x10) | ((s64) M2C_FIELD(arg3, s32 *, 0x14) << 8)) | ((s64) M2C_FIELD(arg3, s32 *, 0x1C) << 0x18));
    M2C_FIELD(arg0, s16 *, 0xD2) = (s16) ((gScreenY + ((s32) M2C_FIELD(arg1, s32 *, 0x1C) / (s32) gResV_div)) * 0x10);
    M2C_FIELD(arg0, s64 *, 0xB8) = (s64) (M2C_FIELD(arg3, s32 *, 0x20) | temp_s4 | (((s64) M2C_FIELD(arg3, s32 *, 0x28) << 0x10) | ((s64) M2C_FIELD(arg3, s32 *, 0x24) << 8)) | ((s64) M2C_FIELD(arg3, s32 *, 0x2C) << 0x18));
}
