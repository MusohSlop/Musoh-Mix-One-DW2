#include "region.h"
#include "021_frame.h"
#include "024_ddinit.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DisplayModel { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8];
    FrameUnit *owner;
    void *coordinates;
    unsigned char pad10[0]; void *dw2_p10[2];
    Frame *frame;
    Model *model;
    unsigned char pad20[6];
    signed char visible;
    unsigned char interpolated;
    signed char parts[4];
    unsigned char pad2c[2];
    short level;
    char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char pad30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad30_3b0[3760]; void *dw2_p1260[2]; unsigned char dw2_pad30_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad30_1270[3760]; void *dw2_p2120[2]; unsigned char dw2_pad30_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad30_2130[16];
    unsigned char face[0];          /* 0x2140: the four face motions (RunFaceMotion.c's FaceMotionSet) */
    struct { struct { float frame, rate; void *data; int r[3]; int pad18[2]; } face[4]; int count; } dw2_faces;
    char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); unsigned char dw2_face_21c4[0xc];
    float root_height;
    short palette;
    unsigned short motion_flags;
    int custom;
    unsigned int flags;
} DisplayModel;
#else
typedef struct DisplayModel {
    unsigned char pad0[8];
    FrameUnit *owner;
    void *coordinates;
    unsigned char pad10[8];
    Frame *frame;
    Model *model;
    unsigned char pad20[6];
    signed char visible;
    unsigned char interpolated;
    signed char parts[4];
    unsigned char pad2c[2];
    short level;
    unsigned char pad30[0x2140 - 0x30];
    unsigned char face[0x90];
    float root_height;
    short palette;
    unsigned short motion_flags;
    int custom;
    unsigned int flags;
} DisplayModel;
#endif

typedef struct CharacterParam {
    unsigned char pad0[0xe8];
    float height;
    unsigned char padec[0x130 - 0xec];
} CharacterParam;

extern DisplayModel *gDData;
extern int gMaxDispCnt;
extern CharacterParam gCharaParam[];
extern int gMotionModelID[];
extern signed char gStageClutTable[];
extern Model *GetModelData(int index);
extern void set_draw_model(DisplayModel *, Model *, Frame *, int);
/* This call site prepares f12 before the integer source argument. */
extern void GetRootTrans(float, void *, float *);
extern void InitFaceAnim(void *, int, void *);
extern DisplayModel *SetDispHorse(void *);
extern void dismount_horse(FrameUnit *);

static __inline__ CharacterParam *character_param(int index)
{
    return gCharaParam + index;
}

static __inline__ int find_model(int key)
{
    int i, index = 0;
    for (i = 0; i < 39 && gModelTable[i] != -1; i++) {
        if (gModelTable[i] == key) {
            index = i;
            break;
        }
    }
    return index;
}

static __inline__ void convert_model(int *model, int *palette, int stage)
{
    int i;
    switch (*model) {
    case 28: case 29: case 31: case 32:
    case 33: case 36: case 37: case 38:
        *palette = *palette % 3 + gStageClutTable[*palette / 3 + stage * 5] * 3;
        break;
    }
#if DW2_REGION >= DW2_REGION_EU
    *palette = *palette % 2 + *palette / 3 * 2;
#endif
    for (i = 0; i < 39 && gModelTable[i] != -1; i++) {
        if (gModelTable[i] == *model) {
            *model = i;
            break;
        }
    }
}

static __inline__ int find_motion(int key)
{
    int i, index = 0;
    for (i = 0; i < 24 && gMotionTable[i] != -1; i++) {
        if (gMotionTable[i] == key) {
            index = i;
            break;
        }
    }
    return index;
}

static __inline__ int face_kind(unsigned char model, unsigned char first, unsigned char last)
{
    int result;
    if ((unsigned int)(last - first) >= (unsigned char)(model - first))
        result = 2;
    else
        result = 4;
    return result;
}

DisplayModel *set_disp_model(FrameUnit *owner)
{
    float root[4];
    int model, palette;
    Frame *frame = &owner->frame;
    DisplayModel *draw;
    int i, free_slot;

    model = owner->bytes[0x26];
    palette = owner->bytes[0x27];
    if (gGameMode & 4)
        model = find_model(model);
    else
        convert_model(&model, &palette, maindata.stage);
    free_slot = gMaxDispCnt;
    i = 0;
    draw = gDData;
    for (; i < gMaxDispCnt; i++, draw++) {
        if (!draw->visible) {
            if (free_slot == gMaxDispCnt)
                free_slot = i;
        } else if (draw->frame == frame)
            break;
    }
    if (i >= gMaxDispCnt) {
        float height, base_height;
        int motion;
        if (free_slot == gMaxDispCnt)
            return 0;
        draw = gDData + free_slot;
        draw->visible = 1;
        draw->parts[2] = -1;
        draw->parts[3] = -1;
        draw->parts[1] = -1;
        draw->parts[0] = -1;
        draw->owner = owner;
        if (gGameMode & 4)
            draw->root_height = 1.0f;
        else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            /* Motion 26 uses gEventMotion and its own reference height.
               On x64 the frame's kind moved with its pointers. Reading
               the old byte sent motion 26 into the 24-entry model table. */
            if ((gGameMode & 0x12) == 2 && (frame->kind == 26 || owner->bytes[0x28] == 26)) {
#else
            if ((gGameMode & 0x12) == 2 && *((signed char *)owner + 0x1de) == 26) {
#endif
                height = character_param(owner->bytes[0x26])->height;
                base_height = 118.59f;
            } else {
                height = character_param(owner->bytes[0x26])->height;
                base_height = character_param(gMotionModelID[owner->bytes[0x28]])->height;
            }
            draw->root_height = height / base_height;
        }
        set_draw_model(draw, GetModelData(model), frame, palette * 4);
        draw->level = 0;
        if ((gGameMode & 0x12) != 2 && frame->current < 0.0f)
            frame->current = 0.0f;
        draw->interpolated = 0;
        {
            float time = frame->current;
            GetRootTrans(time, frame->motion_set, root);
        }
        {
            float sine, cosine;
            ee_vu0_sincos(frame->angle, &sine, &cosine);
            frame->z += root[2] * cosine - root[0] * sine;
            frame->x += root[2] * sine + root[0] * cosine;
        }
        motion = owner->bytes[0x28];
        if (!(gGameMode & 4) && maindata.stage == 5) {
            if (motion == 20)
                motion = 21;
            else if (motion == 22)
                motion = 23;
        }
        draw->motion_flags = (unsigned short)gMotionData[find_motion(motion)].flag;
    }
    frame->ride = (RideInfo *)draw;
    frame->active = 1;
    InitFaceAnim(draw->face, face_kind(owner->bytes[0x26], 28, 35), draw->model->face);
    if (frame->rider && !SetDispHorse(frame->rider)) {
        dismount_horse(owner);
        set_motion(0.0f, 0, frame);
    }
    return draw;
}
