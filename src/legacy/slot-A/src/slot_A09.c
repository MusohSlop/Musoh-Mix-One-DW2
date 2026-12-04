typedef signed int s32;
typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void UpdateDust__9CEffect3D(void *self) {s32 i,j;for(i=0;i<20;++i){u8 *p=(u8 *)self+(i*960+0x8020);for(j=19;j>=0;--j,p+=48){if(p[40]){--p[40];*(float *)(p+4)+=.5f**(float *)(p+20);}}}}
#else
void UpdateDust__9CEffect3D(void *self) {s32 i,j;for(i=0;i<20;++i){u8 *p=(u8 *)self+(i*960+0x7d90);for(j=19;j>=0;--j,p+=48){if(p[40]){--p[40];*(float *)(p+4)+=.5f**(float *)(p+20);}}}}
#endif
