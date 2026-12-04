extern "C" float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern "C" void Unit__7CMatrix(void*),sceVu0CopyMatrix(void*,const void*);
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(){Unit__7CMatrix(this);}Matrix(const Matrix &other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));}Matrix& operator=(const Matrix& other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));return *this;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CLocus's entries keep 720 bytes; the owner pointer sits at 712 (the 32-bit word at 696 is left
   unused), the colours (700-708) and the mode (708) keep their places, as MakeLocusPacket.cpp reads them; the
   counts follow CBaseObj (112 bytes on x86-64): 0x70, the entries 0x90 */
struct Entry {Matrix trail[10];char pad[48];int active;int unknown;int dw2_owner32;char tail[12];char *owner;};
struct Locus {char pad[112];int count[6];char pad2[8];Entry entries[6];};
#else
struct Entry {Matrix trail[10];char pad[48];int active;int unknown;char *owner;char tail[20];};
struct Locus {char pad[96];int count[6];char pad2[8];Entry entries[6];};
#endif
struct Camera {char pad[160];Matrix matrix;};
extern Camera *camera;
extern "C" void GetViewClipMatrix__7CCameraR7CMatrix(Camera*,Matrix&);
extern "C" unsigned *MakeLocusPacket__6CLocusPUiP12tagLocasDataG7CMatrixT3i(Locus*,unsigned*,Entry*,Matrix,Matrix,int);
extern "C" unsigned *AddLocusPacket__6CLocusPUi(Locus*s,unsigned*p){Matrix view,world;GetViewClipMatrix__7CCameraR7CMatrix(camera,view);world=camera->matrix;for(int i=0;i<6;i++){Entry*e=&s->entries[i];if(e->active)p=MakeLocusPacket__6CLocusPUiP12tagLocasDataG7CMatrixT3i(s,p,e,view,world,s->count[i]);}return p;}
