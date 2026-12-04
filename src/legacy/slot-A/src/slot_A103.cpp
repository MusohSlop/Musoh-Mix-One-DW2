extern "C" float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,const void*);
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(){Unit__7CMatrix(this);}Matrix(const Matrix &other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));}Matrix& operator=(const Matrix& other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));return *this;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CLocus's entries keep 720 bytes; the owner pointer sits at 712 (the 32-bit word at 696 is left
   unused), the colours (700-708) and the mode (708) keep their places, as MakeLocusPacket.cpp reads them; the
   counts follow CBaseObj (112 bytes on x86-64): 0x70, the entries 0x90 */
struct Owner {char pad[0x130];char *models[4];int index;};
struct Entry {Matrix trail[10];char pad[48];int active;int unknown;int dw2_owner32;char tail[12];Owner *owner;};
struct Locus {char pad[112];int count[6];char pad2[8];Entry entries[6];};
#else
struct Owner {char pad[264];char *models[4];int index;};
struct Entry {Matrix trail[10];char pad[48];int active;int unknown;Owner *owner;char tail[20];};
struct Locus {char pad[96];int count[6];char pad2[8];Entry entries[6];};
#endif
extern "C" void UpdateLocus__6CLocus(Locus*s){Matrix current;Entry*e=s->entries;for(int i=0;i<6;i++,e++){if(e->active){Owner *owner=e->owner;char *model=owner->models[owner->index];current=*(Matrix*)(model+128);for(int j=9;j>0;j--)sceVu0CopyMatrix(e->trail[j].data,e->trail[j-1].data);sceVu0CopyMatrix(e->trail[0].data,current.data);s->count[i]++;}}}
