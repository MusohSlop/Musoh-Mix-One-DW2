#ifndef DW2_036_COLLISIONF_H
#define DW2_036_COLLISIONF_H
/* collisionf.c: collision against field objects / polygons. */
typedef struct __attribute__((aligned(16))) CVector {
    float v[4];
} CVector;

extern void sceVu0ScaleVector(CVector *out, const CVector *in, float scale);
extern CVector normalUL;
extern void sceVu0OuterProduct(CVector *out, const CVector *a, const CVector *b);

typedef float CVec4[4] __attribute__((aligned(16)));

typedef struct CollisionObject {
    unsigned char prefix[0x16];
    unsigned short flags;           /* 0x16 */
    unsigned short unused18;
    unsigned short collision_flags; /* 0x1a */
    unsigned char unused1c;
    unsigned char kind;             /* 0x1d */
} CollisionObject;

typedef struct CollisionNode {
    struct CollisionNode *next;
    CollisionObject *object;
} CollisionNode;

extern unsigned short collAttr;
extern CVec4 radiusVectorL, radiusVectorS;
extern int CheckInBox(CollisionObject *object, const float *minimum, const float *maximum);
extern int SearchCobj(float *position, float *normal, CollisionObject *object,
                      const float *from, const float *to, int mode);
#endif
