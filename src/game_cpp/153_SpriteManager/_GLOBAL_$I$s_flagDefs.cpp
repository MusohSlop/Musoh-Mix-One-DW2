/* SpriteManager.h: flag-cloth defaults object; its file-scope constructor is the
   _GLOBAL_$I$s_flagDefs static initializer. */
extern "C" void *memset(void *destination, int value, unsigned size);
extern float g_fPI;

struct Flags {
    int columns, rows;
    float width, height, depth, y, pad0, pad1, minAngle, maxAngle, xmin, ymin, xmax;
    Flags &Clear() { memset(this, 0, sizeof(*this)); return *this; }
    void SetDefaults()
    {
        columns = 18; rows = 10; width = 400; height = 320; depth = 1100; y = -50;
        minAngle = -g_fPI / 36.0f; maxAngle = g_fPI / 36.0f;
        xmin = -120; ymin = -260; xmax = 280;
    }
    Flags() { Clear(); SetDefaults(); }
};

Flags s_flagDefs;
