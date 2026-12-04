extern void FreeAll__H2ZUI80i4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*),DeleteAll__H2Z8CTexturei4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void Clear__15CTextureManager(void*s){*(short*)((char*)s+0x10030)=-1;*(short*)((char*)s+0x10032)=-1;FreeAll__H2ZUI80i4096__2CURQ22CUt9CPtrArray2ZX01iY11_v((char*)s+0x8018);DeleteAll__H2Z8CTexturei4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(s);}
#else
void Clear__15CTextureManager(void*s){*(short*)((char*)s+0x8018)=-1;*(short*)((char*)s+0x801a)=-1;FreeAll__H2ZUI80i4096__2CURQ22CUt9CPtrArray2ZX01iY11_v((char*)s+0x400c);DeleteAll__H2Z8CTexturei4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(s);}
#endif
