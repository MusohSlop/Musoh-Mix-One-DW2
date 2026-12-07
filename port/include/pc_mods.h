/* pc_mods.h: the Modifications of the PC build: what the game's code asks (PC build only).
   Written by tools/pc_port/mods_table.py from the table there: change them there, not here.

   dw2_mods[MOD_x] is 0 while modification x is off (the game as it is on the PS2). A switch is 1 when on; a
   list holds the number of the choice, from 1. The MODIFICATIONS screen of the option menu changes them
   (port/include/pc_mods_menu.h) and port/src/mods.c keeps them in the save folder. */
#ifndef PC_MODS_H
#define PC_MODS_H
enum {
    MOD_NO_INTERLACE,
    MOD_DRAW_DISTANCE,
    MOD_NO_FOG,
    MOD_MAX_UNITS,
    MOD_ALL_UNITS,
    MOD_NO_MODEL_CULL,
    MOD_NO_BLACK_BARS,
    MOD_WIDESCREEN,
    MOD_FOV,
    MOD_HIGH_CAMERA,
    MOD_INTRO_BLUR_FIX,
    MOD_NO_HUD,
    MOD_HEALTHBARS,
    MOD_NAME_LIFE,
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
    MOD_GUARD_SAME_MOTION,
    MOD_NO_ITEM_GLOW,
    MOD_MINIMAP_OFFICERS,
    MOD_CPU_JUGGLE,
    MOD_PLAYER_JUGGLE,
    MOD_NO_MEET_EVENTS,
    MOD_HE_JIN_EVENT,
    MOD_ALLY_HEALTHBARS,
    MOD_CPU_INVENTORY,
    MOD_NO_ITEM_USE,
    MOD_ARMY_ADVANCE,
    MOD_REVEAL_HIDDEN,
    MOD_GATES_FOREVER,
    MOD_AGGRESSIVE_AI,
    MOD_HIGHER_AI,
    MOD_FULL_MUSOU,
    MOD_SCALING_OVERRIDE,
    MOD_SCALING_CLEARED,
    MOD_VERY_HARD,
    MOD_GUARDS_STAY,
    MOD_NO_GUARD_BREAK,
    MOD_AI_ATTACKS,
    MOD_OFFICER_KOS,
    MOD_ANTI_AIR_FIX,
    MOD_BETTER_ARCHERS,
    MOD_OFFICERS_STAY,
    MOD_ALL_RESURRECT,
    MOD_FULL_STRINGS,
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
    MOD_GUARD_MOTION,
    MOD_GUARD_COLOR_FIX,
    DW2_MOD_COUNT
};
extern int dw2_mods[DW2_MOD_COUNT];
#define MOD(x) (dw2_mods[MOD_##x])
/* their names in the file that keeps them (port/src/mods.c) */
#define DW2_MOD_NAMES "no_interlace", "draw_distance", "no_fog", "max_units", "all_units", "no_model_cull", "no_black_bars", "widescreen", "fov", "high_camera", "intro_blur_fix", "no_hud", "healthbars", "name_life", "no_turnlock", "no_musou_pause", "l1_camera", "ride_anywhere", "mounted_pickup", "inf_time", "no_ko_steal", "skip_with_x", "no_idle_timer", "items_60s", "cpu_hit_sparks", "guard_same_motion", "no_item_glow", "minimap_officers", "cpu_juggle", "player_juggle", "no_meet_events", "he_jin_event", "ally_healthbars", "cpu_inventory", "no_item_use", "army_advance", "reveal_hidden", "gates_forever", "aggressive_ai", "higher_ai", "full_musou", "scaling_override", "scaling_cleared", "very_hard", "guards_stay", "no_guard_break", "ai_attacks", "officer_kos", "anti_air_fix", "better_archers", "officers_stay", "all_resurrect", "full_strings", "ai_walk", "cpu_guards", "guard_formation", "walk_gates", "cpu_features", "player_knockdown", "cpu_kill_msg", "cpu_messages", "cpu_stats", "weather", "play_as", "guard_model", "guard_motion", "guard_color_fix"
#endif
