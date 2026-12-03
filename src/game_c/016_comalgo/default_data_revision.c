#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
typedef unsigned char u8;
typedef unsigned short u16;

enum { GROUPS_PER_SIDE = 255, CHARACTER_COUNT = 28 };

typedef struct GroupDef {
    u16 x, z, pad4, pad6, hp;
    u8 character, subordinate, attack, defense, unit_count;
    u8 pad15[17];
} GroupDef;

typedef struct {
    u8 pad0[0x3dd4];
    int attack, defense;
    u8 pad3ddc[0x3e90 - 0x3ddc];
    u8 character, scenario, difficulty, pad3e93[5];
    int side_swap;
} MainData;

typedef struct {
    u16 kills;
    u8 attack, defense;
    u8 pad4[44];
} PlayerStats;

typedef struct {
    u8 pad0[0x17b0];
    PlayerStats player[CHARACTER_COUNT];
    int clear[CHARACTER_COUNT];
} GameStatus;

typedef struct {
    u8 pad0[64];
    signed char combat_bonus[2][3];
    signed char hp_bonus[2][3];
} Scenario;

typedef struct {
    signed char combat, hp;
} Bonus;

extern GroupDef group_def_data[2][GROUPS_PER_SIDE];
extern MainData maindata;
extern GameStatus gstatus, gstatus_init;
extern u8 char_homeland[CHARACTER_COUNT];
extern Bonus revision_data[4][3];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern struct { u8 pad0[60]; DW2_REL32(const Scenario) data; } algo_buff;
#else
extern struct { u8 pad0[60]; const Scenario *data; } algo_buff;
#endif

/* Modifications. SAME SCALING (and VERY HARD and AGGRESSIVE AI, which contain it) reads the player's character
   as 0, Zhao Yun, wherever the scaling asks for it (0x21e2a8, kept in a register for the homeland too, and
   0x21e3c8). SCALING AS IF CLEARED leaves out the jump over the cleared character's values (0x21e2ec). VERY HARD
   takes 112 for the HP bonus of homeland 2, Zhao Yun's (0x21e39c), and the player's attack and defence as 320 and
   304 (0x21e3d4, 0x21e3dc). */
#define SCALE_CHARACTER MOD_IF(MOD_ON(SCALING_OVERRIDE) || MOD_ON(VERY_HARD) || MOD_ON(AGGRESSIVE_AI), maindata.character, 0)
void default_data_revision(void)
{
    int bonus, attack_bonus, hp_bonus, attack_diff, defense_diff, divisor, side, i;
    GroupDef *group;

    if (!gstatus.clear[SCALE_CHARACTER] && !MOD_ON(SCALING_CLEARED)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        hp_bonus = DW2_REL(algo_buff.data)->hp_bonus[maindata.side_swap][maindata.difficulty];
#else
        hp_bonus = algo_buff.data->hp_bonus[maindata.side_swap][maindata.difficulty];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        bonus = DW2_REL(algo_buff.data)->combat_bonus[maindata.side_swap][maindata.difficulty];
#else
        bonus = algo_buff.data->combat_bonus[maindata.side_swap][maindata.difficulty];
#endif
        attack_bonus = bonus;
    } else {
        switch (char_homeland[SCALE_CHARACTER]) {
        case 0:
            hp_bonus = revision_data[0][maindata.difficulty].hp;
            bonus = revision_data[0][maindata.difficulty].combat;
            attack_bonus = bonus;
            break;
        case 1:
            hp_bonus = revision_data[1][maindata.difficulty].hp;
            bonus = revision_data[1][maindata.difficulty].combat;
            attack_bonus = bonus;
            break;
        case 2:
            hp_bonus = MOD_PICK(VERY_HARD, revision_data[2][maindata.difficulty].hp, 112);
            bonus = revision_data[2][maindata.difficulty].combat;
            attack_bonus = bonus;
            break;
        default:
            hp_bonus = revision_data[3][maindata.difficulty].hp;
            bonus = revision_data[3][maindata.difficulty].combat;
            attack_bonus = bonus;
            break;
        }
    }
    {
        attack_diff = MOD_PICK(VERY_HARD, maindata.attack, 320) - gstatus_init.player[SCALE_CHARACTER].attack;
        defense_diff = MOD_PICK(VERY_HARD, maindata.defense, 304) - gstatus_init.player[SCALE_CHARACTER].defense;
        if (maindata.difficulty == 1)
            divisor = 512;
        else if (maindata.difficulty == 2)
            divisor = 256;
        else
            divisor = 1;

        {
        /* Walk the two contiguous side rows with the native EE address. */
        group = &group_def_data[0][0];
        for (side = 0; side < 2; side++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            for (i = 0; i < GROUPS_PER_SIDE; i++, group = (GroupDef *)((__UINTPTR_TYPE__)group + sizeof(*group))) {
#else
            for (i = 0; i < GROUPS_PER_SIDE; i++, group = (GroupDef *)((unsigned int)group + sizeof(*group))) {
#endif
                int attack = group->attack + attack_bonus;
                int defense = group->defense + bonus;
                int hp;

                if (maindata.difficulty) {
                    attack += defense_diff * attack / divisor;
                    defense += attack_diff * defense / divisor;
                }
                if (attack < 0)
                    group->attack = 0;
                else if (attack > 255)
                    group->attack = 255;
                else
                    group->attack = attack;
                if (defense < 0)
                    group->defense = 0;
                else if (defense > 255)
                    group->defense = 255;
                else
                    group->defense = defense;
                hp = group->hp + hp_bonus;
                if (hp < 0)
                    group->hp = 0;
                else if (hp > 400)
                    group->hp = 400;
                else
                    group->hp = hp;
            }
        }
        }
    }
}
