typedef signed int s32;typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void ClearSmoke__9CEffect3D(void *self) {s32 i;u8 *p=(u8 *)self+0x2610;for(i=399;i>=0;--i,p+=48){p[0x28]=0;*(s32 *)(p+0x20)=0;}self=(u8 *)self+0x7110;for(i=39;i>=0;--i,self=(u8 *)self+96)*(void **)self=0;}
#else
void ClearSmoke__9CEffect3D(void *self) {s32 i;u8 *p=(u8 *)self+0x2600;for(i=399;i>=0;--i,p+=48){p[0x28]=0;*(s32 *)(p+0x20)=0;}self=(u8 *)self+0x7100;for(i=39;i>=0;--i,self=(u8 *)self+80)*(s32 *)self=0;}
#endif
