/* ClothObj.cpp: cylinder collision object scale correction. */
extern "C" float sqrtf(float value);

struct CCylinderData {
    char pad0[20];
    float radius;               /* 0x14 */
    float height;               /* 0x18 */
};

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CCylinderCollisionObject {
public:
    char pad0[584];
    CCylinderData *m_data;      /* 0x248 */
    char pad24c[0]; void *dw2_p24c;
    float m_radius;             /* 0x250 */
    float m_height;             /* 0x254 */
    void CorrectScale(float scale);
};
#else
class CCylinderCollisionObject {
public:
    char pad0[584];
    CCylinderData *m_data;      /* 0x248 */
    char pad24c[4];
    float m_radius;             /* 0x250 */
    float m_height;             /* 0x254 */
    void CorrectScale(float scale);
};
#endif

void CCylinderCollisionObject::CorrectScale(float scale)
{
    float half = scale * 0.5f;
    float value;

    value = m_data->radius * m_data->radius + half * 0.5f;
    m_radius = value < half ? sqrtf(half) : sqrtf(value);
    value = m_data->height * m_data->height + half * 0.5f;
    m_height = value < half ? sqrtf(half) : sqrtf(value);
}
