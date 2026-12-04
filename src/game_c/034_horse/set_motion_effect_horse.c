#include "frame_parity.h"
#include "034_horse.h"

#if DW2_PAL
#define FR(n) ((n) * 5 / 6)                     /* Europe: 50 Hz frame numbers */
#define SMEH_FRAME(h) fptosi((h)->frame / 1.2f) /* Europe: the 60 Hz motion frame in 50 Hz frames */
#else
#define FR(n) (n)
#define SMEH_FRAME(h) fptosi((h)->frame)
#endif

/* The rider/link object seen from here: model bones of 0x90 bytes, two matrix pointers each. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char pad0[0x80]; float *matrix[2]; char pad88[0]; void *dw2_p88; char dw2_pad88_8c[4]; } SmehBone;
#else
typedef struct { char pad0[0x80]; float *matrix[2]; char pad88[8]; } SmehBone;
#endif
typedef struct { SmehBone bone[20]; } SmehModel;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad0[8]; void *dw2_p8;
    SmehModel *model;                   /* 0x0c */
    char pad10[0]; void *dw2_p10[4]; char dw2_pad10_20[12];
    short life;                         /* 0x2c */
    char pad2e[2]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad2e_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad2e_3b0[3760]; void *dw2_p1260[2]; char dw2_pad2e_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad2e_1270[3760]; void *dw2_p2120[2]; char dw2_pad2e_2128[8];
    char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float depth;                        /* 0x2130 */
    char pad2134[20]; void *dw2_p2148; char dw2_pad2134_214c[28]; void *dw2_p2168; char dw2_pad2134_216c[28]; void *dw2_p2188; char dw2_pad2134_218c[28]; void *dw2_p21a8; char dw2_pad2134_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad2134_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad2134_21c4[24];
    unsigned int flags;                 /* 0x21dc */
} SmehLink;
#else
typedef struct {
    char pad0[0xc];
    SmehModel *model;                   /* 0x0c */
    char pad10[0x1c];
    short life;                         /* 0x2c */
    char pad2e[0x2102];
    float depth;                        /* 0x2130 */
    char pad2134[0xa8];
    unsigned int flags;                 /* 0x21dc */
} SmehLink;
#endif
typedef struct { unsigned int flags; char pad4[6]; unsigned short se; unsigned short se_frame; } SmehMotion;

extern int fptosi(float);
extern int rand(void);
extern void msSeOn3D(int, int, unsigned char, float *);
/* EE uses independent integer/FP argument banks; scale precedes blue and size. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void effect_smoke(float *, unsigned short, unsigned short, unsigned short, unsigned short, float);
#define effect_smoke(p, a, b, s, c, d) (effect_smoke)(p, a, b, c, d, s)   /* (the definition takes the scale last) */
#else
extern void effect_smoke(float *, unsigned short, unsigned short, float, unsigned short, unsigned short);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void effect_sibuki(float *, unsigned short, unsigned short, unsigned short, unsigned short, float);
#define effect_sibuki(p, a, b, s, c, d) (effect_sibuki)(p, a, b, c, d, s)   /* (the definition takes the scale last) */
#else
extern void effect_sibuki(float *, unsigned short, unsigned short, float, unsigned short, unsigned short);
#endif

