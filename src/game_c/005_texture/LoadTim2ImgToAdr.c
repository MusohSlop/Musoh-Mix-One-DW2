/* Native TIM2 image transfer, using the exact LoadTim2Img header and descriptor types. */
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
static __inline__ short TexturePower(short size){int power=0,value=1;while(power<10&&value<size){power++;value<<=1;}return power;}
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
 /* FAKEMATCH: identical arms. The sign test adds an address ref before flow (and the store a
    height ref, so height outranks width for s2); jump2 merges the arms and deletes the test. */
 if ((long long)address < 0) adjusted_height=height; else adjusted_height=height;
 /* FAKEMATCH: identical arms. The test and the duplicated shift give the u64 address 9 refs, so
    global-alloc ranks it above psm (s0/s1 as in the original); jump2 merges the arms. */
 if ((long long)address < 0) address>>=6; else address>>=6;
 get_buff_w(psm,&adjusted_width,&adjusted_height);
 {
  unsigned short blocks = (adjusted_width + 63) / 64;
  sceGsSetDefLoadImage(env, address, blocks, psm, 0, 0, width, height);
  FlushCache(0);
  SetDraw(0);
  sceGsExecLoadImage(env, (u128 *)pixels);
  WaitLoadImage();
  SetDraw(1);
  {
   u64 psm_high = (u64)psm << 48;
   short tw = TexturePower(adjusted_width);
   u64 block_field = (unsigned short)blocks;
   short th = TexturePower(adjusted_height);
   u64 base = address | (1ULL << 34);
   u64 width_format = ((u64)tw << 26) | (psm_high >> 28);
   u64 height_stride = (block_field << 14) | ((u64)th << 30);
   return (base | width_format) | height_stride;
  }
 }
}
