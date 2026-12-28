/* Modifications for the PC build. The menu changes preferences, the game
   reads resolved flags, and dw2_mods_tick applies changes to game tables. */
#include "pc_mod_settings.h"
#include "mods.h"                  /* DW2_NOFOG_FAR */

int open(const char *path, int flags, ...);
int read(int fd, void *buf, __SIZE_TYPE__ n);
int write(int fd, const void *buf, __SIZE_TYPE__ n);
int close(int fd);
char *getenv(const char *name);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
void dw2_log(const char *a, const char *b);

int dw2_mods[DW2_MOD_COUNT] = { [MOD_FOG_PERCENT] = 100 };
int dw2_mod_sparks;                 /* set_damage0, while it makes a hit's effects: HIT SPARKS FOR EVERYONE is on */
static int preferred[DW2_PREF_COUNT] = { [MOD_FOG_PERCENT] = 100 };
static const char *const mod_name[DW2_PREF_COUNT] = { DW2_MOD_NAMES };

static void mods_path(char *out, unsigned int size)
{
    const char *root = getenv("DW2_SAVES");
    snprintf(out, size, "%s/modifications.ini", root ? root : "saves/card1");
}

static int same(const char *a, const char *b, int n)
{
    int i;
    for (i = 0; i < n; i++)
        if (a[i] != b[i])
            return 0;
    return b[n] == 0;
}

/* A preset owns only the changes it fully supplies. Very Hard sets the
   first of the two rank checks, so Higher AI stays editable in that case.
   Always consult the stored choices, never a previous effective value. */
int dw2_mods_lock(int id)
{
    int ai = preferred[MOD_AGGRESSIVE_AI], hard = preferred[MOD_VERY_HARD];
    switch (id) {
    case MOD_NO_MODEL_CULL:
        if (preferred[MOD_UNIT_PERCENT] == 100) return DW2_MOD_ALL_UNITS;
        break;
    case MOD_MINIMAP_OFFICERS:
        if (preferred[MOD_NO_HUD]) return DW2_MOD_HIDDEN_MAP;
        break;
    case MOD_HIGHER_AI:
    case MOD_ANTI_AIR_FIX:
        if (ai) return DW2_MOD_AGGRESSIVE;
        break;
    case MOD_SCALING_OVERRIDE:
    case MOD_BETTER_ARCHERS:
    case MOD_FULL_STRINGS:
        if (ai && hard) return DW2_MOD_BOTH_PRESETS;
        if (ai) return DW2_MOD_AGGRESSIVE;
        if (hard) return DW2_MOD_VERY_HARD;
        break;
    }
    return DW2_MOD_EDITABLE;
}

/* Resolve once per edit or load. Keep the hot game paths as array reads. */
static void apply_settings(void)
{
    int id;
    for (id = 0; id < DW2_PREF_COUNT; ++id) {
        switch (dw2_mods_lock(id)) {
        case DW2_MOD_EDITABLE: dw2_mods[id] = preferred[id]; break;
        case DW2_MOD_ALL_UNITS:
        case DW2_MOD_HIDDEN_MAP: dw2_mods[id] = 0; break;
        default: dw2_mods[id] = 1; break;
        }
    }
    MOD(CPU_JUGGLE) = MOD(JUGGLE_HEIGHT) == DW2_JUGGLE_CPU;
    MOD(PLAYER_JUGGLE) = MOD(JUGGLE_HEIGHT) == DW2_JUGGLE_PLAYER;
    MOD(NO_MEET_EVENTS) = MOD(OFFICER_EVENTS) == DW2_EVENTS_OFF;
    MOD(NO_ITEM_USE) = MOD(RECOVERY_ITEMS) == DW2_ITEMS_NONE;
    MOD(ALLY_HEALTHBARS) = MOD(NAME_DISPLAY) == DW2_NAMES_ALLIES || MOD(NAME_DISPLAY) == DW2_NAMES_BOTH;
}

