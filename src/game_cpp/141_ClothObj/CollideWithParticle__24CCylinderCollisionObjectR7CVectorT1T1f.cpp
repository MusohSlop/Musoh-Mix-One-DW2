/* ClothObj.cpp: moving-cylinder collision in the matrix state loaded by
 * CCollisionObject::vu0LoadMatrix. Scalar intersection work remains C++;
 * the shared VU0 primitives preserve the original coprocessor pipeline. */
#include "ee_macros.h"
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

bool CCylinderCollisionObject::CollideWithParticle(CVector &position, CVector &velocity,
                                                  CVector &normal, float damping)
{
    CVector previous;
    CVector current;
    CVector delta;
    CVector contact;
    unsigned int currentClip, prevClip;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    dw2n_cyl dw2n_cyl_state;    /* PC: the VU0 registers the blocks below pass on, as locals (ee_macros_native.h) */
#endif
    /* FAKEMATCH: EE_VU0_COLLISION_PROJECT_FLAGS (decision 10) carries two devices: the two scalar andi
     * flag masks sit in the asm text, and the asm is neither volatile nor memory-clobbering although it
     * stores three vectors. The original's sched2 places the ra/s2/f20-f22 saves after this block. */
    EE_VU0_COLLISION_PROJECT_FLAGS(prevClip, currentClip, &position, &velocity, &previous, &current, &delta);
    if (currentClip)
        return false;
    float radiusSquared = current.y * current.y + current.z * current.z;
    if (radiusSquared > 1.0f)
        return false;

    int cap=0;
    float fraction;
    float motionSquared=delta.y*delta.y+delta.z*delta.z;
    if (!prevClip && previous.y*previous.y+previous.z*previous.z<1.0f) {
        float inverseRadius=1.0f/sqrtf(radiusSquared);
        float sideDistance=(inverseRadius-1.0f)*sqrtf(m_radii[0]*m_radii[0]*current.y*current.y + m_radii[1]*m_radii[1]*current.z*current.z);
        float x = current.x;
        float halfLength = m_data->halfLength;
        float leftDistance = halfLength * (x + 1.0f);
        float rightDistance = halfLength * (1.0f - x);
        if (sideDistance<leftDistance && sideDistance<rightDistance) {
            EE_VU0_CYLINDER_RADIAL_PROJECT(&contact, inverseRadius);
        } else if (leftDistance<rightDistance) {
            cap=1;
            EE_VU0_CYLINDER_NEGATIVE_CAP();
        } else {
            cap=1;
            normal.x = 1.0f;
            normal.y = normal.z = 0.0f;
            EE_VU0_CYLINDER_POSITIVE_CAP(&normal);
        }
    } else {
        float dot=current.y*delta.y+current.z*delta.z;
        fraction=(sqrtf(dot*dot+motionSquared*(1.0f-radiusSquared))-dot)/motionSquared;
        CVector *cp=&contact;
        EE_VU0_COLLISION_LERP(fraction, 1.0f-fraction);
        EE_VU0_CYLINDER_RADIAL_CANDIDATE(cp);
        if (contact.x<-1.0f) {
            cap=1;
            fraction=(previous.x+1.0f)/delta.x;
            normal.x = -1.0f;
            normal.y = normal.z = 0.0f;
            EE_VU0_COLLISION_LERP(fraction, 1.0f-fraction);
            EE_VU0_COLLISION_LOAD_NORMAL(&normal);
        } else if (contact.x>1.0f) {
            cap=1;
            fraction=(previous.x-1.0f)/delta.x;
            normal.x = 1.0f;
            normal.y = normal.z = 0.0f;
            EE_VU0_COLLISION_LERP(fraction, 1.0f-fraction);
            EE_VU0_COLLISION_LOAD_NORMAL(&normal);
        }
    }
    if (!cap) {
        float inverseRadius=1.0f/sqrtf(contact.y*contact.y+contact.z*contact.z);
        EE_VU0_CYLINDER_RADIAL_NORMAL(inverseRadius);
    }
    EE_VU0_COLLISION_RESPONSE(&position, &velocity, &normal, damping);
    return true;
}
