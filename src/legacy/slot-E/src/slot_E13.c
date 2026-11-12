typedef unsigned char u8;
typedef struct { long long a,b; } Vector16;
typedef struct { Vector16 direction;int kind;int reserved[3]; } Restriction;
extern void *__opRA3_f__7CVector(const void *);
extern void sceVu0CopyVector(void *,const void *);
extern u8 *_pgsDBuff;
void RestrictInLine__14CEulerClothObjiRC7CVector(void *self,int index,const void *direction) {
    Vector16 copy;
    Restriction *r;
    self=(u8 *)self+0xc0dc;
    r=&(*(Restriction **)self)[index];
    sceVu0CopyVector(&copy,__opRA3_f__7CVector(direction));
    r->direction=copy;
    r->kind=1;
}
void RestrictInPlane__14CEulerClothObjiRC7CVector(void *self,int index,const void *direction) {
    Vector16 copy;
    Restriction *r;
    self=(u8 *)self+0xc0dc;
    r=&(*(Restriction **)self)[index];
    sceVu0CopyVector(&copy,__opRA3_f__7CVector(direction));
    r->direction=copy;
    r->kind=2;
}
void g_SetBGColor__FUcUcUc(u8 r,u8 g,u8 b) {
    unsigned long long rgbaq=(unsigned long long)r | ((unsigned long long)g<<8) | ((unsigned long long)b<<16) | ((unsigned long long)255<<24) | ((unsigned long long)0x3f800000<<32);
    *(unsigned long long *)(_pgsDBuff+0x100)=rgbaq;
    *(unsigned long long *)(_pgsDBuff+0x1f0)=rgbaq;
}
