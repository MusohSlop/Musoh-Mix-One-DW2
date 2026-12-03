#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
typedef union {
    struct {
        unsigned short x, z, pad4, pad6, hp;
        unsigned char character;
        unsigned char pad11[3];
        unsigned char unit_count;
        unsigned char pad15[4];
        unsigned char appearance;
        unsigned char pad20[12];
    } fields;
    unsigned long long words[4];
} __attribute__((aligned(8))) Group;

enum { GROUPS_PER_SIDE = 255, FIRST_PLAYER_GROUP = 251 };

typedef struct {
    Group groups[GROUPS_PER_SIDE];
} Army;

typedef struct {
    char pad[0x3e10];
    int controller;
    char pad1[0x3e38 - 0x3e14];
    unsigned char player;
    char pad2[0x3e90 - 0x3e39];
    union {
        unsigned short character_and_mode;
        unsigned char character;
    } selected;
    char pad3[6];
    int side;
} Main;

extern Army group_def_data[2];
extern Main maindata;
extern unsigned char algo_buff[80], char_homeland[28];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern void *memcpy(void *, const void *, unsigned);
#endif
extern void *memalign(int, int);
extern void free(void *);

/* PLAY AS: the three places that ask who was chosen in order to find or make the player's group (0x21d298,
   0x21d35c, 0x21d41c) take the modification's character. */
#define SELECTED_AS MOD_PICK(PLAY_AS, maindata.selected.character, MOD_VALUE(PLAY_AS))
void set_player_num(void)
{
    int found = 0, i, home;
    Group *g;
    Army *temp;

    if (maindata.side == 0) {
        if (maindata.selected.character_and_mode == 0x116) {
            const Group *replacement;
            unsigned long long first, second, fourth;
            unsigned char unit_count;

            g = &group_def_data[1].groups[201];
            replacement = g + 49;
            first = replacement->words[0];
            second = replacement->words[1];
            unit_count = g->fields.unit_count;
            g->words[0] = first;
            g->words[1] = second;
            g->words[2] = replacement->words[2];
            fourth = replacement->words[3];
            g->fields.unit_count = unit_count;
            g->words[3] = fourth;
            maindata.player = FIRST_PLAYER_GROUP;
            group_def_data[0].groups[FIRST_PLAYER_GROUP].fields.character = maindata.selected.character;
            algo_buff[38] = algo_buff[35] = found = 1;
        } else {
            g = group_def_data[0].groups;
            for (i = 0; i < GROUPS_PER_SIDE; i++, g++) {
                if (maindata.selected.character == 15 || maindata.selected.character == 16) {
                    if (g->fields.character == 15 || g->fields.character == 16) {
                        maindata.player = i;
                        group_def_data[0].groups[i].fields.character = maindata.selected.character;
                        found = 1;
                        break;
                    }
                } else if (SELECTED_AS == g->fields.character
                           && g->fields.appearance != 4 && g->fields.appearance != 1) {
                    maindata.player = i;
                    found = 1;
                    break;
                }
            }
        }
    } else {
        g = group_def_data[1].groups;
        for (i = 0; i < GROUPS_PER_SIDE; i++, g++) {
            if (maindata.selected.character == 15 || maindata.selected.character == 16) {
                if (g->fields.character == 15 || g->fields.character == 16) {
                    maindata.player = i;
                    group_def_data[1].groups[i].fields.character = maindata.selected.character;
                    found = 1;
                    break;
                }
            } else if (SELECTED_AS == g->fields.character
                       && g->fields.appearance != 4 && g->fields.appearance != 1) {
                maindata.player = i;
                found = 1;
                break;
            }
        }
    }

    if (!found) {
        home = char_homeland[maindata.selected.character] < 3
             ? char_homeland[maindata.selected.character] : 3;
        /* The byte assignment maps homeland values 0 through 3 to slots 251 through 254. */
        maindata.player = home - 5;
        group_def_data[maindata.side].groups[maindata.player].fields.character = SELECTED_AS;
    }
    g = &group_def_data[maindata.side].groups[maindata.player];
    g->fields.unit_count = maindata.controller * 2 + 3;
    if (maindata.side == 1) {
        temp = memalign(16, sizeof(Army));
        memcpy(temp, &group_def_data[0], sizeof(Army));
        memcpy(&group_def_data[0], &group_def_data[1], sizeof(Army));
        memcpy(&group_def_data[1], temp, sizeof(Army));
        free(temp);
    }
}
