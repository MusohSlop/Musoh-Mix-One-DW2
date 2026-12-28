#ifndef DW2_MODS_H
#define DW2_MODS_H
/* mods.h: the Modifications of the PC build, as the game's sources ask for them.

   A modification is a switch of the option screen's MODIFICATIONS page (port/include/pc_mods.h has their names,
   tools/pc_port/mods_table.py the table they come from). Where one changes what the game does, the source says
   so with these, and the PS2 build is the game as it was: MOD_ON is 0 there and MOD_PICK its first value, which
   the compiler folds away (every edited unit is proved to match the PS2 in five regions).

     MOD_ON(x)                 the modification is on
     MOD_PICK(x, game, mod)    the game's own value, or the modification's while it is on
     MOD_VALUE(x)              a list's choice (0: off)
     MOD_IF(cond, game, mod)   as MOD_PICK, for a condition of several (MOD_ON(a) || MOD_ON(b)) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "pc_mods.h"
#define MOD_ON(x) (dw2_mods[MOD_##x] != 0)
#define MOD_PICK(x, game, mod) (dw2_mods[MOD_##x] ? (mod) : (game))
#define MOD_VALUE(x) (dw2_mods[MOD_##x])
#define MOD_IF(cond, game, mod) ((cond) ? (mod) : (game))
/* At 0% fog the range extends past the map's far corner (160 cells of 500). */
#define DW2_NOFOG_FAR 120000.0f
extern float dw2_mod_view_far;
#define DW2_VIEW_FAR dw2_mod_view_far
#else
#define MOD_ON(x) 0
#define MOD_PICK(x, game, mod) (game)
#define MOD_VALUE(x) 0
#define MOD_IF(cond, game, mod) (game)
#define DW2_VIEW_FAR 12000.0f
#endif
/* AGGRESSIVE AI: at the places it changes, a unit's type reads as 3 */
#define MOD_AI_TYPE(t) MOD_PICK(AGGRESSIVE_AI, t, 3)
#endif
