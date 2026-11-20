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
