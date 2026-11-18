/* texture.c: upload a TIM image to a supplied GS address and return TEX0. */
#include "005_texture.h"

typedef struct sceGsLoadImage sceGsLoadImage;

typedef struct {
    unsigned int size;
    unsigned short x, y;
    short width, height;
} TimImage;

extern void FlushCache(int), SetDraw(int), WaitLoadImage(void), free(void *);
extern void get_buff_w(int, unsigned short *, unsigned short *);
extern void *pMalloc(unsigned int), *memcpy(void *, const void *, unsigned int);
extern int sceGsSetDefLoadImage(sceGsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(sceGsLoadImage *, u128 *);
extern sceGsLoadImage LoadImageEnv;

static __inline__ short TexturePower(short size)
{
    int power = 0, value = 1;
    while (power < 10 && value < size) {
        power++;
        value <<= 1;
    }
    return power;
}

u64 LoadPixelToAdr(const TimImage *image, unsigned int type, u64 address)
{
    sceGsLoadImage *env = &LoadImageEnv;
    u128 *pixels;
    unsigned short adjusted_width, adjusted_height;
    unsigned short blocks;
    const unsigned char *cursor = (const unsigned char *)image;
    short psm;
    unsigned int format = type & 7;
    unsigned int size = image->size, payload_size;
    short width, height;

    cursor += sizeof(image->size) + sizeof(image->x) + sizeof(image->y);
    height = ((const short *)cursor)[1];
    width = ((const short *)cursor)[0];
    cursor += sizeof(width) + sizeof(height);
    switch (format) {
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
    default:
        psm = 1;
        width = width * 2 / 3;
        break;
    }

    adjusted_width = width;
    adjusted_height = height;
    get_buff_w(psm, &adjusted_width, &adjusted_height);
    address >>= 6;
    blocks = (adjusted_width + 63) / 64;
    payload_size = size - sizeof(*image);
    pixels = pMalloc(payload_size);
    memcpy(pixels, cursor, payload_size);
    sceGsSetDefLoadImage(env, address, blocks, psm, 0, 0, width, height);
    FlushCache(0);
    SetDraw(0);
    sceGsExecLoadImage(env, pixels);
    WaitLoadImage();
    SetDraw(1);
    free(pixels);
    {
        u64 psm_high = (u64)psm << 48;
        short tw = TexturePower(adjusted_width);
        u64 block_field = blocks;
        short th = TexturePower(adjusted_height);
        u64 address_and_color = address | (1ULL << 34);
        u64 width_format = ((u64)tw << 26) | (psm_high >> 28);
        u64 height_stride = (block_field << 14) | ((u64)th << 30);
        return (address_and_color | width_format) | height_stride;
    }
}
