#include "009_gsfunc.h"
#include "021_frame.h"
#include "024_ddinit.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DrawMotion { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[32]; void *dw2_p20;
    const MotionEntry *entry;
    unsigned char pad28[0]; void *dw2_p28[5]; unsigned char dw2_pad28_3c[4];
    GsCoord coordinate;
    char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char padd0[0x80];
    float pivot[4];
    unsigned char pad160[0x10];
    float ground_normal[4];
} DrawMotion;
#else
typedef struct DrawMotion {
    unsigned char pad0[0x24];
    const MotionEntry *entry;
    unsigned char pad28[0x18];
    GsCoord coordinate;
    unsigned char padd0[0x80];
    float pivot[4];
    unsigned char pad160[0x10];
    float ground_normal[4];
} DrawMotion;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Draw { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8]; void *dw2_p8;
    GsCoord *coordinates;
    unsigned char pad10[0]; void *dw2_p10[2];
    DrawMotion *motion;
    Model *model;
    unsigned short coordinate_count;
    short bone_count;
    unsigned char pad24[12]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad24_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad24_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad24_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad24_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad24_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad24_2130[24]; void *dw2_p2148; unsigned char dw2_pad24_214c[28]; void *dw2_p2168; unsigned char dw2_pad24_216c[28]; void *dw2_p2188; unsigned char dw2_pad24_218c[28]; void *dw2_p21a8; unsigned char dw2_pad24_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad24_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_pad24_21c4[16];
    short palette;
} Draw;
#else
typedef struct Draw {
    unsigned char pad0[0x0c];
    GsCoord *coordinates;
    unsigned char pad10[8];
    DrawMotion *motion;
    Model *model;
    unsigned short coordinate_count;
    short bone_count;
    unsigned char pad24[0x21b0];
    short palette;
} Draw;
#endif

extern void GsInitCoordinate2(GsCoord *, GsCoord *);

void set_draw_model(Draw *draw, Model *model, DrawMotion *motion, int palette)
{
    unsigned int i, packed, count;
    unsigned int *data;
    GsCoord *base;
    float *input;
    void *ground;

    draw->palette = palette;
    draw->model = model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): the model header's second word keeps its offset from the header (setup_model,
       init_select_model, init_stage_model) */
    data = DW2_FILE_PTR(unsigned int, model->data, model->data->word[1]);
#else
    data = (unsigned int *)model->data->word[1];
#endif
    draw->motion = motion;
    packed = *data++;
    base = draw->coordinates;
    count = packed & 0xffff;
    draw->coordinate_count = count;
    draw->bone_count = packed >> 16;
    if (count) {
        unsigned int none = 0xffffffffU;
        unsigned int stride = sizeof(GsCoord);
        GsCoord *coordinate = base;
        i = count;
        do {
            const unsigned int parent_index = *data;
            if (parent_index == none)
                GsInitCoordinate2(&motion->coordinate, coordinate);
            else
                GsInitCoordinate2((GsCoord *)((char *)base + parent_index * stride), coordinate);
            coordinate++;
            data++;
        } while (--i);
    }

    base = draw->coordinates;
    input = (float *)(data + count);
    if (count) {
        i = count;
        do {
            base->angles[0] = *input++;
            base->angles[1] = *input++;
            base->angles[2] = *input;
            input += 4;
            base->translation[0] = *input++;
            base->translation[1] = *input++;
            base->translation[2] = *input++;
            ee_vu0_rotzyx_trans(base->matrix, base->angles, base->translation);
            base->dirty = 0;
            base++;
        } while (--i);
    }
    if (!(gGameMode & 4) && !(motion->entry->flags & 32))
        motion->coordinate.translation[1] = get_height2(motion->pivot, motion->ground_normal, &ground, 0);
}
