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
    CVector &operator-=(const CVector &);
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
struct Data {
    char pad[44];
    unsigned char *flags;
    int gap;
    CVector *positions;
    CVector *normals;
    CVector &Get(int i) { return positions[i]; }
    CVector &Normal(int i) { return normals[i]; }
    bool IsFixed(int i) { return (flags[i] & 1) != 0; }
};
struct Cloth {
    char pad[96];
    Data *data;
    char gap[0xc0e8 - 100];
    Array springs;
};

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
