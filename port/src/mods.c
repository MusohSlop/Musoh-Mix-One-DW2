/* port/src/mods.c: the Modifications' values (PC build only).

   dw2_mods[] is what the game's code asks at the places a modification changes (port/include/pc_mods.h; the
   places are PC guards in the game's sources). The MODIFICATIONS screen of the option menu changes the values
   (port/include/pc_mods_menu.h) and tells this file: they are kept as lines "name=value" in modifications.ini in
   the save folder, read once before the game starts, so a modification is on from the first frame of the next
   run and from the moment it is chosen in this one. Nothing here needs a restart: a value is a word the game
   reads when it gets there.

   Some modifications are not a branch in the game's code but a different content of one of its tables (the
   officers' item table, a unit's entry in the bodyguard table): dw2_mods_changed puts the table's words in or
   takes them out again, keeping what the game had. */
#include "pc_mods.h"
#include "mods.h"                  /* DW2_NOFOG_FAR */

int open(const char *path, int flags, ...);
int read(int fd, void *buf, __SIZE_TYPE__ n);
int write(int fd, const void *buf, __SIZE_TYPE__ n);
int close(int fd);
char *getenv(const char *name);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
void dw2_log(const char *a, const char *b);

int dw2_mods[DW2_MOD_COUNT];
int dw2_mod_sparks;                 /* set_damage0, while it makes a hit's effects: HIT SPARKS FOR EVERYONE is on */
static const char *const mod_name[DW2_MOD_COUNT] = { DW2_MOD_NAMES };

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

void dw2_mods_changed(int id);

void dw2_mods_load(void)
{
    static char buf[8192];
    char path[600];
    int fd, n, i, k;
    mods_path(path, sizeof path);
    fd = open(path, 0);
    if (fd < 0)
        return;
    n = read(fd, buf, sizeof buf - 1);
    close(fd);
    if (n <= 0)
        return;
    buf[n] = 0;
    for (i = 0; i < n;) {
        int start = i, eq = -1, v = 0, neg = 0;
        while (i < n && buf[i] != '\n' && buf[i] != '\r') {
            if (buf[i] == '=' && eq < 0)
                eq = i;
            i++;
        }
        if (eq > start && buf[start] != ';') {
            int j = eq + 1;
            if (j < i && buf[j] == '-') { neg = 1; j++; }
            for (; j < i && buf[j] >= '0' && buf[j] <= '9'; j++)
                v = v * 10 + (buf[j] - '0');
            for (k = 0; k < DW2_MOD_COUNT; k++)
                if (same(buf + start, mod_name[k], eq - start))
                    dw2_mods[k] = neg ? -v : v;
        }
        while (i < n && (buf[i] == '\n' || buf[i] == '\r'))
            i++;
    }
    for (k = 0; k < DW2_MOD_COUNT; k++)
        if (dw2_mods[k])
            dw2_mods_changed(k);
}

