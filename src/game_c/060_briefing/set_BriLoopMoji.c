/* briefing.c: set_BriLoopMoji */
#include "region.h"
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "pc_battle_menu.h"
#endif
#if DW2_REGION >= DW2_REGION_US
typedef struct BriefingBuf {
    unsigned char pad0[0x6320 + BRI_BASE];
    char text[0x40];            /* 0x6320: help line */
    unsigned char pad6360[0x661c + BRI_TAIL - 0x6360];
    int mode6618;               /* 0x661c */
    unsigned char pad6620[0x662c - 0x6620];
    int stage6628;              /* 0x662c */
    unsigned char pad6630[0x66c0 - 0x6630];
    int cursor;                 /* 0x66c0 */
} BriefingBuf;
#else
typedef struct BriefingBuf {
    unsigned char pad0[0x63d8 + BRI_BASE];
    char text[0x40];            /* 0x63d8: help line */
    unsigned char pad6418[0x6618 - 0x6418];
    int mode6618;               /* 0x6618 */
    unsigned char pad661c[0x6628 - 0x661c];
    int stage6628;              /* 0x6628 */
    unsigned char pad662c[0x66c0 - 0x662c];
    int cursor;                 /* 0x66c0 */
} BriefingBuf;
#endif

typedef struct MainData {
    unsigned char pad0[0x3e91];
    unsigned char stage;        /* 0x3e91 */
} MainData;

extern BriefingBuf *brbuf;
extern MainData maindata;
extern char *bf_explain[14];
extern char *bf_stage[8];
extern void KPutsStandard(void);
extern void KWindowPos(int x, int y);
extern int KPutsLoop(char *text);

static __inline__ void bri_strcpy(char *dst, const char *src)
{
    while ((*dst++ = *src++) != 0)
        ;
}

static __inline__ void bri_strcat(char *dst, const char *src)
{
    while (*dst)
        dst++;
    while ((*dst++ = *src++) != 0)
        ;
}

static inline char *stage_explanation(int stage, int mode) { int second = stage + 7; return bf_explain[mode == 1 ? stage + 8 : second]; }
int set_BriLoopMoji(void)
{
    char *text;

    if (brbuf->stage6628 == 0) {
        if (brbuf->cursor == 0 && brbuf->mode6618 == 0) {
#if DW2_REGION >= DW2_REGION_US
            /* US: explanation first, then the stage name and the map hint */
            bri_strcpy(brbuf->text, bf_explain[0]);
            bri_strcat(brbuf->text, bf_stage[maindata.stage]);
#if DW2_REGION == DW2_REGION_FR
            bri_strcat(brbuf->text, ". (Touche L1: Afficher la carte )");
#elif DW2_REGION == DW2_REGION_DE
            bri_strcat(brbuf->text, " (L1-Taste: Karte anzeigen.)");
#else
            bri_strcat(brbuf->text, ". (L1 button: View the map.)");
#endif
#else
            bri_strcpy(brbuf->text, bf_stage[maindata.stage]);
            bri_strcat(brbuf->text, bf_explain[0]);
#endif
        } else if (brbuf->mode6618 == 0) {
            bri_strcpy(brbuf->text, bf_explain[brbuf->cursor == 5 ? 7 : brbuf->cursor]);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        } else if (brbuf->mode6618 == 1 && brbuf->cursor == PC_PAUSE_EXIT_ROW) {
            bri_strcpy(brbuf->text, PC_PAUSE_HELP);
#endif
        } else {
            bri_strcpy(brbuf->text, bf_explain[brbuf->cursor + 1]);
        }
    } else {
        bri_strcpy(brbuf->text, stage_explanation(brbuf->stage6628, brbuf->mode6618));
    }
    text = brbuf->text;
    KPutsStandard();
    KWindowPos(0x260, BRI_LOOP_Y);
    return KPutsLoop(text);
}
