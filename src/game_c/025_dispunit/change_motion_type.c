typedef unsigned int U;
/* MotionEntry and Animation follow the established TU021 frame layout. */
typedef struct MotionEntry { U flags; char pad[12]; } MotionEntry;
typedef struct Animation Animation;
typedef struct RideInfo RideInfo;
typedef struct Motion { short count, flag; char *data; MotionEntry *moves; Animation *attacks; } Motion;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DispUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad0[0x20];
    MotionEntry *frames;
    MotionEntry *frame;
    Animation *attacks;
    char pad1[0]; void *dw2_p2c[2];
    RideInfo *position;
    char pad2[0]; void *dw2_p38;
    short motionIndex;
    char pad3[2]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad3_40[128]; void *dw2_pc0[3]; char dw2_pad3_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad3_d0[188];
    unsigned short frameCount;
    signed char motionType;
    char pad4;
    unsigned char moving;
    char pad5[2];
    unsigned char variant;
} DispUnit;
#else
typedef struct DispUnit {
    char pad0[0x20];
    MotionEntry *frames;
    MotionEntry *frame;
    Animation *attacks;
    char pad1[8];
    RideInfo *position;
    char pad2[4];
    short motionIndex;
    char pad3[0x18c - 0x3e];
    unsigned short frameCount;
    signed char motionType;
    char pad4;
    unsigned char moving;
    char pad5[2];
    unsigned char variant;
} DispUnit;
#endif
extern Motion gHorseMotion, gEventMotion, gMotionData[];
extern int gMotionTable[];
extern U gGameMode;
extern unsigned char maindata[];
extern int rand(void);
extern void revise_motion_pos(RideInfo *);

void change_motion_type(DispUnit *unit, int type)
{
    Motion *motion;
    MotionEntry *moves;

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

        if (!(gGameMode & 4) && maindata[0x3e91] == 5)
        {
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
    if (unit->moving && !(unit->frame->flags & 0x800000))
        revise_motion_pos(unit->position);
    {
        unsigned short count = motion->count;
        Animation *attacks = motion->attacks;
        moves = motion->moves;
        unit->frames = moves;
        unit->attacks = attacks;
        unit->frame = moves + unit->motionIndex;
        unit->frameCount = count;
    }
}
