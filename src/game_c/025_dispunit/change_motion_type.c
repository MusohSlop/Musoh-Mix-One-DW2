typedef unsigned int U;
typedef struct Motion { short count, flag; char *data, *moves, *attacks; } Motion;
typedef struct DispUnit {
    char pad0[0x20];
    char *frames;
    U *frame;
    char *attacks;
    char pad1[8];
    int position;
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
extern Motion gHorseMotion, gEventMotion, gMotionData[];
extern int gMotionTable[];
extern U gGameMode;
extern unsigned char maindata[];
extern int rand(void);
extern void revise_motion_pos(int);

void change_motion_type(DispUnit *unit, int type)
{
    Motion *motion;
    char *moves;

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
    if (unit->moving && !(*unit->frame & 0x800000))
        revise_motion_pos(unit->position);
    {
        unsigned short count = motion->count;
        char *attacks = motion->attacks;
        moves = motion->moves;
        unit->frames = moves;
        unit->frameCount = count;
        unit->attacks = attacks;
        unit->frame = (U *)(moves + unit->motionIndex * 16);
    }
}
