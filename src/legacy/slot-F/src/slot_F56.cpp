struct Vector {float x,y,z,w;Vector(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}};
typedef struct {char pad[16];Vector scale,rotation,translation;} Node;
typedef struct {float m[16];char pad[64];Node*node;} Matrix;
typedef struct{void*header;void*unused;Matrix*matrix;} Model;
typedef struct {float m[16];Model*model;} Obj;
extern "C" {
extern float g_fPI;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void*,int,__SIZE_TYPE__);
#else
extern void *memset(void*,int,unsigned int);
#endif
extern void RotateX__7CMatrixf(Matrix*,float),RotateY__7CMatrixf(Matrix*,float),RotateZ__7CMatrixf(Matrix*,float),Translate__7CMatrixRC7CVector(Matrix*,Vector*);
extern void* __opRA3_A3_f__7CMatrix(Matrix*);
extern void sceVu0CopyMatrix(void*,void*);
void SetDefaultMatrix__12CFixModelObj(Obj*self){Matrix*m=self->model->matrix;float x=m->node->scale.x,y=m->node->scale.y,z=m->node->scale.z;
 memset(m,0,64);m->m[0]=x;m->m[5]=y;m->m[10]=z;m->m[15]=1;
 RotateX__7CMatrixf(m,m->node->rotation.x);RotateY__7CMatrixf(m,m->node->rotation.y);RotateZ__7CMatrixf(m,m->node->rotation.z);
 Vector v(m->node->translation.x,m->node->translation.y,m->node->translation.z,0);
 Translate__7CMatrixRC7CVector(m,&v);RotateX__7CMatrixf(m,g_fPI);sceVu0CopyMatrix(self,__opRA3_A3_f__7CMatrix(m));}

}
