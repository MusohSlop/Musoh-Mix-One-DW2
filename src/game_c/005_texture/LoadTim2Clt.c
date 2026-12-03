/* Upload a TIM2 palette with an optional 4-bit image override. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#endif
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;

void FlushCache(int);
void SetDraw(int);
void WaitLoadImage(void);
typedef struct sceGsLoadImage sceGsLoadImage;
typedef unsigned int qword __attribute__((mode(TI)));
int sceGsExecLoadImage(sceGsLoadImage *, qword *);
int sceGsSetDefLoadImage(sceGsLoadImage *, s16, s16, s16, s16, s16, s16, s16);
extern sceGsLoadImage LoadImageEnv;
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

u64 LoadTim2Clt(void *palette, Tim2Image *image, s32 bank_index, s32 unused, s32 force_4bit)
{
    sceGsLoadImage *env = &LoadImageEnv;
    s16 transfer_height;
    s16 transfer_width;
    s32 bank_width, palette_count;
    s64 transfer_blocks;
    u16 address_blocks;
    u32 row_offset;
    unsigned int uploaded;
    u32 bank_offset;
    s64 linear, linear_field;
    u32 remaining;
    u64 bank_address, base_blocks, psm, descriptor;
    u8 image_type;
    ClutEntry *entry;
    ClutEntry *first_entry;

    linear = 0;
    transfer_width = 0;
    transfer_height = 0;
    palette_count = 0;
    image_type = 4;
    if (force_4bit == 0) {
        image_type = image->image_type;
    }
    switch (image_type) {
    case 4:
        if (!(image->clut_type & 0x80)) {
            transfer_width = 8;
            transfer_height = 2;
        } else {
            linear = 1;
            transfer_width = 16;
            transfer_height = 1;
        }
        palette_count = image->colors >> 4;
        break;
    case 5:
        if (!(image->clut_type & 0x80)) {
            transfer_width = 16;
            transfer_height = 16;
        } else {
            linear = 1;
            transfer_width = 256;
            transfer_height = 1;
        }
        palette_count = image->colors >> 8;
        break;
    }
    bank_offset = (u32)bank_index << 5;
    linear_field = linear;
    if (palette_count != 0) {
        remaining = palette_count;
        uploaded = 0;
        do {
            row_offset = bank_offset + uploaded * sizeof(ClutEntry);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* (the table's address not made a number: 64-bit) */
            entry = (ClutEntry *)((char *)gulClutData + row_offset);
#else
            entry = (ClutEntry *)(row_offset + (u32)gulClutData);
#endif
            bank_width = entry->width;
            bank_address = entry->address;
            transfer_blocks = (s64)((bank_width + 63) / 64);
            address_blocks = bank_address >> 6;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            r_image_load_init(env, (s16)address_blocks, (s16)transfer_blocks,
                                 (s16)entry->psm, 0, 0, transfer_width, transfer_height);
#else
            sceGsSetDefLoadImage(env, (s16)address_blocks, (s16)transfer_blocks,
                                 (s16)entry->psm, 0, 0, transfer_width, transfer_height);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_TEXTURE_LOAD((s16)address_blocks, (s16)transfer_blocks, (s16)entry->psm, 0, 0, transfer_width, transfer_height, palette);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
            FlushCache(0);
#endif
            SetDraw(0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            r_image_load(env, (qword *)palette);
#else
            sceGsExecLoadImage(env, (qword *)palette);
#endif
            WaitLoadImage();
            SetDraw(1);
            uploaded++;
        } while (--remaining != 0);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    first_entry = (ClutEntry *)((char *)gulClutData + bank_offset);
#else
    first_entry = (ClutEntry *)(bank_offset + (u32)gulClutData);
#endif
    base_blocks = first_entry->address >> 6;
    descriptor = (base_blocks << 37) | (0x8000ULL << 48);
    psm = (s64)first_entry->psm;
    return descriptor | ((linear_field << 55) | (psm << 51));
}
