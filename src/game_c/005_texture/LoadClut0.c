/* TIM palette transfer with native block and palette records. */
typedef signed char s8;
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
void free(void *);
void *memcpy(void *, const void *, unsigned int);
void *pMalloc(unsigned int);
int sceGsExecLoadImage(void *, void *);
int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern s8 LoadImageEnv[];
typedef struct {
    u64 address;
    s32 width, height, psm;
    s32 reserved[3];
} Palette;
extern Palette *gulClutData;

typedef struct {
    u32 size;
    u16 x, y, width;
    s16 height;
} TimClutBlock;

typedef struct {
    u64 words[4];
} ClutTile;

u64 LoadClut0(TimClutBlock *arg0, u32 arg1, s16 arg2, s32 arg3) {
    s32 sp0;
    s32 sp4;
    u64 palette_index_field;
    s16 temp_a4;
    s16 temp_a5_2;
    u64 temp_a1;
    s32 temp_a2;
    s32 temp_a5;
    s32 temp_s0;
    u16 transfer_blocks;
    s32 temp_v0_2;
    s64 temp_v1_2;
    s32 var_a1;
    s32 var_s5;
    u64 temp_v1_3;
    s32 tile;
    ClutTile *tile_buffer;
    void *temp_v0;
    Palette *temp_v0_3;
    Palette *temp_v1;
    const ClutTile *source_tile;

    temp_a1 = arg1 & 7;
    var_s5 = 0;
    sp0 = arg0->height;
    temp_s0 = arg0->size;
    switch (temp_a1) {
    case 0: var_s5 = 1; break;
    case 1: var_s5 = 16; break;
    }
    temp_s0 -= 12;
    palette_index_field = (u64)(s64)arg2 << 48;
    sp4 = arg3 << 5;
    temp_v0 = pMalloc(temp_s0);
    memcpy(temp_v0, arg0 + 1, temp_s0);
    tile_buffer = pMalloc(sizeof(*tile_buffer));
    var_a1 = 0;
    if (sp0 > 0) {
        do {
            temp_a2 = (arg3 + var_a1) << 5;
            tile = 0;
            temp_v0_2 = ((Palette *)(temp_a2 + (u8 *)gulClutData))->width;
            temp_v1_2 = (s64)((temp_v0_2 + 63) / 64);
            if (var_s5 != 0) {
                transfer_blocks = temp_v1_2;
                source_tile = (const ClutTile *)((const u8 *)temp_v0 + var_a1 * (var_s5 * 2) * 0x10);
                do {
                    u16 address_blocks;
                    tile_buffer->words[0] = source_tile->words[0];
                    temp_a5 = tile / 2;
                    tile_buffer->words[1] = source_tile->words[1];
                    temp_a5_2 = temp_a5 * 2;
                    temp_a4 = (tile - (temp_a5 * 2)) * 8;
                    tile += 1;
                    tile_buffer->words[2] = source_tile->words[2];
                    temp_v1_3 = source_tile->words[3];
                    source_tile++;
                    tile_buffer->words[3] = temp_v1_3;
                    temp_v0_3 = (Palette *)(temp_a2 + (u8 *)gulClutData);
                    address_blocks = temp_v0_3->address >> 6;
                    sceGsSetDefLoadImage(LoadImageEnv, (s16)address_blocks, (s16)transfer_blocks, (s16)temp_v0_3->psm, temp_a4, temp_a5_2, 8, 2);
                    FlushCache(0);
                    SetDraw(0);
                    sceGsExecLoadImage(LoadImageEnv, tile_buffer);
                    WaitLoadImage();
                    SetDraw(1);
                } while (tile < var_s5);
            }
            var_a1 += 1;
        } while (var_a1 < sp0);
    }
    free(tile_buffer);
    free(temp_v0);
    temp_v1 = (Palette *)(sp4 + (u8 *)gulClutData);
    {
        u64 base_blocks = temp_v1->address >> 6;
        u64 format = (u64)(s64)temp_v1->psm << 51;
        u64 base_and_load = (base_blocks << 37) | (1ULL << 63);
        u64 index_and_format = (palette_index_field << 8) | format;
        return base_and_load | index_and_format;
    }
}
