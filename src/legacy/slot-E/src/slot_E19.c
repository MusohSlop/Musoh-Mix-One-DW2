typedef unsigned char u8;
extern unsigned int _vt$23CEulerGlobalInteraction[6];
extern void *__opRA3_f__7CVector(const void *);
extern void sceVu0CopyVector(void *,const void *);
void *__23CEulerGlobalInteractionRC7CVectorffG7CVector(void *self,const void *force,float friction,float damping,const void *velocity) {
    void *first=(u8 *)self+16;
    void *second=(u8 *)self+32;
    *(void **)self=_vt$23CEulerGlobalInteraction;
    *(float *)((u8 *)self+4)=friction-damping;
    *(float *)((u8 *)self+8)=damping;
    sceVu0CopyVector(first,__opRA3_f__7CVector(velocity));
    sceVu0CopyVector(second,__opRA3_f__7CVector(force));
    return self;
}
