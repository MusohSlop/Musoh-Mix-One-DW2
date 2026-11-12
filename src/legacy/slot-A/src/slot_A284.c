typedef signed int s32;typedef unsigned char u8;
void ClearSmoke__9CEffect3D(void *self) {s32 i;u8 *p=(u8 *)self+0x2600;for(i=399;i>=0;--i,p+=48){p[0x28]=0;*(s32 *)(p+0x20)=0;}self=(u8 *)self+0x7100;for(i=39;i>=0;--i,self=(u8 *)self+80)*(s32 *)self=0;}
