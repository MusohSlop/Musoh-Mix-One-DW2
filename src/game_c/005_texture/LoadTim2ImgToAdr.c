/* Native TIM2 image transfer, using the exact LoadTim2Img header and descriptor types. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#endif
#include "005_texture.h"

enum Tim2ImageType {
    TIM2_RGB16 = 1,
    TIM2_RGB24,
    TIM2_RGB32,
    TIM2_INDEXED4,
    TIM2_INDEXED8
};

enum GsPixelMode {
    GS_PSMCT32 = 0,
    GS_PSMCT24 = 1,
    GS_PSMCT16 = 2,
    GS_PSMT8 = 19,
    GS_PSMT4 = 20
};

typedef struct sceGsLoadImage sceGsLoadImage;
typedef unsigned char u8;
typedef struct {unsigned int total,clut_size,image_size;unsigned short header_size,colors;u8 type,mipmaps,clut_type,image_type;unsigned short width,height;} Tim2Image;
extern sceGsLoadImage LoadImageEnv;
extern void FlushCache(int),SetDraw(int),WaitLoadImage(void);
extern int sceGsSetDefLoadImage(sceGsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(sceGsLoadImage *, u128 *);
extern void get_buff_w(int,unsigned short*,unsigned short*);
u64 LoadTim2ImgToAdr(void *pixels,Tim2Image *image,u64 address)
{
 sceGsLoadImage *env = &LoadImageEnv;
 unsigned short adjusted_width, adjusted_height;
 short psm = GS_PSMCT32;
 short width=image->width,height=image->height;
 switch (image->image_type) {
 case TIM2_RGB16: psm = GS_PSMCT16; break;
 case TIM2_RGB24: psm = GS_PSMCT24; break;
 case TIM2_RGB32: psm = GS_PSMCT32; break;
 case TIM2_INDEXED4: psm = GS_PSMT4; break;
 case TIM2_INDEXED8: psm = GS_PSMT8; break;
 }
 adjusted_width=width;
 adjusted_height=height;
 get_buff_w(psm,&adjusted_width,&adjusted_height);
 address>>=6;
 {
  unsigned short blocks = (adjusted_width + 63) / 64;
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
  r_image_load(env, (u128 *)pixels);
#else
  sceGsExecLoadImage(env, (u128 *)pixels);
#endif
  WaitLoadImage();
  SetDraw(1);
  {
   u64 psm_high = (u64)psm << 48;
   short tw, th;
   int power, value;
   /* The width bound doubles as the height loop's running size: one pseudo spans both exponent
      loops, so global-alloc gives it t0 as in the original. */
   int size = (short)adjusted_width;
   power = 0; value = 1;
   while (power < 10 && value < size) {
    /* FAKEMATCH: identical arms. The loop-weighted sign test adds two refs to the u64 address
       before flow, so it outranks psm for s0; jump2 merges the arms and deletes the test. */
    if ((long long)address < 0) power++; else power++;
    value <<= 1;
   }
   tw = power;
   {
    u64 block_field = (unsigned short)blocks;
    short limit = adjusted_height;
    power = 0;
    size = 1;
    while (power < 10 && size < limit) {
     /* FAKEMATCH: identical arms, as in the width loop. */
     if ((long long)address < 0) power++; else power++;
     size <<= 1;
    }
    th = power;
    {
     u64 base = address | (1ULL << 34);
     u64 width_format = ((u64)tw << 26) | (psm_high >> 28);
     u64 height_stride = (block_field << 14) | ((u64)th << 30);
     return (base | width_format) | height_stride;
    }
   }
  }
 }
}
