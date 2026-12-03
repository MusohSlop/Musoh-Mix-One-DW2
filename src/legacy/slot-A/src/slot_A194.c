typedef unsigned long long u64;
typedef struct{int sector,count;}File;typedef struct{int word[5];}Header;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*sec_read(int,int),*memcpy(void*,const void*,__SIZE_TYPE__);extern void free(void*);
#else
extern void*sec_read(int,int),*memcpy(void*,const void*,unsigned);extern void free(void*);
#endif
extern u64 load_tim(void*,int,int,int,int,int),load_tim_to_adr(void*,u64,int,int),load_color_to_adr(void*,u64,u64,u64*);
extern u64*gulTexData;extern u64 gFreeTexBuff;
u64 init_model_texture2(File*file,int slot,int*clut,int kind){char*base=sec_read(file->sector,file->count);char*src=base+20,*out=base+18432;unsigned short*height=(unsigned short*)(out+18);u64 result;switch(kind&127){case 0:out=base;height=(unsigned short*)(base+18);break;case 1:memcpy(src+18432,src,6144);*(Header*)out=*(Header*)base;*height=24;*(int*)(out+8)=12300;break;case 2:memcpy(src+18432,src,6144);memcpy(src+24576,src+12288,6144);*(Header*)out=*(Header*)base;*height=24;*(int*)(out+8)=12300;break;case 3:memcpy(src+18432,src,6144);memcpy(src+24576,src+6144,6144);*(Header*)out=*(Header*)base;*height=24;*(int*)(out+8)=12300;break;case 4:memcpy(src+18432,src+6144,6144);memcpy(src+24576,src+12288,6144);*(Header*)out=*(Header*)base;*height=24;*(int*)(out+8)=12300;break;default:out=base;height=(unsigned short*)(base+18);break;}if(kind&128){result=load_tim_to_adr(out,gulTexData[slot*4],*clut,1);result=load_color_to_adr(out,gFreeTexBuff,result,&gFreeTexBuff);}else{result=load_tim(out,0,0,slot,*clut,0);*clut+=*height;}free(base);return result;}
