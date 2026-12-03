#include "009_gsfunc.h"
#include "021_frame.h"
#include "024_ddinit.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
#endif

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