void dw2_mods_save(void)
{
    static char buf[8192];
    char path[600];
    int fd, k, n = 0;
    n += snprintf(buf + n, sizeof buf - n, "; Dynasty Warriors 2: the Modifications (OPTION, MODIFICATIONS). 0 is off.\r\n");
    for (k = 0; k < DW2_MOD_COUNT && n < (int)sizeof buf - 80; k++)
        n += snprintf(buf + n, sizeof buf - n, "%s=%d\r\n", mod_name[k], dw2_mods[k]);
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

     gMaxDispCnt [3e1cfc]            how many units are drawn at once: 27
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

/* DRAW DISTANCE. The cheat stores a far fog range (9800 to 10800) at every vertical blank and takes out the
   game's own stores of the range (init_stage_fog, and set_sight_stage_range's call of set_fog_param), except
   while a word of the game's memory reads as it does when an event's controller is running (the head of the
   list of them, TopOfEvContObj, is then a place in their buffer, and 0 otherwise): then the game's code is
   as it was, so an event sets the range it wants. dw2_mod_far says the far range is in force; dw2_mod_fog is
   the range the game meant meanwhile, put back when the modification is switched off.

   NO FOG (the port's) does the same with a range past the map's far corner (DW2_NOFOG_FAR, include/mods.h), and
   besides: the fog's value at the far end (Fog_inf[0]) is held at the near end's, 255, so the game's own fog
   arithmetic (stage_calc_fog_fab) gives no fog at any distance for the stage, the models, the shadows and the
   effects, events included; the stage's clip range (Far_plus, the cells and objects drawn: make_stage_clip_matrix,
   calc_wview_clip_corner) reaches as far, and SetView's depth range does (MOD_PICK there). Units are drawn as far
   as the range, as the game draws them up to its fog's far end (bInViewVolumeXZ, CheckDispUnit). */
extern float Fog_inf[6];                            /* 020_stage: [0] fog at the far end, [2] near, [3] far */
extern float Far_plus;                              /* 037_stageclp: the stage's clip range beyond 5000 */
extern unsigned char TopOfEvContObj[sizeof(void *)];
int dw2_mod_far;
float dw2_mod_fog[2];
static char fog_held;
static float fog_now[2];                            /* the range held while fog_held */
#define FOG_NEAR 9800.0f
#define FOG_FAR 10800.0f

/* init_stage_fog has stored the stage's range at near_far */
void dw2_mod_fog_game(float *near_far)
{
    if (!dw2_mod_far)
        return;
    dw2_mod_fog[0] = near_far[0];
    dw2_mod_fog[1] = near_far[1];
    near_far[0] = fog_now[0];
    near_far[1] = fog_now[1];
}

static void fog_tick(void)
{
    static Kept fog_end;
    static char plus_held;
    __UINTPTR_TYPE__ event_runs;           /* (the list's head: a pointer) */
    int far, nofog = MOD(NO_FOG), wanted = nofog || MOD(DRAW_DISTANCE);
    float want_near = nofog ? DW2_NOFOG_FAR - 1000.0f : FOG_NEAR, want_far = nofog ? DW2_NOFOG_FAR : FOG_FAR;
    float none = 255.0f;
    memcpy(&event_runs, TopOfEvContObj, sizeof event_runs);
    far = wanted && !event_runs;
    if (far) {
        if (!fog_held || Fog_inf[2] != fog_now[0] || Fog_inf[3] != fog_now[1]) {   /* the game's own (an event's) */
            dw2_mod_fog[0] = Fog_inf[2];
            dw2_mod_fog[1] = Fog_inf[3];
        }
        fog_now[0] = Fog_inf[2] = want_near;
        fog_now[1] = Fog_inf[3] = want_far;
        fog_held = 1;
    } else if (fog_held && !wanted) {
        if (Fog_inf[2] == fog_now[0] && Fog_inf[3] == fog_now[1]) {
            Fog_inf[2] = dw2_mod_fog[0];
            Fog_inf[3] = dw2_mod_fog[1];
        }
        fog_held = 0;
    }
    dw2_mod_far = far;
    hold(nofog, &Fog_inf[0], &none, sizeof none, &fog_end);
    if (nofog) {
        Far_plus = DW2_NOFOG_FAR - 5000.0f;
        plus_held = 1;
    } else if (plus_held) {                 /* (the game's: its fog's far end, less 5000, set_sight_stage_range) */
        Far_plus = (fog_held ? dw2_mod_fog[1] : Fog_inf[3]) - 5000.0f;
        plus_held = 0;
    }
}

/* every vertical blank (port/src/platform.c), on the game's thread */
void dw2_mods_tick(void)
{
    static Kept units, ko, hejin[3], walk[2], model, motion, arrow;
    static unsigned char inventory_was[sizeof mods_cpu_inventory / sizeof mods_cpu_inventory[0]];
    static char inventory_held;
    unsigned int i;
    {
        /* EVERY UNIT DRAWN: in a battle whose slots were made with it on (disp_slots.c), all of them, while it
           stays on; MORE UNITS RENDERED otherwise */
        int all = MOD(ALL_UNITS) && dw2_disp_more;
        int v = all ? 28 + dw2_disp_more : 27;
        hold(all || MOD(MAX_UNITS), &gMaxDispCnt, &v, 4, &units);
    }
    if (MOD(NAME_LIFE))
        MKNJ_NameDisp = 1;
    if (MOD(NO_IDLE_TIMER))
        TitleWorldTimer = 0;
    hold_byte(MOD(NO_KO_STEAL), gAtkDataInvolve + 5, 0, &ko);
    hold_byte(MOD(HE_JIN_EVENT), scenario_data + 0x85, 0x0f, &hejin[0]);
    {
        static const unsigned char a[4] = { 0x01, 0x00, 0x00, 0x01 }, b[4] = { 0x01, 0x01, 0x00, 0x01 };
        hold(MOD(HE_JIN_EVENT), scenario_data + 0xc2, a, 4, &hejin[1]);
        hold(MOD(HE_JIN_EVENT), scenario_data + 0xec, b, 4, &hejin[2]);
    }
    if (MOD(CPU_INVENTORY)) {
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
    /* the bodyguards: a list's choice is the value plus 1; "fight like you" copies the player's own moves */
    hold_byte(MOD(GUARD_MODEL), mem_lev_to + 10, MOD(GUARD_MODEL) - 1, &model);
    hold_byte(MOD(GUARD_MOTION) || MOD(GUARD_SAME_MOTION), mem_lev_to + 11,
              MOD(GUARD_MOTION) ? MOD(GUARD_MOTION) - 1 : gMotionTable[0], &motion);
    hold_byte(MOD(VERY_HARD), gAtkDataArrow + 9, 0x24, &arrow);
    {   /* SKIP WITH X [3e22b0]: every movie asks movie_skip_key whether to end */
        static Kept skip;
        void *key = (void *)movie_skip_key;
        hold(MOD(SKIP_WITH_X), movie_abortfunc, &key, sizeof key, &skip);
    }
    fog_tick();
}

/* a value was changed (or read from the file) */
void dw2_mods_changed(int id)
{
    (void)id;
}

__attribute__((constructor(120))) static void mods_start(void)
{
    if (!getenv("DW2_NOMODS"))
        dw2_mods_load();
}
