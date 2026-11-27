/* EU-only (SLES_500.57 0x2db038, 0x2db048): out-of-line copies of the Math3D.h CMatrix inlines
   Translate and RotateZ, emitted after the CScene03 object. The JP and US builds inline both. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_EU
extern "C" void sceVu0TransMatrix(float m0[4][4], float m1[4][4], float *tv);
extern "C" void sceVu0RotMatrixZ(float m0[4][4], float m1[4][4], float rz);

class CVector {
public:
    float x, y, z, w;
};

class CMatrix {
public:
    float m[4][4];
    void Translate(const CVector &v);
    void RotateZ(float angle);
};

void CMatrix::Translate(const CVector &v)
{
    sceVu0TransMatrix(m, m, (float *)&v);
}

void CMatrix::RotateZ(float angle)
{
    sceVu0RotMatrixZ(m, m, angle);
}
#endif