static int setting_value(int id, int v)
{
    if (v < 0) return 0;
    switch (id) {
    case MOD_UNIT_PERCENT:
    case MOD_FOG_PERCENT: return v > 100 ? 100 : v;
    case MOD_JUGGLE_HEIGHT: return v <= DW2_JUGGLE_PLAYER ? v : DW2_JUGGLE_NORMAL;
    case MOD_OFFICER_EVENTS: return v <= DW2_EVENTS_OFF ? v : DW2_EVENTS_NORMAL;
    case MOD_RECOVERY_ITEMS: return v <= DW2_ITEMS_NONE ? v : DW2_ITEMS_NORMAL;
    case MOD_NAME_DISPLAY: return v <= DW2_NAMES_BOTH ? v : DW2_NAMES_NORMAL;
    case MOD_BODYGUARD_WEAPON: return v <= DW2_MATCH_PLAYER ? v : 0;
    case MOD_WEATHER:
    case MOD_PLAY_AS:
    case MOD_GUARD_MODEL: return v;
    default: return v != 0;
    }
}

int dw2_mods_set(int id, int value)
{
    if ((unsigned)id >= DW2_PREF_COUNT || dw2_mods_lock(id)) return 0;
    value = setting_value(id, value);
    if (preferred[id] == value) return 0;
    preferred[id] = value;
    apply_settings();
    return 1;
}

/* Read both generations of switches. A new key wins even when it is zero,
   regardless of line order. Aspect ratio always comes from Graphics. */
typedef struct {
    int all, more, clear, far, cpu, player, guard, match, hide, hejin;
    int rebalance, no_items, names, allies;
} LegacyMods;

static void legacy_value(LegacyMods *old, const char *key, int len, int v)
{
    if (same(key, "all_units", len)) old->all = v;
    else if (same(key, "max_units", len)) old->more = v;
    else if (same(key, "no_fog", len)) old->clear = v;
    else if (same(key, "draw_distance", len)) old->far = v;
    else if (same(key, "cpu_juggle", len)) old->cpu = v;
    else if (same(key, "player_juggle", len)) old->player = v;
    else if (same(key, "guard_motion", len)) old->guard = v;
    else if (same(key, "guard_same_motion", len)) old->match = v;
    else if (same(key, "no_meet_events", len)) old->hide = v;
    else if (same(key, "he_jin_event", len)) old->hejin = v;
    else if (same(key, "cpu_inventory", len)) old->rebalance = v;
    else if (same(key, "no_item_use", len)) old->no_items = v;
    else if (same(key, "name_life", len)) old->names = v;
    else if (same(key, "ally_healthbars", len)) old->allies = v;
}

static void migrate(const LegacyMods *old, const unsigned char *seen)
{
    if (!seen[MOD_UNIT_PERCENT])
        preferred[MOD_UNIT_PERCENT] = old->all ? 100 : old->more ? 1 : 0;
    if (!seen[MOD_FOG_PERCENT])
        preferred[MOD_FOG_PERCENT] = old->clear ? 0 : old->far ? 44 : 100;
    if (!seen[MOD_JUGGLE_HEIGHT])
        preferred[MOD_JUGGLE_HEIGHT] = old->player ? DW2_JUGGLE_PLAYER : old->cpu ? DW2_JUGGLE_CPU : DW2_JUGGLE_NORMAL;
    if (!seen[MOD_BODYGUARD_WEAPON])
        preferred[MOD_BODYGUARD_WEAPON] = old->guard > 0 && old->guard < DW2_MATCH_PLAYER ?
            old->guard : old->match ? DW2_MATCH_PLAYER : 0;
    if (!seen[MOD_OFFICER_EVENTS])
        preferred[MOD_OFFICER_EVENTS] = old->hide ? DW2_EVENTS_OFF : old->hejin ? DW2_EVENTS_HE_JIN : DW2_EVENTS_NORMAL;
    if (!seen[MOD_RECOVERY_ITEMS])
        preferred[MOD_RECOVERY_ITEMS] = old->no_items ? DW2_ITEMS_NONE :
            old->rebalance ? DW2_ITEMS_REBALANCED : DW2_ITEMS_NORMAL;
    if (!seen[MOD_NAME_DISPLAY])
        preferred[MOD_NAME_DISPLAY] = old->names ? (old->allies ? DW2_NAMES_BOTH : DW2_NAMES_ALWAYS) :
            (old->allies ? DW2_NAMES_ALLIES : DW2_NAMES_NORMAL);
}

