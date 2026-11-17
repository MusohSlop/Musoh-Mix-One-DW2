struct PadSample {
    unsigned char error, mode;
    unsigned short buttons;
    unsigned char analog[4], pressure[12], padding[12];
};

struct PadWork {
    unsigned int padArea[64];
    unsigned char digitalCount[16], digitalRepeat[16];
    unsigned char analogCount[8], analogRepeat[8];
    struct PadSample samples[3], latest;
};

struct PadOutput {
    unsigned short held, pressed, repeated;
    unsigned char analogHeld, analogPressed, analogRepeated;
    unsigned char analog[8], sticks[4], pressure[12];
};

extern unsigned g_ui32Repeat1st, g_ui32Repeat2nd;
extern int g_bSoftReset;
extern void SetAnalogData(void *, void *, struct PadWork *, struct PadOutput *);

void CheckPadDataSub(struct PadSample *current, struct PadSample *previous,
                     struct PadWork *work, struct PadOutput *out)
{
    unsigned short now, was, pressed, repeat;
    int held, i;

    for (i = 0; i < 12; i++)
        out->pressure[i] = current->pressure[i];
    was = ~previous->buttons;
    now = ~current->buttons;
    pressed = now & ~was;
    if (!g_bSoftReset)
        g_bSoftReset = (now & 1) && ((pressed & 8) || ((pressed & 1) && (now & 8)));
    held = now & was;
    repeat = 0;
    for (i = 0; i < 16; i++) {
        if ((held >> i) & 1) {
            if (work->digitalCount[i] < g_ui32Repeat1st) {
                if (++work->digitalCount[i] >= g_ui32Repeat1st)
                    repeat |= 1 << i;
            } else if (++work->digitalRepeat[i] >= g_ui32Repeat2nd) {
                work->digitalRepeat[i] = 0;
                repeat |= 1 << i;
            }
        } else {
            work->digitalCount[i] = 0;
            work->digitalRepeat[i] = 0;
        }
    }
    out->held = now;
    out->pressed |= pressed;
    out->repeated |= repeat | pressed;
    SetAnalogData(current, previous, work, out);
    out->held |= (out->analogHeld & 15) << 4;
    out->pressed |= (out->analogPressed & 15) << 4;
    out->repeated |= (out->analogRepeated & 15) << 4;
}
