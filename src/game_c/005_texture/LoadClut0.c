/* TIM palette transfer with native block and palette records. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#endif

void FlushCache(int);
void SetDraw(int);
void WaitLoadImage(void);
void free(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
void *memcpy(void *, const void *, unsigned int);
#endif
void *pMalloc(unsigned int);

typedef struct sceGsLoadImage sceGsLoadImage;
typedef unsigned int qword __attribute__((mode(TI)));
int sceGsExecLoadImage(sceGsLoadImage *, qword *);
int sceGsSetDefLoadImage(sceGsLoadImage *, short, short, short, short, short, short, short);
extern sceGsLoadImage LoadImageEnv;

typedef struct {
    u64 address;
    s32 width, height, psm;
    s32 reserved[3];
} Palette;
/* FAKEMATCH: gulClutData is a plain Palette * global. Reading it as a struct member keeps alias.c's
   fixed-scalar/varying-struct rule from letting sched1 hoist its reload above the tile stores. */
extern struct ClutRoot { Palette *data; } gulClutData;

typedef struct {
    u32 size;
    u16 x, y, width;
    s16 height;
} TimClutBlock;

/* FAKEMATCH: the tile is four u64 words; the qword member puts its stores in alias set 0 so they
   may alias the gulClutData reload, as in the original order. */
typedef union {
    u64 words[4];
    qword q[2];
} ClutTile;

u64 LoadClut0(TimClutBlock *clut, u32 clut_type, s16 palette_index, s32 bank_index) {
    s32 palette_count;
    s32 first_bank_offset;
    u64 palette_index_field;
    s16 tile_x;
    s16 tile_y;
    u64 clut_mode;
    s32 bank_offset;
    s32 tile_row;
    u32 payload_size;
    u32 raw_size;
    u16 transfer_blocks;
    s32 bank_width;
    s64 rounded_width_blocks;
    s32 row;
    s32 tiles_per_palette;
    u64 last_word;
    s32 tile;
    ClutTile *tile_buffer;
    void *palette_data;
    Palette *bank;
    Palette *first_bank;
    const ClutTile *source_tile;
    sceGsLoadImage *env = &LoadImageEnv;

    clut_mode = clut_type & 7;
    tiles_per_palette = 0;
    raw_size = clut->size;
    palette_count = clut->height;
    switch (clut_mode) {
    case 0: tiles_per_palette = 1; break;
    case 1: tiles_per_palette = 16; break;
    }
    payload_size = raw_size - 12;
    first_bank_offset = bank_index << 5;
    palette_data = pMalloc(payload_size);
    memcpy(palette_data, clut + 1, payload_size);
    palette_index_field = (u64)(s64)palette_index << 48;
    tile_buffer = pMalloc(sizeof(*tile_buffer));
    row = 0;
    if (palette_count > 0) {
        do {
            s32 next_row;
            /* FAKEMATCH: the original sets tile = 0. Combine folds this to 0 after cse, so the set has no
               REG_EQUAL constant note and local-alloc does not double tile's live length; tile then outranks
               tile_buffer in global alloc and takes s1 as in the original. */
            tile = (u32)(u8)row >> 8;
            next_row = row + 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* (the buffer's address not made a number: 64-bit) */
            bank_width = ((Palette *)((char *)gulClutData.data + ((bank_index + row) << 5)))->width;
#else
            bank_width = ((Palette *)(((bank_index + row) << 5) + (u32)gulClutData.data))->width;
#endif
            rounded_width_blocks = (s64)((bank_width + 63) / 64);
            if (tiles_per_palette != 0) {
                transfer_blocks = rounded_width_blocks;
                bank_offset = (bank_index + row) << 5;
                source_tile = (const ClutTile *)((const qword *)palette_data + row * (tiles_per_palette << 1));
                do {
                    u16 address_blocks;
                    tile_buffer->words[0] = source_tile->words[0];
                    tile_row = tile / 2;
                    tile_buffer->words[1] = source_tile->words[1];
                    tile_y = tile_row * 2;
                    tile_x = (tile - (tile_row * 2)) * 8;
                    tile += 1;
                    tile_buffer->words[2] = source_tile->words[2];
                    last_word = source_tile->words[3];
                    source_tile++;
                    tile_buffer->words[3] = last_word;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    bank = (Palette *)((char *)gulClutData.data + bank_offset);
#else
                    bank = (Palette *)(bank_offset + (u32)gulClutData.data);
#endif
                    address_blocks = bank->address >> 6;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    r_image_load_init(env, (s16)address_blocks,
                                         (s16)transfer_blocks, (s16)bank->psm,
                                         tile_x, tile_y, 8, 2);
#else
                    sceGsSetDefLoadImage(env, (s16)address_blocks,
                                         (s16)transfer_blocks, (s16)bank->psm,
                                         tile_x, tile_y, 8, 2);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_TEXTURE_LOAD(address_blocks, transfer_blocks, bank->psm, tile_x, tile_y, 8, 2, tile_buffer);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
                    FlushCache(0);
#endif
                    SetDraw(0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    r_image_load(env, (qword *)tile_buffer);
#else
                    sceGsExecLoadImage(env, (qword *)tile_buffer);
#endif
                    WaitLoadImage();
                    SetDraw(1);
                } while (tile < tiles_per_palette);
            }
            row = next_row;
        } while (row < palette_count);
    }
    free(tile_buffer);
    free(palette_data);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    first_bank = (Palette *)((char *)gulClutData.data + first_bank_offset);
#else
    first_bank = (Palette *)(first_bank_offset + (u32)gulClutData.data);
#endif
    {
        u64 base_blocks = first_bank->address >> 6;
        u64 format = (u64)(s64)first_bank->psm << 51;
        u64 base_and_load = (base_blocks << 37) | (1ULL << 63);
        u64 index_and_format = (palette_index_field << 8) | format;
        return base_and_load | index_and_format;
    }
}
