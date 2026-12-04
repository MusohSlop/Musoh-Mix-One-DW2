extern void __builtin_delete(void*);
extern char _vt$8CBaseObj[],_vt$12CFixModelObj[];
void _$_13CLightManager(void*s,int flags){if(flags&1)__builtin_delete(s);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void _$_8CBaseObj(void*s,int flags){*(void**)((char*)s+96)=_vt$8CBaseObj;if(flags&1)__builtin_delete(s);}
void _$_12CFixModelObj(void*s,int flags){*(void**)((char*)s+80)=_vt$12CFixModelObj;if(flags&1)__builtin_delete(s);}
#else
void _$_8CBaseObj(void*s,int flags){*(void**)((char*)s+92)=_vt$8CBaseObj;if(flags&1)__builtin_delete(s);}
void _$_12CFixModelObj(void*s,int flags){*(void**)((char*)s+76)=_vt$12CFixModelObj;if(flags&1)__builtin_delete(s);}
#endif
extern int Open__Q22FU5CFilePCc(void*,const char*);
int OpenB__Q22FU5CFilePCc(void*s,const char*f){return Open__Q22FU5CFilePCc(s,f);}
extern unsigned GetFileSize__Q22FU5CFile(void*);
unsigned GetSectorSize__Q22FU5CFile(void*s){return (GetFileSize__Q22FU5CFile(s)+2047)>>11;}
extern int sceCdSync(int);
int IsExecuting__Q22FU5CFile(void*s){return sceCdSync(1)==1;}
extern int Open__2FUPCci(const char*,int);
int OpenW__2FUPCc(const char*f){return Open__2FUPCci(f,0x602);}
extern int sceWrite(int,const void*,int);
int Write__2FUiPCvi(int fd,const void*b,int size){return sceWrite(fd,b,size)==size;}
