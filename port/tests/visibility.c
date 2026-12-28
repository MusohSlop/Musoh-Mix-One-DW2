/* Run with DW2_SAVES pointing at a fresh, empty scratch directory. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "disp_slots.h"
#include "mods.h"
#include "pc_mod_settings.h"
#include "pc_mods_data.h"

int gMaxDispCnt, MKNJ_NameDisp, TitleWorldTimer;
float Fog_inf[6], Far_plus;
unsigned char gDispList[64][16] __attribute__((aligned(16)));
unsigned char gAtkDataInvolve[6], scenario_data[0xf0], unit_data_table[0x2000],
              gstatus[0x123], mem_lev_to[12], gMotionTable[1], gAtkDataArrow[10];
void *movie_abortfunc[1];
int movie_skip_key(void) { return 0; }
void dw2_log(const char *a, const char *b) { fprintf(stderr, "%s%s\n", a, b); abort(); }
void set_fog_param(float a, float b) { Fog_inf[2] = a; Fog_inf[3] = b; }
void set_sight_stage_range(float a, float b);
void dw2_mods_tick(void);
void dw2_mod_fog_game(void), dw2_mod_fog_read(float *, float *);
void test_display_sort(void);
void dw2m_ViewScreenMatrix(float (*)[4], float, float, float, float, float, float, float, float, float);
void dw2m_RotTransPers(int *, float (*)[4], float *, int);
float dw2_near_range(const unsigned int *, float);

static char path[600];

static void load(const char *ini, int units, int fog)
{
    FILE *f = fopen(path, "wb");
    assert(f && fputs(ini, f) >= 0 && fclose(f) == 0);
    dw2_mods_load();
    assert(MOD(UNIT_PERCENT) == units && MOD(FOG_PERCENT) == fog);
}

static void settings(void)
{
    FILE *f;
    char buf[8192];
    int p;
    assert(getenv("DW2_SAVES") && getenv("DW2_NOMODS"));
    assert(snprintf(path, sizeof path, "%s/modifications.ini", getenv("DW2_SAVES")) < (int)sizeof path);
    assert(!fopen(path, "rb"));
    dw2_mods_load();
    assert(MOD(UNIT_PERCENT) == 0 && MOD(FOG_PERCENT) == 100);
    load("all_units=1\r\nno_fog=1\r\nwidescreen=1\r\n", 100, 0);
    load("max_units=1\ndraw_distance=1\n", 1, 44);
    load("all_units=1\nmax_units=1\nno_fog=1\ndraw_distance=1", 100, 0);
    load("unit_percent=0\nall_units=1\nno_fog=1\nfog_percent=100", 0, 100);
    load("max_units=1\nunit_percent=31\nfog_percent=0\ndraw_distance=1", 31, 0);
    load("unit_percent=-10\nfog_percent=9999999999999999999", 0, 100);
    load("unit_percent=121\nfog_percent=-1", 100, 0);
    load("unit_percent=\nfog_percent=bad\n", 0, 100);
    for (p = 0; p <= 100; ++p) {
        dw2_mods_set(MOD_UNIT_PERCENT, p);
        dw2_mods_set(MOD_FOG_PERCENT, 100 - p);
        dw2_mods_set(MOD_WEATHER, 3);
        dw2_mods_save();
        memset(dw2_mods, 0, sizeof dw2_mods);
        dw2_mods_load();
        assert(MOD(UNIT_PERCENT) == p && MOD(FOG_PERCENT) == 100 - p && MOD(WEATHER) == 3);
    }
    f = fopen(path, "rb");
    assert(f);
    buf[fread(buf, 1, sizeof buf - 1, f)] = 0;
    assert(!strstr(buf, "all_units=") && !strstr(buf, "max_units="));
    assert(!strstr(buf, "no_fog=") && !strstr(buf, "draw_distance="));
    assert(fclose(f) == 0);
}

/* Original switches, conflicts, explicit zero, live tables, and a second load. */
static void selectors(void)
{
    int bits, i;
    char input[1024], buf[8192];
    FILE *f;
    static const char *old_keys[] = {
        "widescreen=", "cpu_juggle=", "player_juggle=", "no_meet_events=", "he_jin_event=",
        "guard_motion=", "guard_same_motion=", "name_life=", "ally_healthbars=", "cpu_inventory=", "no_item_use="
    };
    for (bits = 0; bits < 4; ++bits) {
        int a = bits & 1, b = bits >> 1;
        snprintf(input, sizeof input,
            "cpu_juggle=%d\nplayer_juggle=%d\nhe_jin_event=%d\nno_meet_events=%d\n"
            "cpu_inventory=%d\nno_item_use=%d\nname_life=%d\nally_healthbars=%d\n"
            "guard_same_motion=%d\nguard_motion=%d\nwidescreen=1\n",
            a, b, a, b, a, b, a, b, a, b * 24);
        load(input, 0, 100);
        dw2_mods_save();
        f = fopen(path, "rb");
        assert(f);
        buf[fread(buf, 1, sizeof buf - 1, f)] = 0;
        assert(fclose(f) == 0);
        for (i = 0; i < (int)(sizeof old_keys / sizeof old_keys[0]); ++i) assert(!strstr(buf, old_keys[i]));
        dw2_mods_load();
        assert(MOD(JUGGLE_HEIGHT) == (b ? DW2_JUGGLE_PLAYER : a));
        assert(MOD(PLAYER_JUGGLE) == b && MOD(CPU_JUGGLE) == (a && !b));
        assert(MOD(OFFICER_EVENTS) == (b ? DW2_EVENTS_OFF : a) && MOD(NO_MEET_EVENTS) == b);
        assert(MOD(RECOVERY_ITEMS) == (b ? DW2_ITEMS_NONE : a) && MOD(NO_ITEM_USE) == b);
        assert(MOD(NAME_DISPLAY) == bits && MOD(ALLY_HEALTHBARS) == b);
        assert(MOD(BODYGUARD_WEAPON) == (b ? 24 : a ? DW2_MATCH_PLAYER : 0));
        MKNJ_NameDisp = 0;
        dw2_mods_tick();
        assert(MKNJ_NameDisp == a);
    }
    load("player_juggle=1\njuggle_height=0\nofficer_events=0\nno_meet_events=1\nrecovery_items=0\n"
         "cpu_inventory=1\nbodyguard_weapon=0\nguard_motion=9\nname_display=0\nname_life=1", 0, 100);
    assert(!MOD(PLAYER_JUGGLE) && !MOD(NO_MEET_EVENTS) && !MOD(RECOVERY_ITEMS));
    assert(!MOD(BODYGUARD_WEAPON) && !MOD(NAME_DISPLAY));
    dw2_mods_tick();
    load("juggle_height=-1\nbodyguard_weapon=99\nname_display=99\nofficer_events=99\nrecovery_items=8", 0, 100);
    assert(!MOD(JUGGLE_HEIGHT) && !MOD(BODYGUARD_WEAPON) && !MOD(NAME_DISPLAY));
    assert(!MOD(OFFICER_EVENTS) && !MOD(RECOVERY_ITEMS));
    assert(!dw2_mods_set(-1, 1) && !dw2_mods_set(MOD_PLAYER_JUGGLE, 1));

    /* The selected bodyguard motion tracks changes to the player. The
       original data must come back when a selector leaves its override. */
    memset(scenario_data, 0x72, sizeof scenario_data);
    memset(unit_data_table, 0xaa, sizeof unit_data_table);
    mem_lev_to[11] = 57;
    gMotionTable[0] = 11;
    dw2_mods_set(MOD_BODYGUARD_WEAPON, DW2_MATCH_PLAYER);
    dw2_mods_set(MOD_OFFICER_EVENTS, DW2_EVENTS_HE_JIN);
    dw2_mods_set(MOD_RECOVERY_ITEMS, DW2_ITEMS_REBALANCED);
    dw2_mods_tick();
    assert(mem_lev_to[11] == 11 && scenario_data[0x85] == 15 && scenario_data[0xc2] == 1 && scenario_data[0xec] == 1);
    for (i = 0; i < (int)(sizeof mods_cpu_inventory / sizeof *mods_cpu_inventory); ++i)
        assert(unit_data_table[mods_cpu_inventory[i].at] == mods_cpu_inventory[i].value);
    gMotionTable[0] = 6;
    dw2_mods_set(MOD_OFFICER_EVENTS, DW2_EVENTS_OFF);
    dw2_mods_set(MOD_RECOVERY_ITEMS, DW2_ITEMS_NONE);
    dw2_mods_tick();
    assert(mem_lev_to[11] == 6 && MOD(NO_MEET_EVENTS) && MOD(NO_ITEM_USE));
    for (i = 0; i < (int)sizeof scenario_data; ++i) assert(scenario_data[i] == 0x72);
    for (i = 0; i < (int)sizeof unit_data_table; ++i) assert(unit_data_table[i] == 0xaa);
    for (i = 1; i < DW2_MATCH_PLAYER; ++i) {
        dw2_mods_set(MOD_BODYGUARD_WEAPON, i);
        dw2_mods_tick();
        assert(mem_lev_to[11] == i - 1);
    }
    dw2_mods_set(MOD_BODYGUARD_WEAPON, 0);
    dw2_mods_tick();
    assert(mem_lev_to[11] == 57);
}

