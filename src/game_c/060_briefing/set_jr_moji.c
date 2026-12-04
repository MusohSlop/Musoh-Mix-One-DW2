/* briefing.c: set_jr_moji (general name labels, pushed apart vertically) */
#include "region.h"
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
typedef struct FontSlots {
    int handles[50];
    int used[50];
} FontSlots;

typedef struct JrPos {
    float v[4];
} JrPos;

#if DW2_REGION >= DW2_REGION_US
typedef struct JrRect {
    short x, y, w, h;
} JrRect;

/* SLUS_200.79 layout (060_briefing.h): fonts 0xa0 lower, three event markers, count 4 higher */
typedef struct BriefingBuf {
    unsigned char pad0[0x3e20 + BRI_BASE];
    FontSlots fonts;            /* 0x3e20 */
    unsigned char pad3fb0[0x62d0 - 0x3fb0];
    JrPos pos[3];               /* 0x62d0 */
    JrRect rect[44 + BRI_TAIL / 8]; /* 0x6300 (EU: 256-byte text buffers) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    int dw2_text[3];            /* 0x6460: (64-bit) the pointers are kept in dw2_bri_event_data (Bri_init) */
#else
    char *text[3];              /* 0x6460 */
#endif
    unsigned char pad646c[0x6694 - 0x646c];
    int count;                  /* 0x6694 */
} BriefingBuf;
#else
typedef struct JrRect {
    short x, y0, w, y;
} JrRect;

typedef struct BriefingBuf {
    unsigned char pad0[0x3ec0 + BRI_BASE];
    FontSlots fonts;            /* 0x3ec0 */
    unsigned char pad3f88[0x6370 - 0x3f88 - 200];
    JrPos pos[4];               /* 0x6370 */
    JrRect rect[21];            /* 0x63b0 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    int dw2_text[4];            /* 0x6458: (64-bit) the pointers are kept in dw2_bri_event_data (Bri_init) */
#else
    char *text[4];              /* 0x6458 */
#endif
    unsigned char pad6468[0x6690 - 0x6468];
    int count;                  /* 0x6690 */
} BriefingBuf;

#endif

extern BriefingBuf *brbuf;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if __SIZEOF_POINTER__ == 8
/* (64-bit) the event pointers do not fit the buffer's 4-byte words (the marker alphas follow): Bri_init keeps them
   beside it */
extern void *dw2_bri_event_data[4];
#define JR_TEXT(i) ((char *)dw2_bri_event_data[i])
#else
#define JR_TEXT(i) (brbuf->text[i])
#endif
#endif
extern float GsWSMATRIX[4][4];
extern volatile int gScreenX, gScreenY, gResV_div;
extern void sceVu0RotTransPers(int *v0, float m0[4][4], float *v1, int mode);
#if DW2_REGION >= DW2_REGION_US
extern unsigned int KPutsDotStrLen(char *text);
#else
extern int KPutsStrLen(char *text);
#endif
extern void KWindowSetCentering(int);
extern void KWindowPos(int, int);
extern void KWindowSize(int, int);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int size, int pitch);
#else
extern void KWindowMojiSize(int);
#endif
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

#if DW2_REGION >= DW2_REGION_US
static __inline__ int set_font(FontSlots *slots, const char *text, int x, int y, int width, int height, int size,
                               int pitch, int center)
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
    KWindowMojiSize(size, pitch);
    handle = &slots->handles[index];
    *handle = KPuts(text);
    return index;
}

/* SLUS_200.79 rewrite: dot-width labels (at most 608, a second line when wider), sorted by y, kept inside
   98..360 on a 28-dot pitch and pushed below the label above */
