/* Original ELF names and observed constructor field offsets. */
typedef unsigned char u8;
extern u8 POSTBL_KANTO1_KANTO_POT[192];
extern unsigned int _vt$23CEulerSpringInteraction[6];
extern unsigned int _vt$28CEulerFixedNormalInteraction[6];
void *GetPotPosition__2SRv(void) { return POSTBL_KANTO1_KANTO_POT; }
void *__23CEulerSpringInteractionUiUifff(void *self, unsigned int a, unsigned int b, float length, float stiffness, float damping) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
    *(void **)self=_vt$23CEulerSpringInteraction;
    *(unsigned int *)((u8 *)self+8)=a;
    *(unsigned int *)((u8 *)self+12)=b;
    *(float *)((u8 *)self+16)=stiffness;
    *(float *)((u8 *)self+20)=damping;
    *(float *)((u8 *)self+24)=length;
#else
    *(void **)self=_vt$23CEulerSpringInteraction;
    *(unsigned int *)((u8 *)self+4)=a;
    *(unsigned int *)((u8 *)self+8)=b;
    *(float *)((u8 *)self+12)=stiffness;
    *(float *)((u8 *)self+16)=damping;
    *(float *)((u8 *)self+20)=length;
#endif
    return self;
}
void *__28CEulerFixedNormalInteractionUiUiUiUiff(void *self, unsigned int a, unsigned int b, unsigned int c, unsigned int d, float x, float y) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    *(void **)self=_vt$28CEulerFixedNormalInteraction;
    *(unsigned int *)((u8 *)self+8)=a;
    *(unsigned int *)((u8 *)self+12)=b;
    *(unsigned int *)((u8 *)self+16)=c;
    *(unsigned int *)((u8 *)self+20)=d;
    *(float *)((u8 *)self+24)=x;
    *(float *)((u8 *)self+28)=y;
#else
    *(void **)self=_vt$28CEulerFixedNormalInteraction;
    *(unsigned int *)((u8 *)self+4)=a;
    *(unsigned int *)((u8 *)self+8)=b;
    *(unsigned int *)((u8 *)self+12)=c;
    *(unsigned int *)((u8 *)self+16)=d;
    *(float *)((u8 *)self+20)=x;
    *(float *)((u8 *)self+24)=y;
#endif
    return self;
}
