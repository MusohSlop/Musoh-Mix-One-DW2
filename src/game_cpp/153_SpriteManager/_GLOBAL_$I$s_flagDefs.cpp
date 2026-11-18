/* SpriteManager.h: flag-cloth defaults object; its file-scope constructor is the
   _GLOBAL_$I$s_flagDefs static initializer. */
extern "C" void *memset(void *destination, int value, unsigned size);
extern float g_fPI;

struct Flags {
    int columns, rows;
    float width, height;
    float wind[3], rotation[3], position[3];
    Flags &Clear() { memset(this, 0, sizeof(*this)); return *this; }
    void SetDefaults()
    {
        columns = 18; rows = 10; width = 400; height = 320;
        wind[0] = 1100; wind[1] = -50;
        rotation[1] = -g_fPI / 36.0f; rotation[2] = g_fPI / 36.0f;
        position[0] = -120; position[1] = -260; position[2] = 280;
    }
    Flags() { Clear(); SetDefaults(); }
};

Flags s_flagDefs;