static void presets(void)
{
    int mask, both, j;
    const int ids[] = {MOD_HIGHER_AI, MOD_ANTI_AIR_FIX, MOD_BETTER_ARCHERS, MOD_FULL_STRINGS, MOD_SCALING_OVERRIDE};
    load("unit_percent=100\nno_model_cull=1\nno_hud=1\nminimap_officers=1", 100, 100);
    assert(!MOD(NO_MODEL_CULL) && !MOD(MINIMAP_OFFICERS));
    assert(!dw2_mods_set(MOD_NO_MODEL_CULL, 0) && !dw2_mods_set(MOD_MINIMAP_OFFICERS, 0));
    dw2_mods_save();
    dw2_mods_load();
    dw2_mods_set(MOD_UNIT_PERCENT, 99);
    dw2_mods_set(MOD_NO_HUD, 0);
    assert(MOD(NO_MODEL_CULL) && MOD(MINIMAP_OFFICERS));
    for (mask = 0; mask < 32; ++mask) {
        for (j = 0; j < 5; ++j) dw2_mods_set(ids[j], (mask >> j) & 1);
        for (both = 0; both < 4; ++both) {
            dw2_mods_set(MOD_AGGRESSIVE_AI, both & 1);
            dw2_mods_set(MOD_VERY_HARD, both >> 1);
            dw2_mods_save();
            dw2_mods_load();
            for (j = 0; j < 5; ++j) {
                int locked = (both & 1) || (both > 1 && j >= 2);
                int mine = (mask >> j) & 1;
                assert(!!dw2_mods_lock(ids[j]) == locked);
                assert(dw2_mods[ids[j]] == (locked || mine));
                if (locked) assert(!dw2_mods_set(ids[j], !mine));
            }
            assert(!MOD(FULL_MUSOU) && !MOD(SCALING_CLEARED) && !MOD(AI_ATTACKS));
            dw2_mods_set(MOD_AGGRESSIVE_AI, 0);
            dw2_mods_set(MOD_VERY_HARD, 0);
            for (j = 0; j < 5; ++j) assert(dw2_mods[ids[j]] == ((mask >> j) & 1));
        }
    }
    load("unit_percent=0\n", 0, 100);
}

