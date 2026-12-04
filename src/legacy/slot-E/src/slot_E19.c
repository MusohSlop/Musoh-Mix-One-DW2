typedef unsigned char u8;
extern unsigned int _vt$23CEulerGlobalInteraction[6];
extern void *__opRA3_f__7CVector(const void *);
extern void sceVu0CopyVector(void *,const void *);
void *__23CEulerGlobalInteractionRC7CVectorffG7CVector(void *self,const void *force,float friction,float damping,const void *velocity) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
    void *first=(u8 *)self+32;
    void *second=(u8 *)self+48;
    *(void **)self=_vt$23CEulerGlobalInteraction;
    *(float *)((u8 *)self+8)=friction-damping;
    *(float *)((u8 *)self+12)=damping;
#else
    void *first=(u8 *)self+16;
    void *second=(u8 *)self+32;
    *(void **)self=_vt$23CEulerGlobalInteraction;
    *(float *)((u8 *)self+4)=friction-damping;
    *(float *)((u8 *)self+8)=damping;
#endif
    sceVu0CopyVector(first,__opRA3_f__7CVector(velocity));
    sceVu0CopyVector(second,__opRA3_f__7CVector(force));
    return self;
}
