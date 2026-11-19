enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_DPAD_SHIFT = 4,
    PAD_LEFT_STICK_DIRECTIONS = 0x0f,
    PAD_DIGITAL_BUTTONS = 16,
    PAD_ANALOG_DIRECTIONS = 8,
    PAD_PRESSURE_BUTTONS = 12
};

struct PadSample {
    unsigned char error, mode;
    unsigned short buttons;
    unsigned char analog[4], pressure[PAD_PRESSURE_BUTTONS], reserved[12];
};

struct PadRepeat {
    unsigned char digitalCount[PAD_DIGITAL_BUTTONS], digitalRepeat[PAD_DIGITAL_BUTTONS];
    unsigned char analogCount[PAD_ANALOG_DIRECTIONS], analogRepeat[PAD_ANALOG_DIRECTIONS];
};

struct PadWork {
    unsigned int padArea[64];
    struct PadRepeat repeat;
    struct PadSample samples[3], latest;
};

struct PadOutput {
    unsigned short held, pressed, repeated;
    unsigned char analogHeld, analogPressed, analogRepeated;
    unsigned char analog[PAD_ANALOG_DIRECTIONS], sticks[4], pressure[PAD_PRESSURE_BUTTONS];
};

extern unsigned g_ui32Repeat1st, g_ui32Repeat2nd;
extern int g_bSoftReset;
extern void SetAnalogData(void *, void *, struct PadWork *, struct PadOutput *);

void CheckPadDataSub(struct PadSample *current, struct PadSample *previous,
                     struct PadWork *work, struct PadOutput *out)
{
    unsigned short now, was, pressed, repeat;
    int held, i;

    for (i = 0; i < PAD_PRESSURE_BUTTONS; i++)
        out->pressure[i] = current->pressure[i];
    was = ~previous->buttons;
    now = ~current->buttons;
    pressed = now & ~was;
    if (!g_bSoftReset)
        g_bSoftReset = ((now & PAD_SELECT) && (pressed & PAD_START)) ||
                       ((pressed & PAD_SELECT) && (now & PAD_START));
    held = now & was;
    repeat = 0;
    for (i = 0; i < PAD_DIGITAL_BUTTONS; i++) {
        if ((held >> i) & 1) {
            if (work->repeat.digitalCount[i] < g_ui32Repeat1st) {
                if (++work->repeat.digitalCount[i] >= g_ui32Repeat1st)
                    repeat |= 1 << i;
            } else if (++work->repeat.digitalRepeat[i] >= g_ui32Repeat2nd) {
                work->repeat.digitalRepeat[i] = 0;
                repeat |= 1 << i;
            }
        } else {
            work->repeat.digitalCount[i] = 0;
            work->repeat.digitalRepeat[i] = 0;
        }
    }
    out->held = now;
    out->pressed |= pressed;
    repeat |= pressed;
    out->repeated |= repeat;
    SetAnalogData(current, previous, work, out);
    out->held |= (out->analogHeld & PAD_LEFT_STICK_DIRECTIONS) << PAD_DPAD_SHIFT;
    out->pressed |= (out->analogPressed & PAD_LEFT_STICK_DIRECTIONS) << PAD_DPAD_SHIFT;
    out->repeated |= (out->analogRepeated & PAD_LEFT_STICK_DIRECTIONS) << PAD_DPAD_SHIFT;
}
