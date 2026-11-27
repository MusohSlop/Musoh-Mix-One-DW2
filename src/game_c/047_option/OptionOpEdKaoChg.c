#define OC_REGION_ONLY
#include "047_option.h"
enum {
    OPENING_EDIT_GROUPS = 10,
    OPENING_GROUPS = 11,
    OPENING_SLOTS = 24,
    OPENING_PORTRAITS = 28,
    RESTRICTED_GROUP = 8,
    RESTRICTED_SLOT = 18
};

typedef struct OpeningCast {
    int restricted;
    int other[2];
} OpeningCast;

typedef struct OptionOpening {
    unsigned char prefix[OC_OFS(0x38ea4 + OC_GROW)];
    unsigned int mode, group;
    int previous_group;
    unsigned int position;
    int character, previous_character;
    int group_text, character_text;
} OptionOpening;

typedef struct OpeningStatus {
    unsigned char prefix[0x1e34];
    union {
        int edit[OPENING_SLOTS];
        struct {
            int before[RESTRICTED_SLOT];
            OpeningCast cast;
            int after[OPENING_SLOTS - RESTRICTED_SLOT - 3];
        } groups;
    } roster;
    unsigned char rest[0x10c];
} OpeningStatus;

extern OptionOpening *ocp;
extern OpeningStatus gstatus;
extern int oe_scsel_max[OPENING_GROUPS + 1];
extern int oe_extinpmap[OPENING_PORTRAITS], oped_char2modelno[OPENING_PORTRAITS];

static __inline__ int FindCharacter(int model)
{
    int i;

    for (i = 0; i < OPENING_PORTRAITS; i++)
        if (model == oped_char2modelno[i])
            break;
    if (i == OPENING_PORTRAITS)
        i = 0;
    return i;
}

static __inline__ void SwapDuplicate(int model, int start, int end)
{
    int i;

    if (end - start > 1) {
        i = start;
        if (i < end) {
            OpeningStatus *status = &gstatus;
            do {
                if (model == status->roster.edit[i]) {
                    int *edit = status->roster.edit;

                    edit[i] = edit[ocp->position];
                    break;
                }
                i++;
            } while (i < end);
        }
    }
}

static inline int IsSelectable(int character)
{
    return oe_extinpmap[character];
}

int OptionOpEdKaoChg(void)
{
    int start, end, model, i;

    if (ocp->group >= OPENING_EDIT_GROUPS)
        return 0;
    if (ocp->position == RESTRICTED_SLOT && !oe_extinpmap[ocp->character])
        return 0;

    start = oe_scsel_max[ocp->group];
    end = oe_scsel_max[ocp->group + 1];
    model = oped_char2modelno[ocp->character];
    SwapDuplicate(model, start, end);
    gstatus.roster.edit[ocp->position] = model;

    if (ocp->group == RESTRICTED_GROUP &&
        !IsSelectable(FindCharacter(gstatus.roster.groups.cast.restricted))) {
        /* FAKEMATCH: single-pass wrapper adds loop-depth weight to the cast-loop index */
        do {
            for (i = 0; i < OPENING_PORTRAITS; i++) {
                if (oe_extinpmap[i] == 1 &&
                    i != FindCharacter(gstatus.roster.groups.cast.other[0]) &&
                    i != FindCharacter(gstatus.roster.groups.cast.other[1])) {
                    gstatus.roster.groups.cast.restricted = oped_char2modelno[i];
                    break;
                }
            }
        } while (0);
    }

    ocp->position++;
    for (i = 0; i < OPENING_GROUPS; i++)
        if (ocp->position < (unsigned int)oe_scsel_max[i + 1])
            break;
    ocp->group = i % OPENING_GROUPS;
    if (ocp->group >= OPENING_EDIT_GROUPS) {
        ocp->position = OPENING_SLOTS;
        ocp->character = OPENING_PORTRAITS;
    } else {
        /* FAKEMATCH: three single-pass wrappers add loop-depth weight to the
           cursor copy's refs so it outranks the cast-loop constant in global-alloc */
        do {
            do {
                do {
                    ocp->character = FindCharacter(gstatus.roster.edit[ocp->position]);
                } while (0);
            } while (0);
        } while (0);
    }
    return 1;
}
