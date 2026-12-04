typedef unsigned char u8;
extern u8 g_displayList[];
extern void __builtin_vec_delete(void *),__builtin_delete(void *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void _$_Q28CTexture7SRegEnv(void*self,int flags){void **p=(void**)self;if(p[12])__builtin_vec_delete(p[12]);if(p[13])__builtin_vec_delete(p[13]);p[12]=0;p[13]=0;if(flags&1)__builtin_delete(self);}
#else
void _$_Q28CTexture7SRegEnv(void*self,int flags){void **p=(void**)self;if(p[24])__builtin_vec_delete(p[24]);if(p[25])__builtin_vec_delete(p[25]);p[24]=0;p[25]=0;if(flags&1)__builtin_delete(self);}
#endif
