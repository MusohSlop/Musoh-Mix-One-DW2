typedef struct{float m[48];}Matrix;
typedef struct{char pad[4];unsigned short parent;}Node;
typedef struct{char pad[128];Node*node;char end[12];}ModelMatrix;
typedef struct{char pad[12];unsigned char independent;char pad2[3];int count;}Header;
typedef struct{Header*header;void*prims;ModelMatrix*matrices;int Count(){return header->count;}ModelMatrix*GetMatrix(int i){return matrices+i;}}Model;
class Base{public:char pad[92];virtual ~Base();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void SetFrame(void*);};
class Obj:public Base{public:char pad2[168];Matrix*matrix[3];Model*model;int current;};
extern "C" {
extern int _10CModelData$ROOT_OBJ_ID;
extern void __aml__7CMatrixRC7CMatrix(void*,void*);
void SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader(Obj*s,void*frame){Matrix*m;int i;s->SetFrame(frame);if(!s->model->header->independent){m=s->matrix[s->current];for(i=0;i<s->model->Count();i++){unsigned short parent=s->model->GetMatrix(i)->node->parent;if(parent!=_10CModelData$ROOT_OBJ_ID)__aml__7CMatrixRC7CMatrix(&m[i],&m[parent]);}}}

}
