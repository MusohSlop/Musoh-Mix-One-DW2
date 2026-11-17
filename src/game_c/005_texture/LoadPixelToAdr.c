typedef unsigned long long u64;
typedef struct {unsigned size;unsigned short x,y;short width,height;} TimImage;
extern void FlushCache(int),SetDraw(int),WaitLoadImage(void),free(void*),get_buff_w(int,unsigned short*,unsigned short*);
extern void *pMalloc(unsigned),*memcpy(void*,const void*,unsigned);
extern int sceGsSetDefLoadImage(void*,short,short,short,short,short,short,short),sceGsExecLoadImage(void*,void*);
extern char LoadImageEnv[];
static __inline__ short TexturePower(short size){int power=0,value=1;while(power<10&&value<size){power++;value<<=1;}return power;}
u64 LoadPixelToAdr(TimImage *image,int type,u64 address){
 void *env=LoadImageEnv,*pixels;
 unsigned short dimensions[2];unsigned short blocks;
 const unsigned char *cursor=(const unsigned char *)image;
 unsigned short psm;
 u64 format=type&7;
 unsigned size=*(const unsigned *)cursor;
 short width,height;
 cursor+=sizeof(image->size)+sizeof(image->x)+sizeof(image->y);
 height=((const short *)cursor)[1];
 width=((const short *)cursor)[0];
 cursor+=sizeof(width)+sizeof(height);
 switch(format){case 0:psm=20;width*=4;break;case 1:psm=19;width*=2;break;case 2:psm=2;break;default:psm=1;width=width*2/3;break;}
 dimensions[0]=width;dimensions[1]=height;
 get_buff_w(psm,dimensions,dimensions+1);
 address>>=6;blocks=(dimensions[0]+63)/64;
 size-=12;pixels=pMalloc(size);memcpy(pixels,cursor,size);
 sceGsSetDefLoadImage(env,address,blocks,psm,0,0,width,height);
 FlushCache(0);SetDraw(0);sceGsExecLoadImage(env,pixels);WaitLoadImage();SetDraw(1);free(pixels);
 {
  u64 psm_bits = (u64)psm << 20;
  short tw = TexturePower(dimensions[0]);
  u64 block_bits = (u64)blocks << 14;
  short th = TexturePower(dimensions[1]);
  return address | block_bits | psm_bits | ((u64)tw << 26) | ((u64)th << 30) | (1ULL << 34);
 }
}