void dw2_mods_load(void)
{
    static char buf[8192];
    char path[600];
    int fd, n, i, k;
    LegacyMods old = {0};
    unsigned char seen[DW2_PREF_COUNT] = {0};
    mods_path(path, sizeof path);
    fd = open(path, 0);
    if (fd < 0)
        return;
    n = read(fd, buf, sizeof buf - 1);
    close(fd);
    if (n <= 0)
        return;
    buf[n] = 0;
    for (k = 0; k < DW2_PREF_COUNT; ++k) preferred[k] = 0;
    for (i = 0; i < n;) {
        int start = i, eq = -1, v = 0, neg = 0;
        while (i < n && buf[i] != '\n' && buf[i] != '\r') {
            if (buf[i] == '=' && eq < 0)
                eq = i;
            i++;
        }
        if (eq > start && buf[start] != ';') {
            int len = eq - start, j = eq + 1, digits;
            const char *key = buf + start;
            if (j < i && buf[j] == '-') { neg = 1; j++; }
            digits = j;
            for (; j < i && buf[j] >= '0' && buf[j] <= '9'; j++) {
                int d = buf[j] - '0';
                v = v > (__INT_MAX__ - d) / 10 ? __INT_MAX__ : v * 10 + d;
            }
            if (j > digits) {
                for (k = 0; k < DW2_PREF_COUNT; ++k)
                    if (same(key, mod_name[k], len)) {
                        preferred[k] = setting_value(k, neg ? -v : v);
                        seen[k] = 1;
                        break;
                    }
                if (k == DW2_PREF_COUNT)
                    legacy_value(&old, key, len, neg ? 0 : v);
            }
        }
        while (i < n && (buf[i] == '\n' || buf[i] == '\r'))
            i++;
    }
    migrate(&old, seen);
    apply_settings();
}

void dw2_mods_save(void)
{
    static char buf[8192];
    char path[600];
    int fd, k, n = 0;
    n += snprintf(buf + n, sizeof buf - n, "; Dynasty Warriors 2 Modifications. Original settings use unit_percent=0 and fog_percent=100.\r\n");
    for (k = 0; k < DW2_PREF_COUNT && n < (int)sizeof buf - 80; k++)
        n += snprintf(buf + n, sizeof buf - n, "%s=%d\r\n", mod_name[k], preferred[k]);
    mods_path(path, sizeof path);
    fd = open(path, 0x241, 0644);               /* O_WRONLY | O_CREAT | O_TRUNC */
    if (fd < 0) {
        dw2_log("modifications: cannot write ", path);
        return;
    }
    write(fd, buf, (unsigned int)n);
    close(fd);
}

/* ---------------------------------------------------------------- the game's tables

   The cheat file's codes for these write their words into the running game at every vertical blank, and so
   does this: while a modification is on its words are held in the table (the game may write there itself),
   and when it goes off the table gets back what it held when the modification came on. The tables, by the
   names the game's data has (their US addresses in brackets):

     gMaxDispCnt [3e1cfc]            display slots to scan (the percentage is applied in SortDispList)
     MKNJ_NameDisp [3e2818]          the Name/Life switch of the L2 button: on
     gAtkDataInvolve + 5 [33b025]    the damage of being knocked over by a body: none
     TitleWorldTimer [3e2f70]        the title screen's count toward the movie, demo and opening: held at 0
     scenario_data [36eb85 ..]       the Yellow Turban Rebellion's meeting with He Jin
     unit_data_table [341e96 ..]     the officers' item (the last byte of an entry), 123 of them
     gstatus + 0x10a, + 0x121        the pad's functions: L2 walks as the computer does, R3 is Name/Life
     mem_lev_to + 10, + 11 [368d4a]  the model and the moves of a bodyguard of the highest rank
     gAtkDataArrow + 9 [368629]      an arrow's damage (VERY HARD)                                              */
