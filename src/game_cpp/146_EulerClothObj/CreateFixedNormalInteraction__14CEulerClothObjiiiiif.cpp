/* CEulerClothObj::CreateFixedNormalInteraction(int, int, int, int, int, float)
 * Style follows the exact legacy units of this file (slot_F179 CreateSpringInteraction). */
extern "C" {
void *__opRA3_f__7CVector(void *);
void sceVu0CopyVector(void *, void *);
float sceVu0InnerProduct(void *, void *);
void OuterProduct__FRA3_fRA3_CfT1(void *, void *, void *);
float sqrtf(float);
extern char _vt$28CEulerFixedNormalInteraction[];
}
struct CVector {
    float x, y, z, w;
    CVector(const CVector &s) { sceVu0CopyVector(this, __opRA3_f__7CVector((void *)&s)); }
    void operator-=(const CVector &);
    float Length() { return sqrtf(x * x + y * y + z * z); }
} __attribute__((aligned(16)));
static inline float Damping(float k, float mass) { return sqrtf(k * 8.0f / mass); }
struct FixedNormal {
    void *vtable;
    int origin, tip, first, second;
    float stiffness, damping;
    FixedNormal(int o, int t, int a, int b, float k, float d)
    {
        origin = o;
        tip = t;
        vtable = _vt$28CEulerFixedNormalInteraction;
        first = a;
        second = b;
        stiffness = k;
        damping = d;
    }
};
struct Array {
    void *items[4096];
    int count;
    void Append(void *p) { items[count++] = p; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CClothData keeps its words as the file has them; m_flags (0x2c), m_basePos (0x34) and
   m_baseNormal (0x38) keep their targets' offsets from the record (include/141_ClothObj.h, DW2_REL32_IN) */
#include "dw2_fileptr.h"
struct Data {
    char pad[44];
    DW2_REL32_IN(unsigned char, 0x2c) flags;
    int gap;
    DW2_REL32_IN(CVector, 0x34) positions;
    DW2_REL32_IN(CVector, 0x38) normals;
#else
struct Data {
    char pad[44];
    unsigned char *flags;
    int gap;
    CVector *positions;
    CVector *normals;
#endif
    CVector &Get(int i) { return positions[i]; }
    CVector &Normal(int i) { return normals[i]; }
    bool IsFixed(int i) { return (flags[i] & 1) != 0; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad[92]; void *dw2_p5c;
    char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); Data *data;
    char gap[0]; void *dw2_p64[4097]; char dw2_gap_4068[4]; void *dw2_p406c[4098]; char dw2_gap_8074[4]; void *dw2_p8078[4]; char dw2_gap_8088[4]; void *dw2_p808c[2]; char dw2_gap_8094[4]; void *dw2_p8098[2]; char dw2_gap_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_gap_80a4[20]; void *dw2_p80b8[4096]; char dw2_gap_c0b8[4]; void *dw2_pc0bc[2]; char dw2_gap_c0c4[12]; char dw2_ac0d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_pc0d0[2]; char dw2_gap_c0d8[4]; void *dw2_pc0dc[2]; char dw2_gap_c0e4[4];
    Array springs;
};
#else
struct Cloth {
    char pad[96];
    Data *data;
    char gap[0xc0e8 - 100];
    Array springs;
};
#endif

extern "C" void CreateFixedNormalInteraction__14CEulerClothObjiiiiif(Cloth *self, int origin, int first, int second,
                                                                       int tip0, int tip, float stiffness)
{
    if (tip == -1) {
        if (tip0 == -1)
            return;
        tip = tip0;
    }
    if (first == -1) {
        if (second == -1)
            return;
        first = origin;
    } else if (second == -1)
        second = origin;
    if (self->data->IsFixed(origin) && self->data->IsFixed(tip))
        return;
    int a = first;
    CVector axis(self->data->Get(tip));
    axis -= self->data->Get(origin);
    CVector side(self->data->Get(second));
    side -= self->data->Get(first);
    OuterProduct__FRA3_fRA3_CfT1(&side, &axis, &side);
    float k = stiffness / axis.Length();
    float d = Damping(k, 2.0f);
    if (sceVu0InnerProduct(&side, &self->data->Normal(origin)) < 0.0f) {
        first = second;
        second = a;
    }
    self->springs.Append(new FixedNormal(origin, tip, first, second, k, d));
}
