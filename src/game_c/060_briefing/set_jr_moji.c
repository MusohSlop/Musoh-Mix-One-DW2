/* briefing.c: set_jr_moji (general name labels, pushed apart vertically) */
typedef struct FontSlots {
    int handles[50];
    int used[50];
} FontSlots;

typedef struct JrPos {
    float v[4];
} JrPos;

typedef struct JrRect {
    short x, y0, w, y;
} JrRect;

typedef struct BriefingBuf {
    unsigned char pad0[0x3ec0];
    FontSlots fonts;            /* 0x3ec0 */
    unsigned char pad3f88[0x6370 - 0x3f88 - 200];
    JrPos pos[4];               /* 0x6370 */
    JrRect rect[21];            /* 0x63b0 */
    char *text[4];              /* 0x6458 */
    unsigned char pad6468[0x6690 - 0x6468];
    int count;                  /* 0x6690 */
} BriefingBuf;

extern BriefingBuf *brbuf;
extern float GsWSMATRIX[4][4];
extern volatile int gScreenX, gScreenY, gResV_div;
extern void sceVu0RotTransPers(int *v0, float m0[4][4], float *v1, int mode);
extern int KPutsStrLen(char *text);
extern void KWindowSetCentering(int);
extern void KWindowPos(int, int);
extern void KWindowSize(int, int);
extern void KWindowMojiSize(int);
extern int KPuts(const char *);

static __inline__ int reserve_font(FontSlots *slots)
{
    int i, result = -1;

    for (i = 0; i < 50; ++i)
        if (!slots->used[i]) {
            result = i;
            slots->used[i] = 1;
            break;
        }
    return result;
}

static __inline__ int set_font(FontSlots *slots, const char *text, int x, int y, int width, int height, int center)
{
    int index;
    int *handle;

    if (!*text)
        return -1;
    index = reserve_font(slots);
    if (index < 0)
        return -1;
    KWindowSetCentering(center);
    KWindowPos(x, y);
    KWindowSize(width, height);
    KWindowMojiSize(height);
    handle = &slots->handles[index];
    *handle = KPuts(text);
    return index;
}

void set_jr_moji(void)
{
    int v[4];
    int i, j, k, moved, y, yj, old;

    for (i = 0; i < brbuf->count; i++) {
        /* integer address form: the original adds i*16 to brbuf before the 0x6370 offset
           (sll; addu idx,brbuf; addiu) and loop.c does not strength-reduce it */
        sceVu0RotTransPers(v, GsWSMATRIX, (float *)(i * 16 + (int)brbuf + 0x6370), 0);
        v[0] = (v[0] >> 4) - gScreenX;
        v[1] = ((v[1] >> 4) - gScreenY) * gResV_div;
        brbuf->rect[i].w = KPutsStrLen(brbuf->text[i]) * 18;
        brbuf->rect[i].x = v[0] - (brbuf->rect[i].w >> 1);
        brbuf->rect[i].y = brbuf->rect[i].y0 = v[1] - 30;
        if (brbuf->rect[i].x < 16)
            brbuf->rect[i].x = 16;
        if (brbuf->rect[i].x + brbuf->rect[i].w > 624)
            brbuf->rect[i].x = 624 - brbuf->rect[i].w;
    }
    do {
        moved = 0;
        for (i = 0; i < brbuf->count; i++) {
            y = brbuf->rect[i].y;
            for (j = 0; j < brbuf->count; j++) {
                if (j == i)
                    continue;
                yj = brbuf->rect[j].y;
                if (y < yj + 18 && y >= yj) {
                    old = y;
                    y = (short)(yj + 18);
                    for (k = 0; k < brbuf->count; k++) {
                        if (k == i)
                            continue;
                        if (brbuf->rect[k].y >= old && brbuf->rect[k].y <= y)
                            brbuf->rect[k].y = y + 2;
                    }
                    moved++;
                }
            }
            brbuf->rect[i].y = y;
        }
    } while (moved > 0);
    for (i = 0; i < brbuf->count; i++)
        set_font(&brbuf->fonts, brbuf->text[i], brbuf->rect[i].x, brbuf->rect[i].y, brbuf->rect[i].w, 18, 0);
}
