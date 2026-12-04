typedef float Matrix[4][4] __attribute__((aligned(16)));
struct Model {char pad[128];Matrix matrix;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
/* PC (64-bit): a locus entry keeps 720 bytes; its owner pointer sits at 712 (the 32-bit word at 696 is left
   unused): the colours at 700-708 and the mode at 708 keep their places (MakeLocusPacket.cpp reads to 708) */
struct Owner {char pad[0x130];struct Model *models[4];int current;};
struct Entry {Matrix trail[10];char pad[56];int dw2_owner32;char tail[12];struct Owner *owner;};
struct Locus {char pad[112];int count[6];char pad2[8];struct Entry entries[6];};
#else
struct Owner {char pad[264];struct Model *models[4];int current;};
struct Entry {Matrix trail[10];char pad[56];struct Owner *owner;char tail[20];};
struct Locus {char pad[96];int count[6];char pad2[8];struct Entry entries[6];};
#endif
extern float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern void sceVu0CopyMatrix(void*,const void*);
void ResetLocus__6CLocusi(struct Locus *s,int index){Matrix matrix;int i;if(index<6){struct Entry *e=&s->entries[index];if(e->owner){sceVu0CopyMatrix(matrix,__opRA3_A3_f__7CMatrix(&e->owner->models[e->owner->current]->matrix));for(i=0;i<10;i++)sceVu0CopyMatrix(e->trail[i],matrix);s->count[index]=0;}}}
