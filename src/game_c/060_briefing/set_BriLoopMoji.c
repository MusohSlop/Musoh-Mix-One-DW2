/* briefing.c: set_BriLoopMoji */
typedef struct BriefingBuf {
    unsigned char pad0[0x63d8];
    char text[0x40];            /* 0x63d8: help line */
    unsigned char pad6418[0x6618 - 0x6418];
    int mode6618;               /* 0x6618 */
    unsigned char pad661c[0x6628 - 0x661c];
    int stage6628;              /* 0x6628 */
    unsigned char pad662c[0x66c0 - 0x662c];
    int cursor;                 /* 0x66c0 */
} BriefingBuf;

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

int set_BriLoopMoji(void)
{
    BriefingBuf *b = brbuf;
    char *text;

    if (b->stage6628 == 0) {
        if (b->cursor == 0 && b->mode6618 == 0) {
            bri_strcpy(b->text, bf_stage[maindata.stage]);
            bri_strcat(brbuf->text, bf_explain[0]);
        } else if (b->mode6618 != 0) {
            bri_strcpy(b->text, bf_explain[b->cursor + 1]);
        } else {
            bri_strcpy(b->text, bf_explain[b->cursor == 5 ? 7 : b->cursor]);
        }
    } else {
        if (b->mode6618 == 1) {
            bri_strcpy(b->text, bf_explain[b->stage6628 + 8]);
        } else {
            bri_strcpy(b->text, bf_explain[b->stage6628 + 7]);
        }
    }
    text = brbuf->text;
    KPutsStandard();
    KWindowPos(0x260, 0x190);
    return KPutsLoop(text);
}
