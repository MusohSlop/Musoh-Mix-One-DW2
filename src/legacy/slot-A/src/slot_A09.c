typedef signed int s32;
typedef unsigned char u8;
void UpdateDust__9CEffect3D(void *self) {s32 i,j;for(i=0;i<20;++i){u8 *p=(u8 *)self+(i*960+0x7d90);for(j=19;j>=0;--j,p+=48){if(p[40]){--p[40];*(float *)(p+4)+=.5f**(float *)(p+20);}}}}
