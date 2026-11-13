/* ModelObj.cpp: CBaseModelObj::SetBaseFrame. CBaseModelObj layout as in include/178_ModelObj.h
   (model 0x114, current 0x118, matrices[2] 0x108); skeleton nodes 0x90 bytes. */
extern "C" void *memset(void *, int, unsigned int);

struct CMatrix { float m[4][4]; };
struct SNodeData {
    char pad0[4];
    unsigned short parent;              /* 0x04 */
    char pad6[10];
    float scale[3];                     /* 0x10 */
    char pad1c[4];
    float rotate[3];                    /* 0x20 */
    char pad2c[4];
    float translate[3];                 /* 0x30 */
};
struct SSkeletonObj { CMatrix matrix; char pad40[0x40]; SNodeData *node; char pad84[0xc]; };
struct SModelHeaderB { char pad0[0xc]; unsigned char fixed; char pad0d[3]; int node_count; };
typedef unsigned int UI80 __attribute__((mode(TI)));
/* header and the raw model block share the first word (Create(UI80 *data, int) keeps the block there): the
   original's header load never moves above the float stores of the translate copy while self->model does,
   i.e. the header member is read through a union (alias set 0). */
struct CModelDataB {
    union { SModelHeaderB *header; UI80 *data; }; int pad4; SSkeletonObj *skeleton;
    int GetNodeCount() { return header->node_count; }
    SSkeletonObj *GetSkeleton(int i) { return &skeleton[i]; }
};
struct SMatrixSetB { CMatrix local, related, world; };
struct CBaseModelObjB {
    char pad0[0x108];
    SMatrixSetB *matrices[2];           /* 0x108 */
    void *base;                         /* 0x110 */
    CModelDataB *model;                 /* 0x114 */
    int current;                        /* 0x118 */
    CModelDataB *GetModel() { return model; }
};

extern int _10CModelData$ROOT_OBJ_ID;
extern "C" void RotateX__7CMatrixf(CMatrix *, float);
extern "C" void RotateY__7CMatrixf(CMatrix *, float);
extern "C" void RotateZ__7CMatrixf(CMatrix *, float);
extern "C" float (*__opRA3_A3_f__7CMatrix(CMatrix *))[4];
extern "C" void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
extern "C" void sceVu0CopyMatrix(float (*)[4], float (*)[4]);

extern "C" void SetBaseFrame__13CBaseModelObj(CBaseModelObjB *self)
{
    for (int i = 0; i < self->GetModel()->GetNodeCount(); i++) {
        SSkeletonObj *obj = self->GetModel()->GetSkeleton(i);
        SNodeData *node = obj->node;
        float sx = node->scale[0], sy = node->scale[1], sz = node->scale[2];
        memset(&obj->matrix, 0, sizeof(CMatrix));
        obj->matrix.m[0][0] = sx;
        obj->matrix.m[1][1] = sy;
        obj->matrix.m[2][2] = sz;
        obj->matrix.m[3][3] = 1.0f;
        RotateX__7CMatrixf(&obj->matrix, node->rotate[0]);
        RotateY__7CMatrixf(&obj->matrix, node->rotate[1]);
        RotateZ__7CMatrixf(&obj->matrix, node->rotate[2]);
        obj->matrix.m[3][0] = node->translate[0];
        obj->matrix.m[3][1] = node->translate[1];
        obj->matrix.m[3][2] = node->translate[2];
    }
    if (!self->model->header->fixed) {
        SMatrixSetB *set = self->matrices[self->current];
        for (int i = 0; i < self->GetModel()->GetNodeCount(); i++) {
            SSkeletonObj *obj = self->GetModel()->GetSkeleton(i);
            unsigned short parent = obj->node->parent;
            if (parent != _10CModelData$ROOT_OBJ_ID)
                sceVu0MulMatrix(set[i].local.m, set[parent].local.m, set[i].local.m);
            else
                sceVu0CopyMatrix(set[i].local.m, __opRA3_A3_f__7CMatrix(&obj->matrix));
        }
    }
}
