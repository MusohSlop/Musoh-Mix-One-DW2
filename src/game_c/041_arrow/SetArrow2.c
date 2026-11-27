#include "ee_macros.h"
#include "region.h"

/* Europe (PAL, 50 Hz): per-frame rates are x1.2. */
#if DW2_REGION >= DW2_REGION_EU
#define PAL_SCALE(x) ((x) * 1.2f)
#else
#define PAL_SCALE(x) (x)
#endif

typedef unsigned long long U64;

enum { ARROW_MAX = 50 };

typedef struct __attribute__((aligned(16))) Vector {
    float x, y, z, w;
} Vector;

typedef union __attribute__((aligned(16))) Matrix {
    Vector column[4];
    ee_u128 quad[4];
} Matrix;

typedef struct ArrowTexTag {
    U64 texture;
    U64 register_id;
} ArrowTexTag;

typedef struct ArrowListPacket {
    unsigned int head[8];
    Matrix transform[ARROW_MAX];
    ArrowTexTag tag[ARROW_MAX];
    unsigned int tail[4];
} ArrowListPacket;

typedef struct ArrowOwner {
    unsigned char prefix[41], palette;
} ArrowOwner;

typedef struct Arrow {
    Vector velocity, position, previous;
    ArrowOwner *owner;
    int age, mode;
    unsigned short active, visible;
} Arrow;

extern Arrow gArrowBuf[ARROW_MAX];
extern ArrowListPacket gArrowLW[2];
extern int gArrowNowNum, gGameMode;
extern U64 gLocusTex0;
extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern void TransMatrix(Matrix *, const Vector *);

int SetArrow2(Vector *position, Vector *angles, ArrowOwner *owner, int mode)
{
    int index = gArrowNowNum;
    Arrow *arrow;
    Matrix *matrix;
    U64 tex;
    ArrowListPacket *base = gArrowLW;
    int owner_type;
    float speed;

    Vector velocity = { 0.0f, 0.0f, PAL_SCALE(64.0f), 1.0f };

    gArrowNowNum = (index + 1) % ARROW_MAX;
    arrow = &gArrowBuf[index];

    arrow->position.x = position->x;
    arrow->position.y = position->y;
    arrow->position.z = position->z;
    arrow->position.w = 1.0f;
    arrow->age = 0;
    arrow->mode = mode;
    arrow->active = 1;
    arrow->visible = 0;
    arrow->owner = owner;

    arrow->previous.x = position->x;
    arrow->previous.y = position->y;
    arrow->previous.z = position->z;
    arrow->previous.w = 1.0f;

    ee_vu0_rotzyx(&base[0].transform[index], angles);

    speed = PAL_SCALE(64.0f);
    if ((gGameMode & 0x12) == 2)
        speed = PAL_SCALE(36.0f);
    velocity.z = speed;

    matrix = &base[0].transform[index];
    sceVu0ApplyMatrix(&arrow->velocity, matrix, &velocity);
    arrow->velocity.w = 0.0f;

    TransMatrix(matrix, &arrow->position);
    gArrowLW[0].transform[index].column[3].w = 0.0f;
    {
        /* Both bank addresses come from one row base (gArrowLW + index * 64) plus constant
           offsets, as in the original, instead of reusing the matrix pointer. */
        char *row = (char *)gArrowLW + index * sizeof(Matrix);
        EE_COPY_MATRIX((Matrix *)(row + sizeof(ArrowListPacket) + sizeof(gArrowLW[0].head)),
                       (Matrix *)(row + sizeof(gArrowLW[0].head)));
    }

    owner_type = 0;
    if (owner)
        owner_type = owner->palette;
    tex = gLocusTex0 + ((U64)owner_type << 38);

    base[0].tag[index].texture = tex;
    base[0].tag[index].register_id = 7;
    base[1].tag[index].texture = tex;
    base[1].tag[index].register_id = 7;

    return 1;
}
