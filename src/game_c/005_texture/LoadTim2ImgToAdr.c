/* Native TIM2 image transfer, using the exact LoadTim2Img header and descriptor types. */
typedef unsigned long long u64;
typedef unsigned char u8;
typedef struct {unsigned int total,clut_size,image_size;unsigned short header_size,colors;u8 type,mipmaps,clut_type,image_type;unsigned short width,height;} Tim2Image;
extern char LoadImageEnv[];
extern void FlushCache(int),SetDraw(int),WaitLoadImage(void);
extern int sceGsSetDefLoadImage(void*,short,short,short,short,short,short,short),sceGsExecLoadImage(void*,void*);
extern void get_buff_w(int,unsigned short*,unsigned short*);
static __inline__ short TexturePower(short size){int power=0,value=1;while(power<10&&value<size){power++;value<<=1;}return power;}
u64 LoadTim2ImgToAdr(void *pixels,Tim2Image *image,u64 address)
{
 void *env=LoadImageEnv;
 unsigned short adjusted_width, adjusted_height;
 short psm=0;
 short width=image->width,height=image->height;
 switch(image->image_type){case 1:psm=2;break;case 2:psm=1;break;case 3:psm=0;break;case 4:psm=20;break;case 5:psm=19;break;}
 adjusted_width=width;
 adjusted_height=height;
 get_buff_w(psm,&adjusted_width,&adjusted_height);
 address>>=6;
 {
  unsigned int blocks = (adjusted_width + 63) / 64;
  sceGsSetDefLoadImage(env, address, blocks, psm, 0, 0, width, height);
  FlushCache(0);
  SetDraw(0);
  sceGsExecLoadImage(env, pixels);
  WaitLoadImage();
  SetDraw(1);
  {
   u64 psm_bits = (u64)(unsigned short)psm << 20;
   short tw = TexturePower(adjusted_width);
   u64 block_field = (unsigned short)blocks;
   short th = TexturePower(adjusted_height);
   u64 base = address | (1ULL << 34);
   u64 width_format = ((u64)tw << 26) | psm_bits;
   u64 height_stride = (block_field << 14) | ((u64)th << 30);
   return (base | width_format) | height_stride;
  }
 }
}
