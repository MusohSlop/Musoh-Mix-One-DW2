#include "072_mainknj.h"

typedef struct {
    u8 prefix[10];
    u8 character, sub;
    u8 pad0c[2];
    u8 units;
} NameGroupDefinition;

typedef struct {
    u8 prefix[76];
    NameGroupDefinition *definition;
} NameGroup;

typedef struct {
    u8 name;
    u8 rest[6];
} UnitName;

extern NameGroup group_info[2][255];
extern UnitName unit_data_table[256];
extern char *chara_name[256];
extern unsigned int strlen(const char*);
extern void KPutsReStart(int);
extern void KanjiLoadUV(char *, int, int);

enum {
    NAME_TEXTURE_COUNT = sizeof(MKNJ_Tex) / sizeof(MKNJ_Tex[0]),
    NAME_GROUP_SIDES = (int)(sizeof(group_info) / sizeof(group_info[0])),
    NAME_GROUPS_PER_SIDE = sizeof(group_info[0]) / sizeof(group_info[0][0]),
    GLYPH_ATLAS_COLUMNS = 42,
    GLYPH_CELL_SIZE = 24
};

void MKNJ_InitTex(void)
{
    int i, cursor;
    MknjTex *tex;
    char **name;
    MknjTex *base = MKNJ_Tex;

    i = NAME_TEXTURE_COUNT - 1;
    tex = base;
    do {
        tex->flag = 0;
        i--;
        tex++;
    } while (i >= 0);

    tex = MKNJ_Tex;
    for (i = 0; i < NAME_GROUP_SIDES; i++) {
        NameGroup *group = group_info[i];
        int n = NAME_GROUPS_PER_SIDE - 1;
        do {
            if (group->definition->units) {
                tex[unit_data_table[group->definition->character].name].flag = 1;
                tex[unit_data_table[group->definition->sub].name].flag = 1;
            }
            n--;
            group++;
        } while (n >= 0);
    }

    cursor = 0;
    i = NAME_TEXTURE_COUNT - 1;
    tex = base;
    name = chara_name;
    do {
        tex->width = strlen(*name) >> 1;
        if (tex->flag) {
            int width = tex->width;
            if (cursor / GLYPH_ATLAS_COLUMNS != (cursor + width) / GLYPH_ATLAS_COLUMNS)
                cursor = (cursor / GLYPH_ATLAS_COLUMNS + 1) * GLYPH_ATLAS_COLUMNS;
            tex->code = cursor;
            cursor += width;
        } else {
            tex->code = 0;
        }
        name++;
        i--;
        tex++;
    } while (i >= 0);

    tex = MKNJ_Tex;
    name = chara_name;
    KPutsReStart(cursor);
    i = NAME_TEXTURE_COUNT - 1;
    do {
        if (tex->flag) {
            unsigned int code = tex->code;
            int glyph_x = (code % GLYPH_ATLAS_COLUMNS) * GLYPH_CELL_SIZE;
            int glyph_y = (code / GLYPH_ATLAS_COLUMNS) * GLYPH_CELL_SIZE;

            KanjiLoadUV(*name, glyph_x, glyph_y);
        }
        name++;
        i--;
        tex++;
    } while (i >= 0);
}
