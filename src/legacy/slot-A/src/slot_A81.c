typedef unsigned int u32;typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern u64 LoadClut0(void*,u32,int,int),LoadPixelToAdr(void*,u32,u64);   /* as defined */
#else
extern u64 LoadClut0(void*,u32,int,int),LoadPixelToAdr(void*,u32,int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
u64 load_tim_to_adr(u32*data,u64 address64,int clut,int skip){int address=(int)address64;   /* PC: the callers pass the address as the u64 it is in gulTexData; the EE read its low word */
#else
u64 load_tim_to_adr(u32*data,int address,int clut,int skip){
#endif
u32 type;u64 palette;data++;type=*data++;if(type&8){u32 length=*data;if(!skip)palette=LoadClut0(data,type,0,clut);else palette=0;data+=length/4;}else palette=0;{u64 image=LoadPixelToAdr(data,type,address);return (image&0x1fffffffffULL)|(palette&0xffffffe000000000ULL);}}
extern u64 LoadPixel(void*,u32,unsigned short,unsigned short,int);
u64 load_tim(u32*data,unsigned short x,unsigned short y,int flags,int clut,int skip){u32 type;u64 palette;data++;type=*data++;if(type&8){u32 length=*data;if(!skip)palette=LoadClut0(data,type,0,clut);else palette=0;data+=length/4;}else palette=0;{u64 image=LoadPixel(data,type,x,y,flags);return (image&0x1fffffffffULL)|(palette&0xffffffe000000000ULL);}}
