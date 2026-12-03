typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's pobj pointer at 0x08 named (general_object_clip2's Gobject) */
typedef struct GObject { void *prev; struct GObject *next; void *dw2_pobj; u8 pad[15]; u8 group; } GObject;
#else
typedef struct GObject { void *prev; struct GObject *next; u8 pad[19]; u8 group; } GObject;
#endif
extern void *g_pFalls;
extern GObject *pGobjHead;
extern GObject *g_pFireGObjTable[192];
extern u8 g_achFireEffectType[192];
extern signed char GetFireTypeKanto(GObject *);
extern void InitEvFireGObjectTent(GObject *, signed char);

void start_event_fire_tent(int group)
{
    GObject *g;
    GObject **slot, **free_slot;
    signed char type;
    int free_index, remaining;

    if (!g_pFalls) return;
    for (g = pGobjHead; g; g = g->next) {
        if (g->group != group) continue;
        type = GetFireTypeKanto(g);
        if (type < 0) continue;
        slot = g_pFireGObjTable; free_slot = 0; free_index = 0;
        for (remaining = 192; remaining > 0; --remaining, ++slot) {
            if (*slot == g) goto registered;
            if (!free_slot && !*slot) { free_slot = slot; free_index = 192 - remaining; }
        }
        if (free_slot) { *free_slot = g; g_achFireEffectType[free_index] = type; }
registered:
        InitEvFireGObjectTent(g, type);
    }
}
