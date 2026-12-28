/* pc_mods.h: the Modifications of the PC build: what the game's code asks (PC build only).
   Written by tools/pc_port/mods_table.py from the table there: change them there, not here.

   A switch is 0 or 1. Selectors use the values below. Percentages range from 0 to 100.
   The original game has 0% extra units and 100% fog. The MODIFICATIONS screen changes the values
   (port/include/pc_mods_menu.h) and port/src/mods.c keeps them in the save folder. */
#ifndef PC_MODS_H
#define PC_MODS_H
enum {
    MOD_NO_INTERLACE,
    MOD_UNIT_PERCENT,
    MOD_FOG_PERCENT,
    MOD_NO_MODEL_CULL,
    MOD_NO_BLACK_BARS,
    MOD_FOV,
    MOD_HIGH_CAMERA,
    MOD_INTRO_BLUR_FIX,
    MOD_NO_HUD,
    MOD_MINIMAP_OFFICERS,
    MOD_NAME_DISPLAY,
    MOD_HEALTHBARS,
    MOD_JUGGLE_HEIGHT,
    MOD_OFFICER_EVENTS,
    MOD_RECOVERY_ITEMS,
    MOD_NO_TURNLOCK,
    MOD_NO_MUSOU_PAUSE,
    MOD_L1_CAMERA,
    MOD_RIDE_ANYWHERE,
    MOD_MOUNTED_PICKUP,
    MOD_INF_TIME,
    MOD_NO_KO_STEAL,
    MOD_SKIP_WITH_X,
    MOD_NO_IDLE_TIMER,
    MOD_ITEMS_60S,
    MOD_CPU_HIT_SPARKS,
    MOD_NO_ITEM_GLOW,
    MOD_ARMY_ADVANCE,
    MOD_REVEAL_HIDDEN,
    MOD_GATES_FOREVER,
    MOD_AGGRESSIVE_AI,
    MOD_VERY_HARD,
    MOD_HIGHER_AI,
    MOD_SCALING_OVERRIDE,
    MOD_BETTER_ARCHERS,
    MOD_FULL_STRINGS,
    MOD_ANTI_AIR_FIX,
    MOD_FULL_MUSOU,
    MOD_SCALING_CLEARED,
    MOD_GUARDS_STAY,
    MOD_NO_GUARD_BREAK,
    MOD_AI_ATTACKS,
    MOD_OFFICER_KOS,
    MOD_OFFICERS_STAY,
    MOD_ALL_RESURRECT,
    MOD_AI_WALK,
    MOD_CPU_GUARDS,
    MOD_GUARD_FORMATION,
    MOD_WALK_GATES,
    MOD_CPU_FEATURES,
    MOD_PLAYER_KNOCKDOWN,
    MOD_CPU_KILL_MSG,
    MOD_CPU_MESSAGES,
    MOD_CPU_STATS,
    MOD_WEATHER,
    MOD_PLAY_AS,
    MOD_GUARD_MODEL,
    MOD_BODYGUARD_WEAPON,
    MOD_GUARD_COLOR_FIX,
    DW2_PREF_COUNT,
    /* Game flags derived from selectors. No separate menu rows or saved keys. */
    MOD_CPU_JUGGLE = DW2_PREF_COUNT, MOD_PLAYER_JUGGLE, MOD_NO_MEET_EVENTS, MOD_NO_ITEM_USE, MOD_ALLY_HEALTHBARS,
    DW2_MOD_COUNT
};
enum { DW2_JUGGLE_NORMAL, DW2_JUGGLE_CPU, DW2_JUGGLE_PLAYER };
enum { DW2_EVENTS_NORMAL, DW2_EVENTS_HE_JIN, DW2_EVENTS_OFF };
enum { DW2_ITEMS_NORMAL, DW2_ITEMS_REBALANCED, DW2_ITEMS_NONE };
enum { DW2_NAMES_NORMAL, DW2_NAMES_ALWAYS, DW2_NAMES_ALLIES, DW2_NAMES_BOTH };
enum { DW2_MATCH_PLAYER = 25 };
extern int dw2_mods[DW2_MOD_COUNT];
#define MOD(x) (dw2_mods[MOD_##x])
/* their names in the file that keeps them (port/src/mods.c) */
#define DW2_MOD_NAMES "no_interlace", "unit_percent", "fog_percent", "no_model_cull", "no_black_bars", "fov", "high_camera", "intro_blur_fix", "no_hud", "minimap_officers", "name_display", "healthbars", "juggle_height", "officer_events", "recovery_items", "no_turnlock", "no_musou_pause", "l1_camera", "ride_anywhere", "mounted_pickup", "inf_time", "no_ko_steal", "skip_with_x", "no_idle_timer", "items_60s", "cpu_hit_sparks", "no_item_glow", "army_advance", "reveal_hidden", "gates_forever", "aggressive_ai", "very_hard", "higher_ai", "scaling_override", "better_archers", "full_strings", "anti_air_fix", "full_musou", "scaling_cleared", "guards_stay", "no_guard_break", "ai_attacks", "officer_kos", "officers_stay", "all_resurrect", "ai_walk", "cpu_guards", "guard_formation", "walk_gates", "cpu_features", "player_knockdown", "cpu_kill_msg", "cpu_messages", "cpu_stats", "weather", "play_as", "guard_model", "bodyguard_weapon", "guard_color_fix"
#endif