/* make_stage_clip_matrix admits geometry out to Far_plus + 6000.
   A negative projected depth wraps when the draw path extracts its 24 bits,
   turning distant, fully fogged terrain into a foreground occluder. */
static void fog_projection(void)
{
    float m[4][4];
    float point[4] = { 0, 0, 1000.0f, 1 };
    int wall[4], edge[4];
    dw2m_ViewScreenMatrix(m, 420, 1, 0.5f, 2048, 2048, 0, 65535, 64, DW2_VIEW_FAR);
    dw2m_RotTransPers(wall, m, point, 0);
    point[2] = Far_plus + 6000.0f;
    /* The longest map diagonal is 160 * 500 * sqrt(2). */
    if (point[2] > 113138.0f) point[2] = 113138.0f;
    dw2m_RotTransPers(edge, m, point, 0);
    assert(edge[2] >= 0 && edge[2] < wall[2]);
    /* The model cutoffs must still occur at the original camera distances. */
    static const float cuts[] = { 4185600, 4192000, 4166400 };
    for (int i = 0; i < 3; ++i) {
        float z = dw2_near_range((const unsigned int *)m, cuts[i]);
        float distance = (z - m[3][2]) / m[2][2];
        float expected = 64 + (4194240.0f - cuts[i]) * (12000 - 64) / 4194240.0f;
        assert(__builtin_fabsf(distance - expected) < 0.05f);
        if (DW2_VIEW_FAR == 12000) assert(z == cuts[i]);
    }
}