#include "pc_mods_data.h"
void *memcpy(void *dst, const void *src, __SIZE_TYPE__ n);
extern int gMaxDispCnt, MKNJ_NameDisp, TitleWorldTimer;
extern int dw2_disp_more;                  /* disp_slots.c: slots beyond the PS2's 28 */
extern void *movie_abortfunc[1];
int movie_skip_key(void);
extern unsigned char gAtkDataInvolve[], scenario_data[], unit_data_table[], gstatus[], mem_lev_to[], gMotionTable[],
                     gAtkDataArrow[];

typedef struct { unsigned char was[sizeof(void *)]; char held; } Kept;     /* (a pointer at most) */

/* `n` bytes at `at`: `bytes` while `on`, and what was there before when that ends */
static void hold(int on, void *at, const void *bytes, int n, Kept *k)
{
    if (on) {
        if (!k->held) {
            memcpy(k->was, at, (unsigned int)n);
            k->held = 1;
        }
        memcpy(at, bytes, (unsigned int)n);
    } else if (k->held) {
        memcpy(at, k->was, (unsigned int)n);
        k->held = 0;
    }
}

static void hold_byte(int on, unsigned char *at, int value, Kept *k)
{
    unsigned char b = (unsigned char)value;
    hold(on, at, &b, 1, k);
}

/* The stage, weather and events own the base range. Draw at a fraction of
   that fog, in reciprocal depth (the coordinate used by stage_calc_fog_fab).
   A linear blend in world units would hide almost all fog throughout most of
   the slider. At zero the alpha is constant and both clip planes reach beyond
   the far corner. At 100 the unmodified ranges and alpha pass through. */
extern float Fog_inf[6];          /* min and max alpha, near and far depth, base and scale */
extern float Far_plus;            /* stage clip distance beyond 5000 */
float dw2_mod_view_far = 12000.0f;
static struct {
    float near_z, far_z, plus;
    float drawn_near, drawn_far;
    int held, percent;
} fog;

static float fog_depth(float stage, float clear, int percent)
{
    if (!percent) return clear;
    return stage * clear / (stage + (clear - stage) * (percent * 0.01f));
}

/* Weather effects read, adjust and reapply the range. They must never
   start from an already extended value. */
void dw2_mod_fog_read(float *near_z, float *far_z)
{
    *near_z = fog.held ? fog.near_z : Fog_inf[2];
    *far_z = fog.held ? fog.far_z : Fog_inf[3];
}

static void fog_update(int written)
{
    static Kept fog_end;
    int percent = MOD(FOG_PERCENT);
    float none = 255.0f;
    hold(percent == 0, &Fog_inf[0], &none, sizeof none, &fog_end);
    if (fog.held && (Fog_inf[2] != fog.drawn_near || Fog_inf[3] != fog.drawn_far))
        written = 1;
    if (percent == 100) {
        if (fog.held && !written) {
            Fog_inf[2] = fog.near_z;
            Fog_inf[3] = fog.far_z;
            Far_plus = fog.plus;
        }
        fog.held = 0;
        dw2_mod_view_far = 12000.0f;
        return;
    }
    if (!fog.held || written) {
        fog.near_z = Fog_inf[2];
        fog.far_z = Fog_inf[3];
        fog.plus = Far_plus;
    } else if (percent == fog.percent) {
        return;
    }
    fog.percent = percent;
    fog.held = 1;
    if (percent && !(fog.far_z > fog.near_z && fog.near_z > 0.0f)) {
        /* Menus before stage initialization have no depth interval. */
        fog.drawn_near = fog.near_z;
        fog.drawn_far = fog.far_z;
        Far_plus = fog.plus;
    } else {
        fog.drawn_near = fog_depth(fog.near_z, DW2_NOFOG_FAR - 1000.0f, percent);
        fog.drawn_far = fog_depth(fog.far_z, DW2_NOFOG_FAR, percent);
        Far_plus = fog.drawn_far - 5000.0f;
    }
    Fog_inf[2] = fog.drawn_near;
    Fog_inf[3] = fog.drawn_far;
    /* Move the projection with the stage's range extension. The stage
       selects cells to 5000 + Far_plus and clips triangles at 6000 +
       Far_plus. Ending the depth buffer at the fog cutoff makes the
       last strip project with negative Z, which wraps in packed depth
       and draws fully fogged terrain in front of nearby objects. */
    dw2_mod_view_far = 12000.0f + (Far_plus > 0.0f ? Far_plus : 0.0f);
    if (dw2_mod_view_far > DW2_NOFOG_FAR)
        dw2_mod_view_far = DW2_NOFOG_FAR;
}

