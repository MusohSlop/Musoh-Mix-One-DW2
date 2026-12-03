/* Upload a TIM palette to an allocated GS address and return its TEX0 fields. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#endif
#define NULL 0
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;

void FlushCache(int);                        /* extern */
void SetDraw(int);                           /* extern */
void WaitLoadImage(void);                            /* extern */
void free(void*);                               /* extern */
void get_buff_w(int, u16 *, u16 *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memcpy(void*,const void*,__SIZE_TYPE__);                /* extern */
#else
void *memcpy(void*,const void*,unsigned int);                /* extern */
#endif
void *pMalloc(unsigned int);                                 /* extern */
typedef struct sceGsLoadImage sceGsLoadImage;
typedef unsigned int qword __attribute__((mode(TI)));
int sceGsExecLoadImage(sceGsLoadImage *, qword *);      /* extern */
int sceGsSetDefLoadImage(sceGsLoadImage *, s16, s16, s16, s16, s16, s16, s16); /* extern */
extern sceGsLoadImage LoadImageEnv;

typedef struct {
    s64 words[4];
} ClutTile;

typedef struct {
    u32 size;
    u16 x, y, width;
    s16 height;
} TimClutBlock;

/* The GS format controls the VRAM address step between palettes (same table as calc in
   init_texture_buffer: a zero default and one result per format group). */
static __inline__ s64 PaletteStride(s32 format, u16 width, u16 height)
{
    s64 size = 0;
    switch (format) {
    case 0: case 1: case 0x30: case 0x31: size = width * height; break;
    case 2: case 0xA: case 0x32: case 0x3A: size = width * height / 2; break;
    case 0x13: size = width * height / 4; break;
    case 0x14: size = width * height / 8; break;
    }
    return size;
}

u64 LoadClut0ToAdr(TimClutBlock *palette_block, u32 tim_flags, s16 palette_selector, u64 initial_address, s64 storage_mode, u64 *out_next_address) {
    u16 width, height;
    sceGsLoadImage *env = &LoadImageEnv;
    u64 *next_address;
    void *palette_data;
    s64 palette_stride;
    s32 palette_count;
    u64 transfer_blocks;
    s32 tile_qwords;
    u64 format_bits;
    u64 base_blocks;
    u64 palette_bits;
    s16 tile_x;
    s16 tile_y;
    s32 biased_width, rounded_width;
    s32 tim_mode;
    s32 tile_row;
    s32 block_size;
    s32 palette_index;
    s64 stride_bytes;
    s32 payload_bytes;
    s32 tile_count;
    s64 last_word;
    u32 tile_index;
    u64 address;
    ClutTile *upload_tile;
    void *allocated_palette;
    const ClutTile *source_tile;

    tim_mode = tim_flags & 7;
    tile_count = 0;
    block_size = palette_block->size;
    next_address = out_next_address;
    palette_count = palette_block->height;
    switch (tim_mode) {
    case 0:
        width = 8;
        height = 2;
        get_buff_w(storage_mode, &width, &height);
        tile_count = 1;
        break;
    case 1:
        tile_count = 16;
        width = 16;
        height = 16;
        get_buff_w(storage_mode, &width, &height);
        break;
    }
    payload_bytes = block_size - 12;
    allocated_palette = pMalloc(payload_bytes);
    palette_data = allocated_palette;
    memcpy(allocated_palette, palette_block + 1, payload_bytes);
    upload_tile = pMalloc(sizeof(ClutTile));
    stride_bytes = PaletteStride(storage_mode, width, height);
    address = initial_address;
    biased_width = width + 0x3F;
    palette_stride = stride_bytes;
    rounded_width = biased_width;
    if (rounded_width < 0)
        rounded_width = width + 126;
    transfer_blocks = (u64)rounded_width >> 6;
    palette_index = 0;
    base_blocks = address >> 6;
    palette_bits = (u64)(s64)palette_selector << 48;
    format_bits = (u64)storage_mode << 0x33;
    if (palette_count > 0) {
        do {
            tile_index = 0;
            if (tile_count != 0) {
                tile_qwords = tile_count << 1;
                source_tile = (const ClutTile *)palette_data;
                source_tile = (const ClutTile *)((const qword *)source_tile + palette_index * tile_qwords);
                do {
                    upload_tile->words[0] = source_tile[tile_index].words[0];
                    upload_tile->words[1] = source_tile[tile_index].words[1];
                    upload_tile->words[2] = source_tile[tile_index].words[2];
                    tile_row = (s32) (tile_index + (tile_index >> 0x1F)) >> 1;
                    last_word = source_tile[tile_index].words[3];
                    tile_y = tile_row * 2;
                    tile_x = (tile_index - (tile_row * 2)) * 8;
                    tile_index += 1;
                    upload_tile->words[3] = last_word;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    r_image_load_init(env, address >> 6, transfer_blocks, storage_mode, tile_x, tile_y, 8, 2);
#else
                    sceGsSetDefLoadImage(env, address >> 6, transfer_blocks, storage_mode, tile_x, tile_y, 8, 2);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_TEXTURE_LOAD(address >> 6, transfer_blocks, storage_mode, tile_x, tile_y, 8, 2, upload_tile);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
                    FlushCache(0);
#endif
                    SetDraw(0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    r_image_load(env, (qword *)upload_tile);
#else
                    sceGsExecLoadImage(env, (qword *)upload_tile);
#endif
                    WaitLoadImage();
                    SetDraw(1);
                } while ((s32) tile_index < tile_count);
            }
            address += palette_stride;
            palette_index += 1;
        } while (palette_index < palette_count);
    }
    free(upload_tile);
    free(palette_data);
    if (next_address != NULL) {
        *next_address = address;
    }
    {
        u64 base_and_load = (base_blocks << 37) | (1ULL << 63);
        u64 index_and_format = (palette_bits << 8) | format_bits;
        return base_and_load | index_and_format;
    }
}
