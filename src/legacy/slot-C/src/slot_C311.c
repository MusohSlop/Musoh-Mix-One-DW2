#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
typedef unsigned long long u64;
typedef unsigned char u8;
typedef struct {unsigned int total,clut_size,image_size;unsigned short header_size,colors;u8 type,mipmaps,clut_type,image_type;unsigned short width,height;} Image114;
typedef struct {u64 address;int width,height;char rest[16];} Texture114;
extern Texture114 *gulTexData;
extern char LoadImageEnv[];
extern void sceGsSetDefLoadImage(void*,short,short,short,short,short,short,short),FlushCache(int),SetDraw(int),sceGsExecLoadImage(void*,void*),WaitLoadImage(void);
static __inline__ short TexturePower(short size){int power=0,value=1;while(power<10&&value<size){power++;value<<=1;}return power;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void dw2_texture_load(int,int,int,int,int,int,int,const void*);   /* port/src/texstore.c (include/dw2_texload.h) */
#endif
u64 LoadTim2Img(void *pixels,Image114 *image,unsigned short x,unsigned short y,int texture,int format)
{
 void *env=LoadImageEnv;
 unsigned short blocks=(gulTexData[texture].width+63)/64;
 short psm=0;
 short width=image->width,height=image->height;
 switch(image->image_type){case 1:psm=2;break;case 2:psm=1;break;case 3:psm=0;break;case 4:psm=20;break;case 5:psm=19;break;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 r_image_load_init(env,gulTexData[texture].address>>6,blocks,psm,x,y,width,height);
#else
 sceGsSetDefLoadImage(env,gulTexData[texture].address>>6,blocks,psm,x,y,width,height);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 dw2_texture_load((int)(gulTexData[texture].address>>6),blocks,psm,x,y,width,height,pixels);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 FlushCache(0);SetDraw(0);r_image_load(env,pixels);WaitLoadImage();SetDraw(1);
#else
 FlushCache(0);SetDraw(0);sceGsExecLoadImage(env,pixels);WaitLoadImage();SetDraw(1);
#endif
 {short tw=TexturePower(gulTexData[texture].width);short th=TexturePower(gulTexData[texture].height);
 return (gulTexData[texture].address>>6)|((u64)blocks<<14)|((u64)psm<<20)|((u64)tw<<26)|((u64)th<<30)|((u64)1<<34);}
}
