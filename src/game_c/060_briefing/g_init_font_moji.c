/* briefing.c: g_init_font_moji */
typedef struct FontMoji {
    int handle[50];
    int active[50];
} FontMoji;

extern void KPutsStandard(void);

void g_init_font_moji(FontMoji *font)
{
    int i;

    KPutsStandard();
    for (i = 49; i >= 0; i--) {
        font->active[i] = 0;
    }
}
