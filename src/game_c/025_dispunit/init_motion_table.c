#include "region.h"
typedef unsigned int U;
/* Stream layouts are shared with the established TU021 motion state. */
typedef struct MotionEntry { U flags; char pad[12]; } MotionEntry;
typedef struct Animation Animation;
typedef struct Motion { unsigned short count; short flag; char *data; MotionEntry *moves; Animation *attacks; } Motion;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DispUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    long long pad0;
    float scale;
    char pad1[0x14];
    MotionEntry *frames;
    MotionEntry *frame;
    Animation *attacks;
    char pad2[0]; void *dw2_p2c[4];
    short motionIndex;
    char pad3[2];
    char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float coord[4];
    float pos[4];
    char pad4[0x60];
    void *work0;
    void *work1;
    char pad5[0]; void *dw2_pc8; char dw2_pad5_cc[4];
    char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char buf0[0x40];
    char buf1[0x40];
    float pos0[4];
    float pos1[4];
    char ground[0x10];
    float height[3];
    unsigned short frameCount;
    signed char motionType;
    char pad6[4];
    unsigned char variant;
    char pad7[24]; void *dw2_p1ac; char dw2_pad7_1b0[28]; void *dw2_p1cc;
    float coord0[4];
    float coord1[4];
} DispUnit;
#else
typedef struct DispUnit {
    long long pad0;
    float scale;
    char pad1[0x14];
    MotionEntry *frames;
    MotionEntry *frame;
    Animation *attacks;
    char pad2[0x10];
    short motionIndex;
    char pad3[2];
    float coord[4];
    float pos[4];
    char pad4[0x60];
    void *work0;
    void *work1;
    char pad5[8];
    char buf0[0x40];
    char buf1[0x40];
    float pos0[4];
    float pos1[4];
    char ground[0x10];
    float height[3];
    unsigned short frameCount;
    signed char motionType;
    char pad6[4];
    unsigned char variant;
    char pad7[0x3c];
    float coord0[4];
    float coord1[4];
} DispUnit;
#endif
extern DispUnit gInitMotTblData;
extern Motion gHorseMotion, gEventMotion, gMotionData[];
extern int gMotionTable[];
extern U gGameMode;
extern struct MotionScenarioState {
    unsigned char prefix[0x3e91];
    unsigned char scenario;
} maindata;
extern int rand(void);
extern void GsInitCoordinate2(void *, void *);
extern float get_height2(float *, void *, void *, int);
extern void set_motion(float, int, DispUnit *);

void init_motion_table(DispUnit *unit, int type)
{
    Motion *motion;
    const unsigned char *scenario;
    char work[16];
    /* FAKEMATCH: one temp shared by the scenario constant and the late gGameMode read is a global
       pseudo, so local-alloc gives the scenario byte v1 and global-alloc gives the 5 a0. */
    U t;

    gInitMotTblData.coord[1] = unit->coord[1];
    gInitMotTblData.pos[0] = unit->pos[0];
    gInitMotTblData.pos[1] = unit->pos[1];
    gInitMotTblData.pos[2] = unit->pos[2];
    gInitMotTblData.pos[3] = unit->pos[3];
    unit->height[2] = unit->height[1] = unit->height[0] = unit->pos[1];
    *unit = gInitMotTblData;
    GsInitCoordinate2(0, unit->coord);
    unit->work0 = unit->buf0;
    scenario = &maindata.scenario;
    unit->work1 = unit->buf1;
    unit->coord1[0] = unit->coord[0];
    unit->coord1[1] = unit->coord[1];
    unit->coord1[2] = unit->coord[2];
    unit->coord1[3] = unit->coord[3];
    unit->coord0[0] = unit->coord[0];
    unit->coord0[1] = unit->coord[1];
    unit->coord0[2] = unit->coord[2];
    unit->coord0[3] = unit->coord[3];
    unit->motionType = type;
    if (type == -1) {
        unit->variant = 0;
        motion = &gHorseMotion;
    } else if (type == 26) {
        unit->variant = 0;
        motion = &gEventMotion;
    } else {
        int key = type;
        int i, index;

        /* FAKEMATCH: shared temp t (see its declaration). */
        if (!(gGameMode & 4) && *scenario == (t = 5)) {
            key = 21;
            if (type != 20) key = (type == 22) ? 23 : type;
        }
        index = 0;
        for (i = 0; i < 24 && gMotionTable[i] != -1; i++) {
            if (gMotionTable[i] == key) {
                index = i;
                break;
            }
        }
        motion = &gMotionData[index];
        unit->variant = rand() % 4;
        if (unit->variant)
            unit->variant += 119;
    }
    {
        MotionEntry *moves = motion->moves;
        Animation *attacks = motion->attacks;
        unit->frames = moves;
        unit->attacks = attacks;
    }
    /* FAKEMATCH: shared temp t (see its declaration). */
    t = gGameMode;
    if (t & 4)
        unit->pos[1] = 0.0f;
    else if ((t & 0x12) == 2)
        unit->pos[1] = get_height2(unit->pos, unit->ground, work, 1);
    else
        unit->pos[1] = get_height2(unit->pos, unit->ground, work, 0);
    {
        int v;
        unsigned short count;
        v = unit->motionIndex = unit->variant;
        unit->pos0[0] = unit->pos[0];
        unit->pos0[1] = unit->pos[1];
        unit->pos0[2] = unit->pos[2];
        unit->pos0[3] = unit->pos[3];
        unit->pos1[0] = unit->pos[0];
        unit->pos1[1] = unit->pos[1];
        unit->pos1[2] = unit->pos[2];
        unit->pos1[3] = unit->pos[3];
        unit->height[2] = unit->height[1] = unit->height[0] = unit->pos[1];
        unit->frame = unit->frames + v;
#if DW2_PAL
        unit->scale = 1.2f;
#else
        unit->scale = 1.0f;
#endif
        count = motion->count;
        unit->frameCount = count;
        if (v < (short)count)
            set_motion(0.0f, v, unit);
    }
}
