/* ClothObj.cpp: moving-cylinder collision in the matrix state loaded by
 * CCollisionObject::vu0LoadMatrix. Scalar intersection work remains C++;
 * the shared VU0 primitives preserve the original coprocessor pipeline. */
#include "ee_macros.h"
/* Precise-memory variant: the three 16-byte outputs and both 16-byte inputs
 * are explicit operands. No blanket memory clobber. The original cylinder
 * prologue moves unrelated register-save stores across this sequence; the
 * conservative PROJECT form prevents that. Coprocessor instructions are unchanged. */

extern "C" float sqrtf(float);

struct CVector {
    float x, y, z, w;
    void Set(float vx, float vy, float vz) { x=vx; y=vy; z=vz; }
} __attribute__((aligned(16)));

typedef float CollisionMatrix[4][4];

struct SCollisionObjData {
    char pad0[0x10];
    float halfLength;
    float radii[2];
    char pad1c[4];
    CollisionMatrix matrix;
};

class CCollisionObject {
protected:
    CollisionMatrix m_local[2];
    CollisionMatrix m_localInverse[2];
    CollisionMatrix m_world[2];
    CollisionMatrix m_inverse[2];
    CollisionMatrix m_target;
    int m_frames, m_current;
    const SCollisionObjData *m_data;  /* 0x248 */

public:
    virtual ~CCollisionObject();
};

class CCylinderCollisionObject : public CCollisionObject {
    float m_radii[2];                /* 0x250: Y and Z */

public:
    bool CollideWithParticle(CVector &position, CVector &velocity, CVector &normal, float damping);
};

union ScalarBits { float value; unsigned int bits; };

static inline unsigned int FloatBits(float value)
{
    ScalarBits scalar;
    scalar.value=value;
    return scalar.bits;
}

bool CCylinderCollisionObject::CollideWithParticle(CVector &position, CVector &velocity,
                                                  CVector &normal, float damping)
{
    CVector previous;
    CVector current;
    CVector delta;
    CVector contact;
    unsigned int clip;
    EE_VU0_COLLISION_PROJECT(clip, &position, &velocity, &previous, &current, &delta);
    unsigned int currentClip = clip & 0x3f;
    clip &= 0xfc0;  /* Previous-position clip flags. */
    if (currentClip)
        return false;
    float radiusSquared = current.y * current.y + current.z * current.z;
    float y = current.y, z = current.z;
    if (radiusSquared > 1.0f)
        return false;

    int cap=0;
    ScalarBits complement;
    float motionSquared=delta.y*delta.y+delta.z*delta.z;
    float dy=delta.y, dz=delta.z;
    if (!clip && previous.y*previous.y+previous.z*previous.z<1.0f) {
        float inverseRadius=1.0f/sqrtf(radiusSquared);
        float sideDistance=(inverseRadius-1.0f)*sqrtf(m_radii[0]*m_radii[0]*current.y*current.y + m_radii[1]*m_radii[1]*current.z*current.z);
        float x = current.x;
        float halfLength = m_data->halfLength;
        float leftDistance = halfLength * (x + 1.0f);
        float rightDistance = halfLength * (1.0f - x);
        if (sideDistance<leftDistance && sideDistance<rightDistance) {
            EE_VU0_CYLINDER_RADIAL_PROJECT(&contact, FloatBits(inverseRadius));
        } else if (leftDistance<rightDistance) {
            cap=1;
            EE_VU0_CYLINDER_NEGATIVE_CAP();
        } else {
            cap=1;
            {
                float zero = 0.0f;  /* held in an FPR for both SWC1 stores */
                normal.x = 1.0f;
                normal.y = normal.z = zero;
            }
            EE_VU0_CYLINDER_POSITIVE_CAP(&normal);
        }
    } else {
        float dot=y*dy+z*dz;
        float t=(sqrtf(dot*dot+motionSquared*(1.0f-radiusSquared))-dot)/motionSquared;
        CVector *cp=&contact;
        EE_VU0_COLLISION_LERP(FloatBits(t), FloatBits(1.0f-t));
        EE_VU0_CYLINDER_RADIAL_CANDIDATE(cp);
        if (contact.x<-1.0f) {
            cap=1;
            ScalarBits fraction;
            fraction.value=(previous.x+1.0f)/delta.x;
            {
                float zero = 0.0f;  /* held in an FPR for both SWC1 stores */
                normal.x = -1.0f;
                normal.y = normal.z = zero;
            }
            complement.value=1.0f-fraction.value;
            EE_VU0_COLLISION_LERP(fraction.bits, complement.bits);
            EE_VU0_COLLISION_LOAD_NORMAL(&normal);
        } else if (contact.x>1.0f) {
            cap=1;
            ScalarBits fraction;
            fraction.value=(previous.x-1.0f)/delta.x;
            {
                float zero = 0.0f;  /* held in an FPR for both SWC1 stores */
                normal.x = 1.0f;
                normal.y = normal.z = zero;
            }
            complement.value=1.0f-fraction.value;
            EE_VU0_COLLISION_LERP(fraction.bits, complement.bits);
            EE_VU0_COLLISION_LOAD_NORMAL(&normal);
        }
    }
    if (!cap) {
        float inverseRadius=1.0f/sqrtf(contact.y*contact.y+contact.z*contact.z);
        EE_VU0_CYLINDER_RADIAL_NORMAL(FloatBits(inverseRadius));
    }
    EE_VU0_COLLISION_RESPONSE(&position, &velocity, &normal, FloatBits(damping));
    return true;
}
