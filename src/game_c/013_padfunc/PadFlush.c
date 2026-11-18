enum {
    PAD_PORTS = 2,
    PAD_DIGITAL_BUTTONS = 16,
    PAD_ANALOG_DIRECTIONS = 8,
    PAD_STICK_AXES = 4,
    PAD_PRESSURE_BUTTONS = 12,
    PAD_SAVED_SAMPLES = 3,
    PAD_STICK_CENTER = 127,
    PAD_SAMPLE_INVALID = 255,
    PAD_OUTPUT_ANALOG_OFFSET = 3 * sizeof(unsigned short) + 3 * sizeof(unsigned char)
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
extern int g_bSoftReset;

static __inline__ void InvalidateWork(PadWork *work)
{
    unsigned int j;

    for (j = 0; j < PAD_DIGITAL_BUTTONS; j++) {
        work->repeat.digitalCount[j] = 0;
        work->repeat.digitalRepeat[j] = 0;
    }
    for (j = 0; j < PAD_ANALOG_DIRECTIONS; j++) {
        work->repeat.analogCount[j] = 0;
        work->repeat.analogRepeat[j] = 0;
    }
    for (j = 0; j < PAD_SAVED_SAMPLES; j++)
        work->samples[j].error = PAD_SAMPLE_INVALID;
    work->latest.error = PAD_SAMPLE_INVALID;
}

void PadFlush(void)
{
    unsigned int port, i;

    for (port = 0; port < PAD_PORTS; port++) {
        PadOutput *out = &g_aPadData[port];
        /* Use the whole record for the descending byte cursors. */
        unsigned char *bytes = (unsigned char *)out;
        unsigned char *p, *pressure;
        int k;

        out->held = 0;
        out->pressed = 0;
        out->repeated = 0;
        out->analogHeld = 0;
        out->analogPressed = 0;
        out->analogRepeated = 0;
        p = bytes + PAD_OUTPUT_ANALOG_OFFSET + PAD_ANALOG_DIRECTIONS - 1;
        for (k = PAD_ANALOG_DIRECTIONS - 1; k >= 0; k--, p--)
            *p = 0;
        pressure = bytes + PAD_OUTPUT_ANALOG_OFFSET + PAD_ANALOG_DIRECTIONS + PAD_STICK_AXES;
        {
            unsigned char neutral = PAD_STICK_CENTER;

            p = bytes + PAD_OUTPUT_ANALOG_OFFSET + PAD_ANALOG_DIRECTIONS + PAD_STICK_AXES - 1;
            for (k = PAD_STICK_AXES - 1; k >= 0; k--, p--)
                *p = neutral;
        }
        pressure += PAD_PRESSURE_BUTTONS - 1;
        for (k = PAD_PRESSURE_BUTTONS - 1; k >= 0; k--, pressure--)
            *pressure = 0;
    }
    g_bSoftReset = 0;
    for (i = 0; i < PAD_PORTS; i++)
        InvalidateWork(&g_aPadWorkData[i]);
    {
        PadWork *rows = g_aPadWorkData;
        int stride = sizeof(*rows);
        int port, k;

        for (port = 0; port < PAD_PORTS; port++) {
            int offset = port * stride;
            PadWork *work = (PadWork *)((unsigned char *)rows + offset);

            for (k = 0; k < PAD_DIGITAL_BUTTONS; k++) {
                work->repeat.digitalCount[k] = 0;
                work->repeat.digitalRepeat[k] = 0;
            }
            for (k = 0; k < PAD_ANALOG_DIRECTIONS; k++) {
                work->repeat.analogCount[k] = 0;
                work->repeat.analogRepeat[k] = 0;
            }
        }
    }
}
