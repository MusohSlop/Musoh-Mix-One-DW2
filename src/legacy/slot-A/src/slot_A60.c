typedef float Matrix[4][4] __attribute__((aligned(16)));
struct Model {char pad[128];Matrix matrix;};
struct Owner {char pad[264];struct Model *models[4];int current;};
struct Entry {Matrix trail[10];char pad[56];struct Owner *owner;char tail[20];};
struct Locus {char pad[96];int count[6];char pad2[8];struct Entry entries[6];};
extern float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern void sceVu0CopyMatrix(void*,const void*);
void ResetLocus__6CLocusi(struct Locus *s,int index){Matrix matrix;int i;if(index<6){struct Entry *e=&s->entries[index];if(e->owner){sceVu0CopyMatrix(matrix,__opRA3_A3_f__7CMatrix(&e->owner->models[e->owner->current]->matrix));for(i=0;i<10;i++)sceVu0CopyMatrix(e->trail[i],matrix);s->count[index]=0;}}}
