/* Native in-memory records that the options page hands to the next
   language. Disc files include extra padding. Japanese profiles are
   incompatible with the other releases and have no battle record. */
#ifndef DW2_GAME_STATUS_H
#define DW2_GAME_STATUS_H

enum {
    DW2_PROFILE_BYTES = 0x1fa0,
    DW2_BATTLE_BYTES = 0x25830,
    DW2_PROFILE_SLOT = 0,
    DW2_BATTLE_SLOT = 1,
    DW2_STORE_STATUS = 0,
    DW2_RESTORE_STATUS = 1
};

#endif
