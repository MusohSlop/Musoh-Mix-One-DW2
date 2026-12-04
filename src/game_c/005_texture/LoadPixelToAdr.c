/* texture.c: upload a TIM image to a supplied GS address and return TEX0. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#endif
#include "005_texture.h"

typedef struct sceGsLoadImage sceGsLoadImage;

typedef struct {
    unsigned int size;
    unsigned short x, y;
    short width, height;
} TimImage;

extern void FlushCache(int), SetDraw(int), WaitLoadImage(void), free(void *);
extern void get_buff_w(int, unsigned short *, unsigned short *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *pMalloc(unsigned int), *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern void *pMalloc(unsigned int), *memcpy(void *, const void *, unsigned int);
#endif
extern int sceGsSetDefLoadImage(sceGsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(sceGsLoadImage *, u128 *);
extern sceGsLoadImage LoadImageEnv;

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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_image_load_init(env, address, blocks, psm, 0, 0, width, height);
#else
    sceGsSetDefLoadImage(env, address, blocks, psm, 0, 0, width, height);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_TEXTURE_LOAD(address, blocks, psm, 0, 0, width, height, pixels);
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
        short tw, th;
        int power, value;
        /* The width bound doubles as the height loop's running size: one pseudo spans both
           exponent loops, so global-alloc gives it t0 as in the original. */
        int extent = (short)adjusted_width;
        u64 block_field;
        short limit;
        power = 0;
        value = 1;
        while (power < 10 && value < extent) {
            /* FAKEMATCH: identical arms. The loop-weighted sign test adds address refs before
               flow; jump2 merges the arms and deletes the test. */
            if ((long long)address < 0) power++; else power++;
            value <<= 1;
        }
        tw = power;
        block_field = blocks;
        limit = adjusted_height;
        power = 0;
        extent = 1;
        /* FAKEMATCH: do/while(0) wrappers. Five loop levels weight the sign tests below so the
           u64 address reaches 21 refs and outranks width, cursor and psm for s2 as in the
           original. The notes sit at block edges, so they do not act as scheduling barriers. */
        do { do { do { do { do {
            while (power < 10 && extent < limit) {
                /* FAKEMATCH: identical arms, merged by jump2. */
                if ((long long)address < 0) power++; else power++;
                /* FAKEMATCH: identical arms, merged by jump2. */
                if ((long long)address < 0) extent <<= 1; else extent <<= 1;
            }
        } while (0); } while (0); } while (0); } while (0); } while (0);
        th = power;
        {
            u64 address_and_color = address | (1ULL << 34);
            u64 width_format = ((u64)tw << 26) | (psm_high >> 28);
            u64 height_stride = (block_field << 14) | ((u64)th << 30);
            return (address_and_color | width_format) | height_stride;
        }
    }
}
