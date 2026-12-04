extern "C" float (*__opRA3_A3_f__7CMatrix(void*))[4];
extern "C" void sceVu0CopyMatrix(void*,const void*),sceVu0CopyVector(void*,const void*);
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(const Matrix&other){sceVu0CopyMatrix(data,__opRA3_A3_f__7CMatrix((void*)&other));}};
typedef float Vector[4] __attribute__((aligned(16)));
struct Color {unsigned char r,g,b,a;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CLocus's entries keep 720 bytes; the owner pointer sits at 712 (the 32-bit word at 696 is left
   unused), the colours (700-708) and the mode (708) keep their places, as MakeLocusPacket.cpp reads them; the
   counts follow CBaseObj (112 bytes on x86-64): 0x70, the entries 0x90 */
struct Entry {Matrix trail[10];Vector first,second,third;int active,unknown;int dw2_owner32;Color start,end;int mode;void *owner;};
struct Locus {char pad[112];int count[6];char pad2[8];Entry entries[6];};
#else
struct Entry {Matrix trail[10];Vector first,second,third;int active,unknown;void *owner;Color start,end;int mode;char tail[8];};
struct Locus {char pad[96];int count[6];char pad2[8];Entry entries[6];};
#endif
extern Vector locus_points[][3];
extern "C" void g_GetZeroMatrix__FG7CMatrix(Matrix);
extern "C" int CreateLocus__6CLocusiiP13CBaseModelObjii(Locus*s,int index,int type,void*owner,int value,int mode){if(index>=6||!owner)return 0;type-=31;Entry*e=&s->entries[index];e->owner=owner;e->start.r=e->start.g=e->start.b=e->end.r=e->end.g=e->end.b=255;e->end.a=0;for(int i=0;i<10;i++)g_GetZeroMatrix__FG7CMatrix(e->trail[i]);if(mode){sceVu0CopyVector(e->first,locus_points[type][0]);sceVu0CopyVector(e->second,locus_points[type][1]);sceVu0CopyVector(e->third,locus_points[type][2]);}else{float initial[3][4]={{0,8,0,1},{0,0,0,1},{0,0,0,1}};sceVu0CopyVector(e->first,initial[0]);sceVu0CopyVector(e->second,initial[1]);sceVu0CopyVector(e->third,initial[2]);}e->unknown=value;e->active=1;if(mode)e->mode=1;else e->mode=2;s->count[index]=0;return 1;}
