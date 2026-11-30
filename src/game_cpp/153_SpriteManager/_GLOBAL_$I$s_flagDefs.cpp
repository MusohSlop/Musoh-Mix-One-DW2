/* SpriteManager.h: flag-cloth defaults. s_flagDefs is a const aggregate with a dynamic
   initializer; _GLOBAL_$I$s_flagDefs is its static initializer. store_constructor clears the
   object with memset and stores the nonzero fields straight into it (g_fPI is read as const, so
   the object is built in place rather than in a stack temporary). The stores keep the object's
   const flag, so in sched2 the ld ra / ld s1 restores wait two cycles on the last store and
   ld s0 is restored first. */
extern const float g_fPI;

struct Flags {
    int columns, rows;
    float width, height;
    float wind[3], rotation[3], position[3];
};

extern const Flags s_flagDefs;
const Flags s_flagDefs = { 18, 10, 400, 320, { 1100, -50 }, { 0, -g_fPI / 36.0f, g_fPI / 36.0f },
                           { -120, -260, 280 } };

#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: a modern compiler keeps the constant fields in this unit's own image of the object and stores only the two
   that need g_fPI at start-up. The PC link takes the object from the data unit instead: the PS2 image, which is
   all zeros, because GCC 2.9 stored every field at start-up. So the constant fields are stored here as well
   (seen as a flag of 0 x 0 points: the opening's cloth set-up read through a null pointer). */
static struct FlagDefsPc {
    FlagDefsPc()
    {
        static const float constant[13] = { 0, 0, 400, 320, 1100, -50, 0, 0, 0, 0, -120, -260, 280 };
        volatile Flags *d = const_cast<Flags *>(&s_flagDefs);
        volatile float *f = (volatile float *)d;
        d->columns = 18;
        d->rows = 10;
        for (int i = 2; i < 13; i++)
            if (i != 8 && i != 9)
                f[i] = constant[i];
    }
} s_flagDefsPc;
#endif
