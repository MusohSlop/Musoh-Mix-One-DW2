extern "C" float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern "C" void sceVu0CopyMatrix(void*,const void*);
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(const Matrix &other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CLocus's entries keep 720 bytes; the owner pointer sits at 712 (the 32-bit word at 696 is left
   unused), the colours (700-708) and the mode (708) keep their places, as MakeLocusPacket.cpp reads them; the
   counts follow CBaseObj (112 bytes on x86-64): 0x70, the entries 0x90 */
struct Entry {Matrix trail[10];char pad[48];int active;int unknown;int dw2_owner32;char tail[12];void *owner;};
struct Locus {char pad[144];Entry entries[6];};
#else
struct Entry {Matrix trail[10];char pad[48];int active;int unknown;void *owner;char tail[20];};
struct Locus {char pad[128];Entry entries[6];};
#endif
struct Color {unsigned char rgba[4];};
static const Color startColor={{255,255,255,64}},endColor={{255,255,255,0}};
extern "C" void SetLocusColor__6CLocusiPUcT2(Locus*,int,unsigned char*,unsigned char*),g_GetZeroMatrix__FG7CMatrix(Matrix);
extern "C" void DeleteLocus__6CLocusi(Locus *s,int index){Entry *e=&s->entries[index];Color start=startColor,end=endColor;SetLocusColor__6CLocusiPUcT2(s,index,start.rgba,end.rgba);e->owner=0;for(int i=0;i<10;i++)g_GetZeroMatrix__FG7CMatrix(e->trail[i]);e->active=0;}
