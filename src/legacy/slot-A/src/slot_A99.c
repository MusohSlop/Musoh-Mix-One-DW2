typedef unsigned long long u64;
typedef unsigned char u8;
typedef struct {unsigned int magic;u8 version,format;unsigned short count;} Tim;
typedef struct {unsigned int total,clut_size,image_size;unsigned short header_size,colors;u8 type,mipmaps,clut_type,image_type;unsigned short width,height;} Image;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern u64 LoadTim2ImgToAdr(void*,Image*,u64);   /* as defined (three arguments) */
#define LoadTim2ImgToAdr(p,h,a,f) (LoadTim2ImgToAdr)(p,h,a)
extern u64 LoadTim2Clt(void*,Image*,int,int,int);
#else
extern u64 LoadTim2ImgToAdr(void*,Image*,int,int),LoadTim2Clt(void*,Image*,int,int,int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
u64 load_tim2_to_adr(Tim*tim,u64 image_address64,int clut_address){int image_address=(int)image_address64;   /* PC: as load_tim_to_adr */
#else
u64 load_tim2_to_adr(Tim*tim,int image_address,int clut_address){
#endif
u64 result=0,image=0,clut=0;u8*p=(u8*)tim+128;int i;if(tim->format==0)p=(u8*)tim+16;for(i=0;i<tim->count;i++){Image*h=(Image*)p;p+=h->header_size&0xfff0;if(h->mipmaps)image=LoadTim2ImgToAdr(p,h,image_address,tim->format);p+=(h->image_size>>4)<<4;if(h->clut_type&31)clut=LoadTim2Clt(p,h,clut_address,tim->format,0);if(i==0)result=(image&0x1fffffffffULL)|(clut&0xffffffe000000000ULL);p+=(h->clut_size>>4)<<4;}return result;}
