enum {
    PAD_PORTS = 2,
    PAD_DIGITAL_BUTTONS = 16,
    PAD_ANALOG_DIRECTIONS = 8,
    PAD_STICK_AXES = 4,
    PAD_PRESSURE_BUTTONS = 12,
    PAD_SAVED_SAMPLES = 3,
    PAD_STICK_CENTER = 127,
    PAD_SAMPLE_INVALID = 255
};

typedef struct {
    unsigned short held, pressed, repeated;
    unsigned char analogHeld, analogPressed, analogRepeated;
    unsigned char analog[PAD_ANALOG_DIRECTIONS], sticks[PAD_STICK_AXES];
    unsigned char pressure[PAD_PRESSURE_BUTTONS];
} PadOutput;

typedef struct {
    unsigned char error, mode;
    unsigned short buttons;
    unsigned char analog[PAD_STICK_AXES], pressure[PAD_PRESSURE_BUTTONS], reserved[12];
} PadSample;

typedef struct {
    unsigned char digitalCount[PAD_DIGITAL_BUTTONS], digitalRepeat[PAD_DIGITAL_BUTTONS];
    unsigned char analogCount[PAD_ANALOG_DIRECTIONS], analogRepeat[PAD_ANALOG_DIRECTIONS];
} PadRepeat;

typedef struct {
    unsigned int padArea[64];
    PadRepeat repeat;
    PadSample samples[PAD_SAVED_SAMPLES], latest;
} PadWork;

extern PadOutput g_aPadData[PAD_PORTS];
extern PadWork g_aPadWorkData[PAD_PORTS];
extern unsigned int g_ui32Repeat1st, g_ui32Repeat2nd;
extern int g_bSoftReset;

static inline void ClearOutput(PadOutput *out)
{
    int i;

    out->held = 0;
    out->pressed = 0;
    out->repeated = 0;
    out->analogHeld = 0;
    out->analogPressed = 0;
    out->analogRepeated = 0;
    for (i = 0; i < PAD_ANALOG_DIRECTIONS; i++)
        out->analog[i] = 0;
    for (i = 0; i < PAD_STICK_AXES; i++)
        out->sticks[i] = PAD_STICK_CENTER;
    for (i = 0; i < PAD_PRESSURE_BUTTONS; i++)
        out->pressure[i] = 0;
}

static inline void InitWork(PadWork *work)
{
    unsigned int i;

    for (i = 0; i < PAD_DIGITAL_BUTTONS; i++) {
        work->repeat.digitalCount[i] = 0;
        work->repeat.digitalRepeat[i] = 0;
    }
    for (i = 0; i < PAD_ANALOG_DIRECTIONS; i++) {
        work->repeat.analogCount[i] = 0;
        work->repeat.analogRepeat[i] = 0;
    }
    for (i = 0; i < PAD_SAVED_SAMPLES; i++)
        work->samples[i].error = PAD_SAMPLE_INVALID;
    work->latest.error = PAD_SAMPLE_INVALID;
}

/* The inlined body of the exact SetPadRepeatVCount of this file. */
static inline void SetRepeatVCount(unsigned int first, unsigned int second)
{
    int port, i;

    g_ui32Repeat1st = first;
    g_ui32Repeat2nd = second;
    for (port = 0; port < PAD_PORTS; port++) {
        PadWork *work = &g_aPadWorkData[port];

        for (i = 0; i < PAD_DIGITAL_BUTTONS; i++) {
            work->repeat.digitalCount[i] = 0;
            work->repeat.digitalRepeat[i] = 0;
        }
        for (i = 0; i < PAD_ANALOG_DIRECTIONS; i++) {
            work->repeat.analogCount[i] = 0;
            work->repeat.analogRepeat[i] = 0;
        }
    }
}

static inline void ClearOutputs(void)
{
    unsigned int port;

    for (port = 0; port < PAD_PORTS; port++)
        ClearOutput(&g_aPadData[port]);
}

static inline void InitWorks(void)
{
    unsigned int port;

    for (port = 0; port < PAD_PORTS; port++)
        InitWork(&g_aPadWorkData[port]);
}

void PadFlush(void)
{
    ClearOutputs();
    g_bSoftReset = 0;
    InitWorks();
    SetRepeatVCount(g_ui32Repeat1st, g_ui32Repeat2nd);
}
