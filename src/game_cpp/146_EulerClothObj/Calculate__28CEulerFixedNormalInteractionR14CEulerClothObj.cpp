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
    CVector() { Unit(); }
    CVector(const CVector &s) { sceVu0CopyVector(this, __opRA3_f__7CVector((void *)&s)); }
    CVector &operator-=(const CVector &);
    CVector &operator+=(const CVector &);
    CVector &operator*=(float);
    void Unit();
    void Normalize();
    float Length() { return sqrtf(x * x + y * y + z * z); }
} __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct CVector4Array {          /* PC: the end pointer at 0x04 and the count at 0x08 (141_ClothObj.h) */
    CVector *m_data, *m_end;
    int m_count;
    CVector &operator[](int i) { return m_data[i]; }
};
#else
struct CVector4Array {
    CVector *m_data;
    int m_count, m_max;
    CVector &operator[](int i) { return m_data[i]; }
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct CEulerClothObj { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[2];
    CVector4Array position;     /* 0x8080 */
    CVector4Array normal;       /* 0x808c */
    CVector4Array velocity;     /* 0x8098 */
    void SubForce(int, const CVector &);
    void AddForce(int, const CVector &);
};
#else
struct CEulerClothObj {
    char pad[0x8080];
    CVector4Array position;     /* 0x8080 */
    CVector4Array normal;       /* 0x808c */
    CVector4Array velocity;     /* 0x8098 */
    void SubForce(int, const CVector &);
    void AddForce(int, const CVector &);
};
#endif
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
    CVector normal;
    OuterProduct__FRA3_fRA3_CfT1(&normal, &side, &cloth.normal[origin]);
    normal.Normalize();
    CVector force;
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
