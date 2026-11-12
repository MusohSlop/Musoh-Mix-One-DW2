typedef unsigned char u8;
extern "C" void Unit__7CMatrix(void*),ClearLocus__6CLocus(void*);
extern "C" unsigned _vt$8CBaseObj[],_vt$6CLocus[];
inline void *operator new(unsigned int,void*p){return p;}
inline void *operator new[](unsigned int,void*p){return p;}
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(){Unit__7CMatrix(this);}};
struct Vector {float data[4];Vector(float x,float y,float z){data[0]=x;data[1]=y;data[2]=z;data[3]=1;}};
struct Entry {Matrix trail[10];char fields[80];};
struct Locus {Matrix transform;Vector pos;float scale;short id;u8 active,visible,flag,padding[3];void*vtable;int count[6];char pad[8];Entry entries[6];Matrix basis;};
extern "C" Locus*__6CLocusi(Locus*s,int id){s->vtable=_vt$8CBaseObj;new(&s->transform)Matrix;new(&s->pos)Vector(0,0,0);s->scale=1;s->id=id;s->active=1;s->visible=1;s->flag=0;s->vtable=_vt$6CLocus;new(s->entries)Entry[6];new(&s->basis)Matrix;ClearLocus__6CLocus(s);return s;}
