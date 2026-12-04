typedef struct{float m[48];}Matrix;
typedef struct{char pad[4];unsigned short parent;}Node;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
typedef struct{char pad[128];Node*node;void*end[3];}ModelMatrix;
#else
typedef struct{char pad[128];Node*node;char end[12];}ModelMatrix;
#endif
typedef struct{char pad[12];unsigned char independent;char pad2[3];int count;}Header;
typedef struct{Header*header;void*prims;ModelMatrix*matrices;int Count(){return header->count;}ModelMatrix*GetMatrix(int i){return matrices+i;}}Model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
class Base{public:char dw2_a0[0] __attribute__((aligned(16)));char pad[92];virtual ~Base();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void SetFrame(void*);};
class Obj:public Base{public:char pad2[192];Matrix*matrix[3];Model*model;int current;};
#else
class Base{public:char pad[92];virtual ~Base();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void SetFrame(void*);};
class Obj:public Base{public:char pad2[168];Matrix*matrix[3];Model*model;int current;};
#endif
extern "C" {
extern int _10CModelData$ROOT_OBJ_ID;
extern void __aml__7CMatrixRC7CMatrix(void*,void*);
void SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader(Obj*s,void*frame){Matrix*m;int i;s->SetFrame(frame);if(!s->model->header->independent){m=s->matrix[s->current];for(i=0;i<s->model->Count();i++){unsigned short parent=s->model->GetMatrix(i)->node->parent;if(parent!=_10CModelData$ROOT_OBJ_ID)__aml__7CMatrixRC7CMatrix(&m[i],&m[parent]);}}}

}
