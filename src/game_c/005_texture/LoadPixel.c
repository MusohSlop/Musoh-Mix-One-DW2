/* texture.c: upload a TIM image to a texture-bank slot and return TEX0. */
typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct sceGsLoadImage sceGsLoadImage;

typedef struct {
    unsigned int size;
    unsigned short x, y;
    short width, height;
} TimImage;

typedef struct {
    u64 address;
    int width, height;
    int psm;
    int pad[3];
} TexBuffData;

extern sceGsLoadImage LoadImageEnv;
extern TexBuffData *gulTexData;

extern void FlushCache(int), SetDraw(int), WaitLoadImage(void), free(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void *, const void *, __SIZE_TYPE__), *pMalloc(unsigned int);
#else
extern void *memcpy(void *, const void *, unsigned int), *pMalloc(unsigned int);
#endif
extern int sceGsExecLoadImage(sceGsLoadImage *, u128 *);
extern int sceGsSetDefLoadImage(sceGsLoadImage *, short, short, short, short, short, short, short);

static __inline__ short pixel_exponent(short dimension)
{
    int exponent = 0, size = 1;
    if (size < dimension) {
        do {
            exponent++;
            size *= 2;
        } while (exponent < 10 && size < dimension);
    }
    return exponent;
}

u64 LoadPixel(const TimImage *image, unsigned int type, unsigned short x,
              unsigned short y, int texture)
{
    sceGsLoadImage *env = &LoadImageEnv;
    unsigned short blocks;
    short width, height;
    unsigned int format;
    unsigned int payload_size;
    int buffer_width;
    void *pixels;
    short psm;
    const unsigned char *cursor = (const unsigned char *)image;
    unsigned int size = image->size;
    int off;

    format = type & 7;
    buffer_width = gulTexData[texture].width;
    cursor += sizeof(image->size) + sizeof(image->x) + sizeof(image->y);
    height = ((const short *)cursor)[1];
    width = ((const short *)cursor)[0];
    blocks = (buffer_width + 63) / 64;
    cursor += sizeof(width) + sizeof(height);
    switch (format) {
    default:
        psm = 1;
        width = width * 2 / 3;
        break;
    case 0:
        psm = 20;
        width *= 4;
        break;
    case 1:
        psm = 19;
        width *= 2;
        break;
    case 2:
        psm = 2;
        break;
    }

    payload_size = size - sizeof(*image);
    /* Convert the slot index to its byte offset before the upload calls. */
    off = texture * sizeof(*gulTexData);
    pixels = pMalloc(payload_size);
    memcpy(pixels, cursor, payload_size);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_image_load_init(env,
        ((const TexBuffData *)((const char *)gulTexData + off))->address >> 6,
        (short)blocks, psm, (short)(x & 0xffff), (short)(y & 0xffff), width, height);
#else
    sceGsSetDefLoadImage(env,
        ((const TexBuffData *)(off + (int)gulTexData))->address >> 6,
        (short)blocks, psm, (short)(x & 0xffff), (short)(y & 0xffff), width, height);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_TEXTURE_LOAD(((const TexBuffData *)((const char *)gulTexData + off))->address >> 6, blocks, psm, x, y, width, height, pixels);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
    SetDraw(0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_image_load(env, pixels);
#else
    sceGsExecLoadImage(env, pixels);
#endif
    WaitLoadImage();
    SetDraw(1);
    free(pixels);
    {
        u64 psm_high = (u64)psm << 48;
        u64 block_field = blocks;
        int offset;
        const TexBuffData *entry;
        const TexBuffData *entry2;
        short tw, th;
        const unsigned char *texture_bank;
        u64 address_and_color, width_format, height_stride;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1   /* (the table's address not made a number: 64-bit) */
        entry = (const TexBuffData *)((const char *)gulTexData + off);
        offset = off;
        tw = pixel_exponent(entry->width);
        entry2 = (const TexBuffData *)((const char *)gulTexData + offset);
        texture_bank = (const unsigned char *)gulTexData;
        th = pixel_exponent(entry2->height);
        address_and_color =
            (((const TexBuffData *)(texture_bank + offset))->address >> 6) | (1ULL << 34);
#else
        entry = (const TexBuffData *)(off + (int)gulTexData);
        offset = off;
        tw = pixel_exponent(entry->width);
        entry2 = (const TexBuffData *)(offset + (int)gulTexData);
        texture_bank = (const unsigned char *)gulTexData;
        th = pixel_exponent(entry2->height);
        address_and_color =
            (((const TexBuffData *)(offset + (int)texture_bank))->address >> 6) | (1ULL << 34);
#endif
        width_format = ((u64)tw << 26) | (psm_high >> 28);
        {
            u64 result = address_and_color | width_format;
            height_stride = (block_field << 14) | ((u64)th << 30);
            return result | height_stride;
        }
    }
}
