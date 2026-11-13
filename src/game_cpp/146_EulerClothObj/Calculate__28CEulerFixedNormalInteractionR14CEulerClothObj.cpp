/* CEulerFixedNormalInteraction::Calculate(CEulerClothObj &)
 * Style follows the exact legacy units of this file (slot_F179 CreateSpringInteraction). */
extern "C" {
void *__opRA3_f__7CVector(void *);
void sceVu0CopyVector(void *, void *);
float sceVu0InnerProduct(void *, void *);
void OuterProduct__FRA3_fRA3_CfT1(void *, void *, void *);
float sqrtf(float);
}
struct CVector {
    float x, y, z, w;
    CVector() {}
    CVector(const CVector &s) { sceVu0CopyVector(this, __opRA3_f__7CVector((void *)&s)); }
    CVector &operator-=(const CVector &);
    CVector &operator+=(const CVector &);
    CVector &operator*=(float);
    static CVector Unit();
    void Normalize();
    float Length() { return sqrtf(x * x + y * y + z * z); }
} __attribute__((aligned(16)));
struct CVector4Array {
    CVector *m_data;
    int m_count, m_max;
    CVector &operator[](int i) { return m_data[i]; }
};
struct CEulerClothObj {
    char pad[0x8080];
    CVector4Array position;     /* 0x8080 */
    CVector4Array normal;       /* 0x808c */
    CVector4Array velocity;     /* 0x8098 */
    void SubForce(int, const CVector &);
    void AddForce(int, const CVector &);
};
struct CEulerFixedNormalInteraction {
    void *vtable;
    int origin, tip, first, second;
    float stiffness, damping;
    void Calculate(CEulerClothObj &cloth);
};

void CEulerFixedNormalInteraction::Calculate(CEulerClothObj &cloth)
{
    CVector axis(cloth.position[tip]);
    axis -= cloth.position[origin];
    CVector speed(cloth.velocity[tip]);
    speed -= cloth.velocity[origin];
    CVector side(cloth.position[second]);
    side -= cloth.position[first];
    CVector normal = CVector::Unit();
    OuterProduct__FRA3_fRA3_CfT1(&normal, &side, &cloth.normal[origin]);
    normal.Normalize();
    CVector force = CVector::Unit();
    if (sceVu0InnerProduct(&axis, &cloth.normal[origin]) < 0.0f)
        OuterProduct__FRA3_fRA3_CfT1(&force, &axis, &side);
    else
        OuterProduct__FRA3_fRA3_CfT1(&force, &side, &axis);
    force.Normalize();
    float length = axis.Length();
    force *= stiffness * (length - sceVu0InnerProduct(&normal, &axis));
    speed *= -damping;
    force += speed;
    cloth.SubForce(origin, force);
    cloth.AddForce(tip, force);
}
