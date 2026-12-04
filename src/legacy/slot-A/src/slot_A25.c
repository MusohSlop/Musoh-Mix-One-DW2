typedef unsigned char u8;
extern void Unit__7CMatrix(void *);
extern void ClearFrameBuffEffect__9CEffect2D(void *);
extern void sceVu0CopyVector(void *,void *);
extern u8 _vt$8CBaseObj[],_vt$9CEffect2D[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
void *__9CEffect2Di(void*self,int id){u8*p=(u8*)self;float*v=(float*)(p+64);*(void**)(p+96)=_vt$8CBaseObj;Unit__7CMatrix(self);v[0]=0;v[1]=0;v[2]=0;v[3]=1;*(short*)(p+84)=id;p[88]=0;*(float*)(p+80)=1;p[86]=1;p[87]=1;*(void**)(p+96)=_vt$9CEffect2D;ClearFrameBuffEffect__9CEffect2D(self);return self;}
#else
void *__9CEffect2Di(void*self,int id){u8*p=(u8*)self;float*v=(float*)(p+64);*(void**)(p+92)=_vt$8CBaseObj;Unit__7CMatrix(self);v[0]=0;v[1]=0;v[2]=0;v[3]=1;*(short*)(p+84)=id;p[88]=0;*(float*)(p+80)=1;p[86]=1;p[87]=1;*(void**)(p+92)=_vt$9CEffect2D;ClearFrameBuffEffect__9CEffect2D(self);return self;}
#endif