/* Apply immediately even if a script writes between vertical blanks. */
void dw2_mod_fog_game(void)
{
    fog_update(1);
}

/* every vertical blank (port/src/platform.c), on the game's thread */
void dw2_mods_tick(void)
{
    static Kept units, ko, hejin[3], walk[2], model, motion, arrow;
    static unsigned char inventory_was[sizeof mods_cpu_inventory / sizeof mods_cpu_inventory[0]];
    static char inventory_held;
    unsigned int i;
    {
        /* Always visit all slots that can hold an actor. A lower limit on
           the scan would lose track of actors as the camera turns. */
        int v = 28 + dw2_disp_more;
        hold(dw2_disp_more, &gMaxDispCnt, &v, sizeof v, &units);
    }
    if (MOD(NAME_DISPLAY) == DW2_NAMES_ALWAYS || MOD(NAME_DISPLAY) == DW2_NAMES_BOTH)
        MKNJ_NameDisp = 1;
    if (MOD(NO_IDLE_TIMER))
        TitleWorldTimer = 0;
    hold_byte(MOD(NO_KO_STEAL), gAtkDataInvolve + 5, 0, &ko);
    {
        static const unsigned char a[4] = { 0x01, 0x00, 0x00, 0x01 }, b[4] = { 0x01, 0x01, 0x00, 0x01 };
        int show = MOD(OFFICER_EVENTS) == DW2_EVENTS_HE_JIN;
        hold_byte(show, scenario_data + 0x85, 0x0f, &hejin[0]);
        hold(show, scenario_data + 0xc2, a, 4, &hejin[1]);
        hold(show, scenario_data + 0xec, b, 4, &hejin[2]);
    }
    if (MOD(RECOVERY_ITEMS) == DW2_ITEMS_REBALANCED) {
        if (!inventory_held)
            for (i = 0; i < sizeof inventory_was; i++)
                inventory_was[i] = unit_data_table[mods_cpu_inventory[i].at];
        inventory_held = 1;
        for (i = 0; i < sizeof inventory_was; i++)
            unit_data_table[mods_cpu_inventory[i].at] = mods_cpu_inventory[i].value;
    } else if (inventory_held) {
        for (i = 0; i < sizeof inventory_was; i++)
            unit_data_table[mods_cpu_inventory[i].at] = inventory_was[i];
        inventory_held = 0;
    }
    hold_byte(MOD(AI_WALK), gstatus + 0x10a, 8, &walk[0]);
    {
        static const unsigned char w[2] = { 0x40, 0x01 };
        hold(MOD(AI_WALK), gstatus + 0x121, w, 2, &walk[1]);
    }
    hold_byte(MOD(GUARD_MODEL), mem_lev_to + 10, MOD(GUARD_MODEL) - 1, &model);
    hold_byte(MOD(BODYGUARD_WEAPON), mem_lev_to + 11,
              MOD(BODYGUARD_WEAPON) == DW2_MATCH_PLAYER ? gMotionTable[0] : MOD(BODYGUARD_WEAPON) - 1, &motion);
    hold_byte(MOD(VERY_HARD), gAtkDataArrow + 9, 0x24, &arrow);
    {   /* SKIP WITH X [3e22b0]: every movie asks movie_skip_key whether to end */
        static Kept skip;
        void *key = (void *)movie_skip_key;
        hold(MOD(SKIP_WITH_X), movie_abortfunc, &key, sizeof key, &skip);
    }
    fog_update(0);
}

__attribute__((constructor(120))) static void mods_start(void)
{
    if (!getenv("DW2_NOMODS"))
        dw2_mods_load();
}