static void fog_range(float start, float end)
{
    int p, j;
    float a, b, last_near = 120000, last_far = 120001;
    MOD(FOG_PERCENT) = 0;
    Fog_inf[0] = 0;
    Fog_inf[1] = 255;
    Fog_inf[2] = start;
    Fog_inf[3] = end;
    Far_plus = end - 5000;
    dw2_mod_fog_game();
    for (p = 0; p <= 100; ++p) {
        MOD(FOG_PERCENT) = p;
        dw2_mods_tick();
        assert(Fog_inf[0] == (p ? 0 : 255));
        assert(Fog_inf[2] < last_near && Fog_inf[3] < last_far && Fog_inf[2] < Fog_inf[3]);
        if (!p) assert(Fog_inf[3] == DW2_NOFOG_FAR && DW2_VIEW_FAR == DW2_NOFOG_FAR);
        assert(Far_plus + 5000 == Fog_inf[3] && DW2_VIEW_FAR >= Fog_inf[3]);
        fog_projection();
        last_near = Fog_inf[2];
        last_far = Fog_inf[3];
        for (j = 0; j < 4; ++j) {
            dw2_mod_fog_read(&a, &b);
            assert(a == start && b == end);
            set_sight_stage_range(a, b);
            dw2_mods_tick();
            assert(Fog_inf[2] == last_near && Fog_inf[3] == last_far);
        }
    }
    assert(Fog_inf[2] == start && Fog_inf[3] == end && DW2_VIEW_FAR == 12000);
    assert(Far_plus == end - 5000);
    MOD(FOG_PERCENT) = 50;
    set_sight_stage_range(1500, 3600);
    assert(Fog_inf[2] > 1500 && Fog_inf[3] > 3600);
    fog_projection();
    MOD(FOG_PERCENT) = 100;
    dw2_mods_tick();
    assert(Fog_inf[2] == 1500 && Fog_inf[3] == 3600 && Far_plus == -1400);
    fog_projection();
}

int main(void)
{
    settings();
    selectors();
    presets();
    MOD(FOG_PERCENT) = 50;
    dw2_mods_tick();
    assert(Fog_inf[2] == 0 && Fog_inf[3] == 0);
    fog_range(2500, 5000);
    fog_range(3500, 5000);
    fog_range(4000, 5000);
    fog_range(1500, 3600);
    fog_range(1500, 3000);  /* full snow */
    test_display_sort();
    puts("101 visibility levels, selector migration, 128 preset combinations, weather and display slots passed");
    return 0;
}
