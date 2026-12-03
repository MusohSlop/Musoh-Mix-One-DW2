extern "C" float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern "C" void sceVu0CopyMatrix(void*,const void*),sceVu0CopyVector(void*,const void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void*,int,__SIZE_TYPE__);
#else
extern "C" void *memset(void*,int,unsigned int);
#endif
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(const Matrix &other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));}};
struct Vector {float data[4] __attribute__((aligned(16)));Vector(){memset(data,0,16);data[3]=1.0f;}};
struct Color {unsigned char r,g,b,a;};
struct CBaseModelObj;
struct Entry {Matrix trail[10];Vector first,second;char pad[16];int active,unknown;CBaseModelObj*owner;Color start,end;char tail[12];};
struct Locus {char pad[96];int count[6];char pad2[8];Entry entries[6];};
extern "C" void g_GetZeroMatrix__FG7CMatrix(Matrix),MakeBasisMatrix__6CLocus(Locus*);
extern "C" void ClearLocus__6CLocus(Locus *s){Vector initial;Entry *e=s->entries;for(int i=0;i<6;i++,e++){sceVu0CopyVector(e->first.data,initial.data);sceVu0CopyVector(e->second.data,initial.data);e->active=0;e->start.r=e->start.g=e->start.b=e->end.r=e->end.g=e->end.b=255;e->start.a=64;e->end.a=0;for(int j=0;j<10;j++)g_GetZeroMatrix__FG7CMatrix(e->trail[j]);s->count[i]=0;e->owner=0;}MakeBasisMatrix__6CLocus(s);}