void set_jr_moji(void)
{
    int order[4];
    int v[4];
    int i, j, t;
    short y;

    for (i = 0; i < brbuf->count; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        sceVu0RotTransPers(v, GsWSMATRIX, (float *)(i * 16 + (__INTPTR_TYPE__)brbuf + 0x62d0 + BRI_BASE), 0);
#else
        sceVu0RotTransPers(v, GsWSMATRIX, (float *)(i * 16 + (int)brbuf + 0x62d0 + BRI_BASE), 0);
#endif
        v[0] = (v[0] >> 4) - gScreenX;
        t = ((v[1] >> 4) - gScreenY) * gResV_div;
        v[1] = t;
        KWindowMojiSize(14, 36);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        brbuf->rect[i].w = KPutsDotStrLen(JR_TEXT(i)) <= 608 ? KPutsDotStrLen(JR_TEXT(i)) : 608;
#else
        brbuf->rect[i].w = KPutsDotStrLen(brbuf->text[i]) <= 608 ? KPutsDotStrLen(brbuf->text[i]) : 608;
#endif
        brbuf->rect[i].x = v[0] - (brbuf->rect[i].w >> 1);
        brbuf->rect[i].y = v[1] - 30;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        brbuf->rect[i].h = KPutsDotStrLen(JR_TEXT(i)) > 608 ? 36 : 18;
#else
        brbuf->rect[i].h = KPutsDotStrLen(brbuf->text[i]) > 608 ? 36 : 18;
#endif
        if (brbuf->rect[i].x < 16)
            brbuf->rect[i].x = 16;
        if (brbuf->rect[i].x + brbuf->rect[i].w > 624)
            brbuf->rect[i].x = 624 - brbuf->rect[i].w;
    }
    for (i = 0; i < brbuf->count; i++)
        order[i] = i;
    for (i = 0; i < brbuf->count - 1; i++) {
        y = brbuf->rect[order[i]].y;
        for (j = i + 1; j < brbuf->count; j++)
            if (brbuf->rect[order[j]].y < y) {
                t = order[i];
                order[i] = order[j];
                order[j] = t;
                y = brbuf->rect[order[i]].y;
            }
    }
    for (i = 0; i < brbuf->count; i++)
    {
        y = brbuf->rect[order[i]].y;
        if (y < 98 + i * 28)
            brbuf->rect[order[i]].y = 98 + i * 28;
    }
    for (i = 0; i < brbuf->count; i++)
    {
        y = brbuf->rect[order[brbuf->count - i - 1]].y;
        if (y > 360 - i * 28)
            brbuf->rect[order[brbuf->count - i - 1]].y = 360 - i * 28;
    }
    for (i = 0; i < brbuf->count - 1; i++) {
        y = brbuf->rect[order[i]].y;
        y += brbuf->rect[order[i]].h;
        for (j = i + 1; j < brbuf->count; j++) {
            t = brbuf->rect[order[j]].y;
            if (t <= y)
                brbuf->rect[order[j]].y = y;
        }
    }
    for (i = 0; i < brbuf->count; i++)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        set_font(&brbuf->fonts, JR_TEXT(i), brbuf->rect[i].x, brbuf->rect[i].y, brbuf->rect[i].w,
#else
        set_font(&brbuf->fonts, brbuf->text[i], brbuf->rect[i].x, brbuf->rect[i].y, brbuf->rect[i].w,
#endif
                 brbuf->rect[i].h, 14, 18, 0);
}
#else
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        sceVu0RotTransPers(v, GsWSMATRIX, (float *)(i * 16 + (__INTPTR_TYPE__)brbuf + 0x6370 + BRI_BASE), 0);
#else
        sceVu0RotTransPers(v, GsWSMATRIX, (float *)(i * 16 + (int)brbuf + 0x6370 + BRI_BASE), 0);
#endif
        v[0] = (v[0] >> 4) - gScreenX;
        v[1] = ((v[1] >> 4) - gScreenY) * gResV_div;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        brbuf->rect[i].w = KPutsStrLen(JR_TEXT(i)) * 18;
#else
        brbuf->rect[i].w = KPutsStrLen(brbuf->text[i]) * 18;
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        set_font(&brbuf->fonts, JR_TEXT(i), brbuf->rect[i].x, brbuf->rect[i].y, brbuf->rect[i].w, 18, 0);
#else
        set_font(&brbuf->fonts, brbuf->text[i], brbuf->rect[i].x, brbuf->rect[i].y, brbuf->rect[i].w, 18, 0);
#endif
}
#endif