void set_motion_effect_horse(HorseInfo *h)
{
    float pos[2][4];
    SmehLink *link = (SmehLink *)h->link;
    unsigned int ground;
    int se, bone, frame, id;
    unsigned short size;
    float *m;

    if (!h->displayed || !link || link->life <= 0) return;
    ground = (link->flags & 0x60) >> 5;
#if DW2_PAL
    se = FR(((SmehMotion *)h->motion)->se_frame);
    if (se == 0) se = 1;
    if (SMEH_FRAME(h) == se) {
#else
    if (fptosi(h->frame) == ((SmehMotion *)h->motion)->se_frame) {
#endif
        id = ((SmehMotion *)h->motion)->se;
        msSeOn3D(0, id, rand() % 4 + 58, h->previous);
    }
    if ((unsigned short)(h->current - 8) < 2) {
        frame = fptosi(h->frame);
        if (frame >= 5) if (frame < 30) if (!(rand() & 3)) {
            size = 96;
            if (link->depth < 128.0f) size = 48;
            m = link->model->bone[16].matrix[DW2_FRAME_PARITY ^ 1] + 12;
            pos[0][0] = m[0];
            pos[0][1] = m[1];
            pos[0][2] = m[2];
            pos[0][3] = 1.0f;
            m = link->model->bone[19].matrix[DW2_FRAME_PARITY ^ 1] + 12;
            pos[1][0] = m[0];
            pos[1][1] = m[1];
            pos[1][2] = m[2];
            pos[1][3] = 1.0f;
            switch (ground) {
            case 0:
                effect_smoke(pos[0], 166, 153, 60.0f, 134, size);
                effect_smoke(pos[1], 166, 153, 60.0f, 134, size);
                break;
            case 3:
                effect_sibuki(pos[0], 150, 160, 60.0f, 180, size);
                effect_sibuki(pos[1], 150, 160, 60.0f, 180, size);
                break;
            }
        }
    }
    if (h->motion->flags & 0x80) {
        switch (SMEH_FRAME(h)) {
        case FR(2): se = 60; bone = 16; break;
        case FR(8): se = 61; bone = 19; break;
        case FR(13): se = 62; bone = 4; break;
        case FR(25): se = 63; bone = 7; break;
        default: se = -1; bone = 0; break;
        }
        if (se == -1) return;
        {
        unsigned short size2 = 96;

        if (link->depth < 128.0f) size2 = 48;
        {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        SmehBone *b = (SmehBone *)(bone * sizeof(SmehBone) + (__UINTPTR_TYPE__)link->model);
#else
        SmehBone *b = (SmehBone *)(bone * sizeof(SmehBone) + (unsigned int)link->model);
#endif
        m = b->matrix[DW2_FRAME_PARITY ^ 1] + 12;
        }
        pos[0][0] = m[0];
        pos[0][1] = m[1];
        pos[0][2] = m[2];
        pos[0][3] = 1.0f;
        switch (ground) {
        case 0:
            effect_smoke(pos[0], 166, 153, 60.0f, 134, size2);
            break;
        case 3:
            effect_sibuki(pos[0], 150, 160, 60.0f, 180, size2);
            break;
        }
        }
    } else if (h->motion->flags & 0x100) {
        switch (SMEH_FRAME(h)) {
        case FR(21): se = 62; break;
        default: se = -1; break;
        case 1: se = 61; break;
        }
    } else {
        if (h->current == 3) {
            switch (SMEH_FRAME(h)) {
            case FR(15): se = 60; break;
            case FR(25): se = 61; break;
            case FR(33): se = 62; break;
            case FR(45): se = 63; break;
            default: se = -1; break;
            }
        } else if (h->current == 4) {
            switch (SMEH_FRAME(h)) {
            case FR(15): case FR(45): se = 60; break;
            case FR(23): case FR(50): se = 61; break;
            case FR(26): case FR(62): se = 62; break;
            case FR(40): se = 63; break;
            default: se = -1; break;
            }
        } else if (h->current == 5) {
            switch (SMEH_FRAME(h)) {
            case FR(10): case FR(36): se = 60; break;
            case FR(19): case FR(49): se = 61; break;
            case FR(24): case FR(56): se = 62; break;
            case FR(31): se = 63; break;
            default: se = -1; break;
            }
        } else if (h->current == 6) {
            switch (SMEH_FRAME(h)) {
            case FR(8): case FR(34): se = 60; break;
            case FR(14): case FR(37): se = 61; break;
            case FR(21): case FR(49): se = 62; break;
            case FR(26): se = 63; break;
            default: se = -1; break;
            }
        } else {
            se = -1;
        }
    }
    if (se != -1) {
        id = ground == 3 ? 12 : 10;
        msSeOn3D(2, id, se, h->previous);
    }
}
