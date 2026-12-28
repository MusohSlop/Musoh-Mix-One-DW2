/* Load a real display slot for a scripted officer. On a 64-bit PC the
   frame's kind is no longer at the PS2 byte offset. No disc data needed. */
#include <assert.h>
#include "../../src/game_c/025_dispunit/set_disp_model.c"

static Model model;
static DisplayModel slot;
DisplayModel *gDData = &slot;
int gGameMode, gMaxDispCnt = 1;
FrameMainData maindata;
CharacterParam gCharaParam[2] = {{ .height = 118.59f }, { .height = 59.295f }};
/* Pad the real 24-entry table with a sentinel. Looking up motion 26
   would produce the wrong scale without reading outside the fixture. */
int gMotionModelID[27] = { [0] = 1, [26] = 1 };
int gModelTable[40] = {0, -1}, gMotionTable[24] = {0, -1};
Motion gMotionData[24];
signed char gStageClutTable[5];

Model *GetModelData(int index) { assert(index == 0); return &model; }
void set_draw_model(DisplayModel *d, Model *m, Frame *f, int palette)
{
    d->frame = f;
    d->model = m;
}
void GetRootTrans(float time, void *motion, float *root)
{
    root[0] = root[1] = root[2] = root[3] = 0;
}
void dw2m_sincos(float angle, float *s, float *c) { *s = 0; *c = 1; }
void InitFaceAnim(void *face, int kind, void *data) {}
DisplayModel *SetDispHorse(void *rider) { assert(0); return 0; }
void dismount_horse(FrameUnit *owner) { assert(0); }
void set_motion(float blend, int motion, Frame *frame) { assert(0); }

static void check_scale(int mode, int kind, int motion, float expected)
{
    FrameUnit owner = {0};
    owner.frame.kind = kind;
    owner.bytes[0x28] = motion;
    gGameMode = mode;
    slot = (DisplayModel){0};
    assert(set_disp_model(&owner) == &slot);
    assert(slot.root_height == expected);
    assert(owner.frame.active && slot.visible && slot.owner == &owner);
}

int main(void)
{
    check_scale(2, 26, 26, 1);
    check_scale(2, 26, 0, 1);
    check_scale(2, 0, 26, 1);
    check_scale(2, 0, 0, 2);
    check_scale(0x12, 26, 0, 2);
    check_scale(0, 0, 0, 2);
    return 0;
}
