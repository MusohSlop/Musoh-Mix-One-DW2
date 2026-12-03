#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "072_mainknj.h"

typedef struct {
    u8 prefix[10];
    u8 character, sub;
    u8 pad0c[2];
    u8 units;
} NameGroupDefinition;

typedef struct {
    u8 prefix[76];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(NameGroupDefinition) definition;
#else
    NameGroupDefinition *definition;
#endif
} NameGroup;

typedef struct {
    u8 name;
    u8 rest[6];
} UnitName;

extern NameGroup group_info[2][255];
extern UnitName unit_data_table[256];
extern char *chara_name[256];
extern unsigned int strlen(const char*);
#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void KPutsReStart(int);   /* as defined */
#else
extern void KPutsReStart(void);
#endif
#else
extern void KPutsReStart(int);
#endif
extern void KanjiLoadUV(char *, int, int);

void MKNJ_InitTex(void)
{
    int i, j, cursor;
    MknjTex *tex;

    for (i = 0, tex = MKNJ_Tex; i < 256; i++, tex++)
        tex->flag = 0;
    tex = MKNJ_Tex;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 255; j++) {
            NameGroup *g = &group_info[i][j];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL(g->definition)->units) {
#else
            if (g->definition->units) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                tex[unit_data_table[DW2_REL(g->definition)->character].name].flag = 1;
#else
                tex[unit_data_table[g->definition->character].name].flag = 1;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                tex[unit_data_table[DW2_REL(g->definition)->sub].name].flag = 1;
#else
                tex[unit_data_table[g->definition->sub].name].flag = 1;
#endif
            }
        }
    }
    cursor = 0;
#if DW2_REGION >= DW2_REGION_US
    for (i = 0, tex = MKNJ_Tex; i < 256; i++, tex++) {
        tex->width = strlen(chara_name[i]);
        if (tex->flag) {
            tex->code = cursor;
            cursor += tex->width;
        } else {
            tex->code = 0;
        }
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    KPutsReStart(0);   /* PC: as the port passed it (the EE left $a0 as it was) */
#else
    KPutsReStart();
#endif
#else
    for (i = 0, tex = MKNJ_Tex; i < 256; i++, tex++) {
        tex->width = strlen(chara_name[i]) >> 1;
        if (tex->flag) {
            if (cursor / 42 != (cursor + tex->width) / 42)
                cursor = (cursor / 42 + 1) * 42;
            tex->code = cursor;
            cursor += tex->width;
        } else {
            tex->code = 0;
        }
    }
    KPutsReStart(cursor);
    for (i = 0, tex = MKNJ_Tex; i < 256; i++, tex++) {
        if (tex->flag) {
            unsigned int code = tex->code;
            KanjiLoadUV(chara_name[i], (code % 42) * 24, (code / 42) * 24);
        }
    }
#endif
}
