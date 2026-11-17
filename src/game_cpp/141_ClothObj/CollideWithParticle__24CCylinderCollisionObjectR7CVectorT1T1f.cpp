/* ClothObj.cpp: moving-cylinder collision in the matrix state loaded by
 * CCollisionObject::vu0LoadMatrix. Scalar intersection work remains C++;
 * the shared VU0 primitives preserve the original coprocessor pipeline. */
#include "ee_macros.h"

extern "C" float sqrtf(float);

struct CVector {
    float x, y, z, w;
    void Set(float vx, float vy, float vz) { x=vx; y=vy; z=vz; }
} __attribute__((aligned(16)));

struct CCylinderData {
    char pad0[16];
    float halfLength;
    float radius, height;
};

class CCylinderCollisionObject {
public:
    char pad0[584];
    CCylinderData *m_data;
    char pad24c[4];
    float m_radius, m_height;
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
    float previous[4] __attribute__((aligned(16)));
    float current[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float contact[4] __attribute__((aligned(16)));
    unsigned int clip;
    EE_VU0_COLLISION_PROJECT(clip, &position, &velocity, previous, current, delta);
    unsigned int currentClip=clip & 0x3f;
    unsigned int previousClip=clip & 0xfc0;
    float y,z,radiusSquared;
    if (currentClip || (y=current[1], z=current[2], radiusSquared=y*y+z*z)>1.0f)
        return false;

    int cap=0;
    float dy=delta[1], dz=delta[2];
    float motionSquared=dy*dy+dz*dz;
    if (!previousClip && previous[1]*previous[1]+previous[2]*previous[2]<1.0f) {
        float inverseRadius=1.0f/sqrtf(radiusSquared);
        float sideDistance=(inverseRadius-1.0f)*sqrtf(m_radius*m_radius*current[1]*current[1] + m_height*m_height*current[2]*current[2]);
        float leftDistance=m_data->halfLength*(current[0]+1.0f);
        float rightDistance=m_data->halfLength*(1.0f-current[0]);
        if (sideDistance<leftDistance && sideDistance<rightDistance) {
            EE_VU0_CYLINDER_RADIAL_PROJECT(contact, FloatBits(inverseRadius));
        } else if (leftDistance<rightDistance) {
            cap=1;
            EE_VU0_CYLINDER_NEGATIVE_CAP();
        } else {
            cap=1;
            normal.Set(1.0f,0.0f,0.0f);
            EE_VU0_CYLINDER_POSITIVE_CAP(&normal);
        }
    } else {
        float dot=y*dy+z*dz;
        float t=(sqrtf(dot*dot+motionSquared*(1.0f-radiusSquared))-dot)/motionSquared;
        EE_VU0_COLLISION_LERP(FloatBits(t), FloatBits(1.0f-t));
        EE_VU0_CYLINDER_RADIAL_CANDIDATE(contact);
        if (contact[0]<-1.0f) {
            cap=1;
            float fraction=(previous[0]+1.0f)/delta[0];
            normal.Set(-1.0f,0.0f,0.0f);
            EE_VU0_COLLISION_LERP(FloatBits(fraction), FloatBits(1.0f-fraction));
            EE_VU0_COLLISION_LOAD_NORMAL(&normal);
        } else if (contact[0]>1.0f) {
            cap=1;
            float fraction=(previous[0]-1.0f)/delta[0];
            normal.Set(1.0f,0.0f,0.0f);
            EE_VU0_COLLISION_LERP(FloatBits(fraction), FloatBits(1.0f-fraction));
            EE_VU0_COLLISION_LOAD_NORMAL(&normal);
        }
    }
    if (!cap) {
        float inverseRadius=1.0f/sqrtf(contact[1]*contact[1]+contact[2]*contact[2]);
        EE_VU0_CYLINDER_RADIAL_NORMAL(FloatBits(inverseRadius));
    }
    EE_VU0_COLLISION_RESPONSE(&position, &velocity, &normal, FloatBits(damping));
    return true;
}
