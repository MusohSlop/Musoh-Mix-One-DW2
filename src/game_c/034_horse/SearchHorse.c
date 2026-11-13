#include "ee_macros.h"
typedef struct HVector { float v[4]; } HVector __attribute__((aligned(16)));
typedef float HMatrix[4][4] __attribute__((aligned(16)));
typedef struct HorseInfo {
    unsigned char first[0x24];
    int *flags;                     /* 0x24 */
    unsigned char reserved28[0x18];
    HVector rotation;               /* 0x40 */
    unsigned char reserved50[0x100];
    HVector position;               /* 0x150 */
    unsigned char reserved160[0x20];
    float height;                   /* 0x180 */
    unsigned char reserved184[0xc];
    unsigned char special;          /* 0x190 */
    unsigned char reserved191[0x5f];
    void *owner;                    /* 0x1f0 */
    int active;                     /* 0x1f4 */
    unsigned char reserved1f8[8];
} HorseInfo;
extern HorseInfo *gHorseInfoTop;
extern unsigned char field_wall_data[][33];
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern int CollisionDetectLine(HVector *, HVector *, HVector *, HVector *, int);

HorseInfo *SearchHorse(HVector *pos)
{
    static const HVector offset = { { 0.0f, 0.0f, 40.0f, 1.0f } };
    HMatrix m;
    HVector hit, normal;
    HVector point;
    HorseInfo *h;
    int i, x, z;

    h = gHorseInfoTop;
    for (i = 0; i < 64; i++, h++) {
        if (!h->active) continue;
        if (!h->special) continue;
        if (h->owner) continue;
        if (!(*h->flags & 1)) continue;
        if (!(ee_vu0_dist2d(pos, &h->position) <= 180.0f)) continue;
        if (!(ee_fabs_mask(h->height - pos->v[1]) < 40.0f)) continue;
        point = offset;
        ee_unit_matrix(m);
        ee_vu0_rot_matrix_y(m, m, h->rotation.v[1]);
        sceVu0ApplyMatrix(&point, m, &point);
        ee_vadd_xyzw(&point, &h->position, &point);
        x = (int)ee_div_s((float)(int)h->position.v[0], 5000.0f);
        z = (int)ee_div_s((float)(int)h->position.v[2], 5000.0f);
        if (field_wall_data[x * 2 + 1][z * 2 + 1] & 4) continue;
        if (CollisionDetectLine(&hit, &normal, pos, &point, 2)) continue;
        break;
    }
    return i <= 63 ? h : 0;
}
