typedef unsigned int u32;
extern void sceVu0MulMatrix(void*,const void*,const void*),Unit__7CMatrix(void*);
u32*AddChunk__7CCameraPUi(void*s,u32*p){sceVu0MulMatrix(p,(char*)s+96,(char*)s+32);p+=16;__builtin_memcpy(p,(char*)s+160,64);return p+16;}
void GetClipScreenMatrix__FR7CMatrixfffff(float*m,float sx,float sy,float x,float y,float depth){Unit__7CMatrix(m);m[0]=sx*0.5f;m[5]=sy*0.5f;m[10]=-depth;m[14]=depth;m[12]=x;m[13]=y;}
