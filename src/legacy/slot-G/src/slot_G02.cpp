typedef unsigned char u8;
extern "C" float (*__opRA3_A3_f__7CMatrix(void *))[4];
extern "C" void sceVu0CopyMatrix(void *, const void *);
extern "C" int rand(void);
struct Matrix {
    float data[4][4] __attribute__((aligned(16)));
    Matrix(const Matrix &other) { sceVu0CopyMatrix(data, __opRA3_A3_f__7CMatrix((void *)&other)); }
};
struct LMatrix {
    float data[4][4] __attribute__((aligned(16)));
    LMatrix(const Matrix &other) { sceVu0CopyMatrix(data, __opRA3_A3_f__7CMatrix((void *)&other)); }
    float (&get())[4][4] { return data; }
};
struct Bone { char pad[128]; Matrix matrix; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the model object's matrix pointers at 0x130 and its current index at 0x150 (CBaseModelObj on x86-64:
   tools/pc_port/m64_views.py) */
struct Model { char dw2_a0[0] __attribute__((aligned(16))); char pad[0x130]; Bone *bones[4]; int current; Bone *GetBone(int n) { return &bones[current][n]; } };
#else
struct Model { char pad[264]; Bone *bones[4]; int current; Bone *GetBone(int n) { return &bones[current][n]; } };
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the positions 16-aligned, the base object's vtable pointer named (include/dw2_effect3d.h) */
struct SmokeObj { Model *model; u8 type; char pad[11]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4][4]; };
struct Smoke { float pos[4], vel[4], size, rot; u8 alpha; char pad[7]; };
class CEffect3D {
public:
    char pad0[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad0_60[9724 - 96]; u8 smokeActive; char pad1[3];
#else
struct SmokeObj { Model *model; u8 type; char pad[11]; float pos[4][4]; };
struct Smoke { float pos[4], vel[4], size, rot; u8 alpha; char pad[7]; };
class CEffect3D {
public:
    char pad0[9724]; u8 smokeActive; char pad1[3];
#endif
    Smoke smoke[400];
    SmokeObj smokeObj[40];
    void UpdateSmokeObj();
    void SetSmoke(float *, u8);
};
void CEffect3D::UpdateSmokeObj()
{
    u8 counts[2] = { 2, 4 };
    u8 index[2][4] = { { 24, 26 }, { 15, 16, 17, 18 } };
    int i;
    SmokeObj *o = smokeObj;
    for (i = 0; i < 40; i++, o++) {
        if (o->model) {
            for (int k = 0; k < counts[o->type]; k++) {
                Model *mdl = o->model;
                LMatrix lm(mdl->GetBone(index[o->type][k])->matrix);
                float (&m)[4][4] = lm.get();
                if (m[3][1] < o->pos[k][1] && m[3][1] > -30.0f)
                    SetSmoke(m[3], o->type);
                o->pos[k][0] = m[3][0];
                o->pos[k][1] = m[3][1];
                o->pos[k][2] = m[3][2];
            }
        }
    }
    if (smokeActive) {
        Smoke *p = smoke;
        for (i = 0; i < 400; i++, p++) {
            if (p->alpha) p->pos[2] += (float)(rand() % 10 + 5);
        }
    }
}
