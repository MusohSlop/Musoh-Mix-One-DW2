/* TIM2 palette upload. The fourth argument supplies the container format.
   Only the fifth argument overrides the image kind used for the upload. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;

s32 FlushCache();                        /* extern */
void SetDraw(int);                           /* extern */
void WaitLoadImage(void);                            /* extern */
s32 sceGsExecLoadImage();         /* extern */
s32 sceGsSetDefLoadImage(void *, s16, s16, s16, s16, s16, s16, s16);
extern s8 LoadImageEnv[];
typedef struct {
    u64 address;
    s32 width, height, psm;
    s32 reserved[3];
} ClutEntry;
extern ClutEntry *gulClutData;

typedef struct {
    u32 total, clut_size, image_size;
    u16 header_size, colors;
    u8 type, mipmaps, clut_type, image_type;
    u16 width, height;
} Tim2Image;

u64 LoadTim2Clt(void *arg0, Tim2Image *arg1, s32 arg2, s32 unused, s32 arg4) {
    void *env = LoadImageEnv;
    s16 transfer_height;
    s16 transfer_width;
    s32 temp_a2;
    s64 transfer_blocks;
    u16 address_blocks;
    u32 row_offset;
    u32 bank_offset;
    s64 var_a5, saved_linear;
    u32 var_s1;
    u64 temp_a1, base_blocks, psm, descriptor;
    u8 var_a0;
    ClutEntry *temp_v0_2;
    ClutEntry *temp_v1;

    var_a5 = 0;
    transfer_width = 0;
    transfer_height = 0;
    unused = 0;
    var_a0 = 4;
    if (arg4 == 0) {
        var_a0 = arg1->image_type;
    }
    switch (var_a0) {
    case 4:
        if (!(arg1->clut_type & 0x80)) {
            transfer_width = 8;
            transfer_height = 2;
        } else {
            var_a5 = 1;
            transfer_width = 16;
            transfer_height = 1;
        }
        unused = arg1->colors >> 4;
        break;
    case 5:
        if (!(arg1->clut_type & 0x80)) {
            transfer_width = 16;
            transfer_height = 16;
        } else {
            var_a5 = 1;
            transfer_width = 256;
            transfer_height = 1;
        }
        unused = arg1->colors >> 8;
        break;
    }
    bank_offset = (u32)arg2 << 5;
    saved_linear = var_a5;
    if (unused != 0) {
        var_s1 = unused;
        row_offset = bank_offset;
        do {
            temp_v0_2 = (ClutEntry *)(row_offset + (u32)gulClutData);
            temp_a2 = temp_v0_2->width;
            temp_a1 = temp_v0_2->address;
            row_offset += 0x20;
            transfer_blocks = (s64)((temp_a2 + 63) / 64);
            address_blocks = temp_a1 >> 6;
            sceGsSetDefLoadImage(env, (s16)address_blocks, (s16)transfer_blocks, (s16)temp_v0_2->psm, 0, 0, transfer_width, transfer_height);
            FlushCache(0);
            SetDraw(0);
            sceGsExecLoadImage(env, arg0);
            WaitLoadImage();
            SetDraw(1);
        } while (--var_s1 != 0);
    }
    temp_v1 = (ClutEntry *)(bank_offset + (u32)gulClutData);
    base_blocks = temp_v1->address >> 6;
    descriptor = (base_blocks << 37) | (0x8000ULL << 48);
    psm = (s64)temp_v1->psm;
    return descriptor | ((saved_linear << 55) | (psm << 51));
}
