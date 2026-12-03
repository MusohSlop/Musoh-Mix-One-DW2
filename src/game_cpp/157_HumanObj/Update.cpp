#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C"{void SetPrevMatrix__13CBaseModelObj(void*),UpdateEnvelope__14CLightModelObj(void*),sceVu0MulMatrix(float [4][4],float [4][4],float [4][4]);void*memcpy(void*,const void*,__SIZE_TYPE__);}
#else
extern "C"{void SetPrevMatrix__13CBaseModelObj(void*),UpdateEnvelope__14CLightModelObj(void*),sceVu0MulMatrix(float [4][4],float [4][4],float [4][4]);void*memcpy(void*,const void*,unsigned);}
#endif
struct Matrix{float rows[4][4];};struct Triple{Matrix a,b,c;};struct MotionHeader{char pad[32];void*frames[0];};struct MotionData{MotionHeader*header;};struct MotionInfo{MotionData*data;int first,last,current;void*Frame(){return data->header->frames[current];}void Advance(){current++;if(current>last)current=first;}};struct Node{char pad[6];unsigned short base;};struct ModelMatrix{Matrix a,b;Node*node;char pad[12];};struct Header{char pad[16];int count;};struct Model{Header*header;void*prims;ModelMatrix*matrices;int Count(){return header->count;}ModelMatrix*GetMatrix(int i){return matrices+i;}};
struct VEntry{short adjust,pad;void(*fn)(void*,void*);};struct Horse{Matrix matrix;float pos[4],scale;short texture;unsigned char active,visible,flags;char pad0[3];VEntry*vtable;Matrix first[2];void*parent;int parentIndex;MotionInfo motion,prevMotion;Triple*matrices[2];void*envelopes;Model*model;int current,update;char pad1[32];MotionInfo root;Triple*GetMatrix(int i){return i+matrices[current];}};

extern "C" void __aml__7CMatrixRC7CMatrix(void*,const void*),Update__14CLightModelObj(void*);
struct Human:Horse{char weapon0[320],weapon1[320];Horse*attached;Horse*links[4];int count;};
static inline void Update(Horse*s){((void(*)(void*))s->vtable[2].fn)((char*)s+s->vtable[2].adjust);}

static inline Matrix *MatrixAt(Triple *buffer, unsigned index, unsigned which)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __UINTPTR_TYPE__ address = index * sizeof(Triple) + reinterpret_cast<__UINTPTR_TYPE__>(buffer);
#else
    unsigned address = index * sizeof(Triple) + reinterpret_cast<unsigned>(buffer);
#endif
    address += which * sizeof(Matrix);
    return reinterpret_cast<Matrix *>(address);
}
extern "C" void Update__9CHumanObj(Human*s){
 if(!s->update)return;
 if(s->attached)Update(s->attached);
 s->current^=1;SetPrevMatrix__13CBaseModelObj(s);
 if(s->root.data){void*frame=s->root.Frame();s->vtable[10].fn((char*)s+s->vtable[10].adjust,frame);}
 void*frame=s->motion.Frame();s->vtable[9].fn((char*)s+s->vtable[9].adjust,frame);
 Matrix*world=&s->first[s->current];memcpy(world,&s->matrix,48);memcpy((char*)world+48,s->pos,16);
 if(s->parent){Horse*p=(Horse*)s->parent;__aml__7CMatrixRC7CMatrix(world,&p->GetMatrix(s->parentIndex)->c);}
 for (int i = 0; i < s->model->Count(); i++) {
    sceVu0MulMatrix(MatrixAt(s->matrices[s->current], i, 2)->rows, world->rows, MatrixAt(s->matrices[s->current], i, 0)->rows);
    ModelMatrix *node = s->model->GetMatrix(i);
    if (node->node->base != 0xffff) {
        sceVu0MulMatrix(MatrixAt(s->matrices[s->current], i, 1)->rows,
                        s->GetMatrix(node->node->base)->a.rows, node->b.rows);
    }
 }
 s->motion.current++;if(s->motion.current>s->motion.last)s->motion.current=s->motion.first;if(s->root.data){s->root.current++;if(s->root.current>s->root.last)s->root.current=s->root.first;}
 UpdateEnvelope__14CLightModelObj(s);Update__14CLightModelObj(s->weapon0);Update__14CLightModelObj(s->weapon1);
 for(int i=0;i<s->count;i++)Update(s->links[i]);
}
