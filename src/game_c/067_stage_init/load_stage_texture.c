/* stage_init.c: load_stage_texture */
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define STAGE_TIM2_ID 568 /* EU texture id base */
#else
#define STAGE_TIM2_ID 680
#endif
typedef unsigned long long u64;

typedef struct StageTexFile {
    int sector;
    int size;
    int pad[2];
} StageTexFile;

typedef struct TexEntry {
    int pad0;
    int offset;                 /* 0x04: from start of file */
    unsigned short id;          /* 0x08: slot in the texture address table */
    unsigned short mode;        /* 0x0a */
    unsigned short type;        /* 0x0c */
    unsigned short pad0e;
} TexEntry;

typedef struct TexBuffData {
    u64 adr;
    int width;
    int height;
    int psm;
    int reserved[3];
} TexBuffData;

typedef struct StageTextureImage {
    int count;
    TexEntry entries[0];
} StageTextureImage;

extern TexBuffData *gulTexData;
extern u64 Stage_last_tex0add;
extern void *sec_read(int sector, int size);
extern u64 load_tim2_to_adr(void *tim, u64 adr, int id);
extern u64 load_tim_clut_to_adr(void *tim, u64 adr, u64 *next);
extern u64 load_tim_to_adr(void *tim, u64 adr, int mode, int flag);
extern u64 get_next_tbuff_adr(u64 adr);
extern void free(void *);

void load_stage_texture(int stage, u64 *tex)
{
    StageTexFile files[8] = {
#if DW2_REGION >= DW2_REGION_EU
        { 0x633a, 0x18a }, { 0x4932, 0x190 }, { 0x8b3f, 0x13c }, { 0x98c6, 0x167 },
        { 0x7a1f, 0x181 }, { 0x54a5, 0x196 }, { 0xa4ee, 0x167 }, { 0x6f48, 0x17d },
#elif DW2_REGION >= DW2_REGION_US
        { 0x6adb, 0x18a }, { 0x50d3, 0x190 }, { 0x92e0, 0x13c }, { 0xa067, 0x167 },
        { 0x81c0, 0x181 }, { 0x5c46, 0x196 }, { 0xac8f, 0x167 }, { 0x76e9, 0x17d },
#else
        { 0x6ade, 0x18a }, { 0x50d3, 0x190 }, { 0x92df, 0x13c }, { 0xa065, 0x167 },
        { 0x81c1, 0x181 }, { 0x5c46, 0x196 }, { 0xac8d, 0x167 }, { 0x76eb, 0x17d },
#endif
    };
    StageTextureImage *data;
    TexEntry *entry;
    int i, count, limit, tim2;
    u64 adr, result;
    u64 t;

    limit = (stage == 6) ? 64 : 66;
    tim2 = 0;
    data = sec_read(files[stage].sector, files[stage].size);
    entry = data->entries;
    t = gulTexData[31].adr;
    adr = t;
    count = data->count;
    for (i = 0; i < count; i++, entry++) {
        void *tim = (char *)data + entry->offset;
        if (entry->type == 6) {
            result = load_tim2_to_adr(tim, adr, tim2++ + STAGE_TIM2_ID);
            adr = get_next_tbuff_adr(result);
            tex[entry->id] = result;
        } else {
            if (entry->mode >= limit) {
                result = load_tim_clut_to_adr(tim, adr, &adr);
            } else {
                result = load_tim_to_adr(tim, adr, entry->mode, 0);
                adr = get_next_tbuff_adr(result);
            }
            if (entry->type != 5)
                tex[entry->id] = result;
        }
    }
    t = adr;
    Stage_last_tex0add = t;
    free(data);
}
