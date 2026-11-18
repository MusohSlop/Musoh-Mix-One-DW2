/* Upload a TIM palette to an allocated GS address and return its TEX0 fields. */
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
void *memcpy(void*,const void*,unsigned int);                /* extern */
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

/* The GS format controls the VRAM address step between palettes. */
static __inline__ s32 PaletteStride(s32 width, s32 height, s32 format)
{
    switch (format) {
    case 0: case 1: case 0x30: case 0x31:
        return width * height;
    case 2: case 0xA: case 0x32: case 0x3A:
        return width * height / 2;
    case 0x13:
        return width * height / 4;
    case 0x14:
        return width * height / 8;
    }
    return 0;
}

u64 LoadClut0ToAdr(TimClutBlock *palette_block, u32 tim_flags, s16 palette_selector, u64 initial_address, s64 storage_mode, u64 *out_next_address) {
    struct { u16 width, height; u64 format; } layout __attribute__((aligned(16)));
    sceGsLoadImage *env = &LoadImageEnv;
    u64 *next_address;
    void *palette_data;
    s64 palette_stride;
    s32 palette_count;
    u64 transfer_blocks;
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
    s32 stride_bytes;
    s32 payload_bytes;
    s32 tile_count;
    s64 signed_format;
    s64 last_word;
    s64 upload_format;
    u32 tile_index;
    u64 address;
    ClutTile *upload_tile;
    void *allocated_palette;
    const ClutTile *source_tile;

    tim_mode = tim_flags & 7;
    tile_count = 0;
    block_size = palette_block->size;
    palette_count = palette_block->height;
    layout.format = storage_mode;
    next_address = out_next_address;
    switch (tim_mode) {
    case 0:
        layout.width = 8;
        signed_format = (s64)(s32)layout.format;
        layout.height = 2;
        upload_format = signed_format;
        get_buff_w(signed_format, &layout.width, &layout.height);
        tile_count = 1;
        break;
    case 1:
        tile_count = 16;
        layout.width = 16;
        signed_format = (s64)(s32)layout.format;
        layout.height = 16;
        get_buff_w(signed_format, &layout.width, &layout.height);
        upload_format = signed_format;
        break;
    default:
        upload_format = (s64)(s32)storage_mode;
        break;
    }
    payload_bytes = block_size - 12;
    allocated_palette = pMalloc(payload_bytes);
    palette_data = allocated_palette;
    memcpy(allocated_palette, palette_block + 1, payload_bytes);
    upload_tile = pMalloc(sizeof(ClutTile));
    stride_bytes = PaletteStride(layout.width, layout.height, (s32)upload_format);
    address = initial_address;
    biased_width = layout.width + 0x3F;
    palette_stride = (s64) stride_bytes;
    rounded_width = biased_width;
    if (rounded_width < 0)
        rounded_width = layout.width + 126;
    transfer_blocks = (u64)rounded_width >> 6;
    palette_index = 0;
    base_blocks = address >> 6;
    palette_bits = (u64)(s64)palette_selector << 48;
    format_bits = layout.format << 0x33;
    if (palette_count > 0) {
        do {
            tile_index = 0;
            if (tile_count != 0) {
                /* These register inputs are fixed for all tiles in this palette. */
                s16 dest_base = (s16)(address >> 6);
                s16 dest_blocks = (s16)transfer_blocks;
                s16 dest_format = (s16)layout.format;
                source_tile = (const ClutTile *)palette_data + (palette_index * tile_count);
                do {
                    upload_tile->words[0] = source_tile->words[0];
                    tile_row = (s32) (tile_index + (tile_index >> 0x1F)) >> 1;
                    upload_tile->words[1] = source_tile->words[1];
                    tile_y = tile_row * 2;
                    tile_x = (tile_index - (tile_row * 2)) * 8;
                    upload_tile->words[2] = source_tile->words[2];
                    tile_index += 1;
                    last_word = source_tile->words[3];
                    source_tile++;
                    upload_tile->words[3] = last_word;
                    sceGsSetDefLoadImage(env, dest_base, dest_blocks, dest_format, tile_x, tile_y, 8, 2);
                    FlushCache(0);
                    SetDraw(0);
                    sceGsExecLoadImage(env, (qword *)upload_tile);
                    WaitLoadImage();
                    SetDraw(1);
                } while ((s32) tile_index < tile_count);
            }
            palette_index += 1;
            address += palette_stride;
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
