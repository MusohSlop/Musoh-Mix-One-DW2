#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned long long u64;
typedef float ModelVector[4] __attribute__((aligned(16)));
typedef struct { int handles[50], used[50]; } FontSlots;
#include "068_stgclear.h"
/* Europe: the stage-clear work areas (cl1buf, cl2buf, cl3buf) have a 256-byte text buffer
 * (64 in Japan and the US), so every member after it is 192 bytes further on. */
#if DW2_REGION >= DW2_REGION_EU
#define STG_TEXT_N 256
#else
#define STG_TEXT_N 64
#endif
/* Germany: each mode-text buffer is 1728 bytes (1440 elsewhere), so later members move 576 bytes. */
#if DW2_REGION == DW2_REGION_DE
#define STG_MODE_N 1728
#else
#define STG_MODE_N 1440
#endif
#define STG_AFTER_TEXT(o) ((o) + STG_TEXT_N - 64 + 2 * (STG_MODE_N - 1440))
#define STG_AFTER_MODES(o) ((o) + 2 * (STG_MODE_N - 1440))
#if DW2_REGION >= DW2_REGION_US
typedef union { short v[STG_XY_W]; u64 words64[2]; } Cl3Pos;
#else
typedef union { short v[STG_XY_W]; unsigned int words[3]; } Cl3Pos;
#endif
struct Cl3Packet { char vif[16]; u64 tag[2]; char background[160]; };
struct Clear3 {
    char modes[2][STG_MODE_N], env[2][144];
    struct Cl3Packet packets[2];
    char backs[2][112];
    FontSlots font;
    char font_tail[64];
    ModelVector direction, position, camera, target;
    char text[STG_TEXT_N];
    int rank[510 * 3];
    int order[10];
    int shown, count;
    char pad[8];
};
typedef struct {
    char pad[10];
    unsigned char name;
    char pad2[5];
    unsigned char side;
} Cl3GroupData;
typedef struct {
    char pad[0x3e];
    short kills;
    int score;
    char pad44[8];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(Cl3GroupData) data;
#else
    Cl3GroupData *data;
#endif
} Cl3Group;

extern struct Clear3 *cl3buf;
extern Cl3Group group_info[2][255];
extern int cl3_data_max[3];
typedef union {
    Cl3Pos rows[2];
    u64 words64[3];
} Cl3RectPair;

extern struct {
    Cl3Pos headings[4];
    Cl3RectPair values[2];
} cl3_mj_xy;
extern const char *cl3_moji[4], *cl3_data[3], *chara_name[256];
extern u64 GR_TAG[2];
extern void *memalign(unsigned, unsigned);
extern void FlushCache(int), setup_View(void);
extern void stgclear_model_init(float *, float *, float *, float *);
extern void g_IntMinMaxClip(int *, int, int), g_set_DefMenuEnv(void *);
extern void g_init_font_moji(FontSlots *), g_set_briefing_stagename(FontSlots *);
extern void g_make_mode_moji_vifgt(void *), g_set_vifcode4(void *, int), g_init_briefing_stagename_back(void *);
extern void g_init_briefing_back(void *), g_strcpy2(char *, const char *);
extern int g_set_font_moji3(FontSlots *, const char *, const short *, int);
extern int g_kPutNum3(void *, char *, const short *, int);

void stgclear3_init(void)
{
    int tmp;
    int i, j, k, n;
    int a, q;
    Cl3Group *g;
    struct Cl3Packet *p;
    union {
        Cl3Pos rect;
        u64 head;
    } xy;

    cl3buf = memalign(16, sizeof(struct Clear3));
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
    setup_View();
    stgclear_model_init(cl3buf->camera, cl3buf->target, cl3buf->direction, cl3buf->position);
    cl3buf->count = 0;
    for (a = 0; a < 2; a++) {
        for (j = 0; j < 255; j++) {
            g = &group_info[a][j];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL(g->data)->side < 5) {
#else
            if (g->data->side < 5) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                cl3buf->rank[cl3buf->count * 3] = DW2_REL(g->data)->name;
#else
                cl3buf->rank[cl3buf->count * 3] = g->data->name;
#endif
                tmp = g->score;
                g_IntMinMaxClip(&tmp, -cl3_data_max[1], cl3_data_max[1]);
                cl3buf->rank[cl3buf->count * 3 + 1] = tmp;
                tmp = g->kills;
                g_IntMinMaxClip(&tmp, 0, cl3_data_max[2]);
                cl3buf->rank[cl3buf->count * 3 + 2] = tmp;
                cl3buf->count++;
            }
        }
    }
    cl3buf->shown = cl3buf->count > 10 ? 10 : cl3buf->count;
    for (a = 0; a < cl3buf->count - 1; a++) {
        int t;
        for (j = 0; j < cl3buf->count - (t = a + 1); j++) {
            tmp = cl3buf->rank[j * 3 + 1];
            k = j + 1;
            if (tmp < cl3buf->rank[k * 3 + 1]) {
                cl3buf->rank[j * 3 + 1] = cl3buf->rank[k * 3 + 1];
                cl3buf->rank[k * 3 + 1] = tmp;
                tmp = cl3buf->rank[j * 3];
                cl3buf->rank[j * 3] = cl3buf->rank[k * 3];
                cl3buf->rank[k * 3] = tmp;
                tmp = cl3buf->rank[j * 3 + 2];
                cl3buf->rank[j * 3 + 2] = cl3buf->rank[k * 3 + 2];
                cl3buf->rank[k * 3 + 2] = tmp;
            }
        }
    }
    for (i = 0; i < cl3buf->count - 1; i = i + n + 1) {
        tmp = cl3buf->rank[i * 3 + 1];
        a = i + 1;
        n = 0;
        while (1) {
            if (a < cl3buf->count && cl3buf->rank[a * 3 + 1] == tmp) n++;
            else break;
            a++;
        }
        for (a = i; a < i + n; a++) {
            for (q = i; q < i + n - (a - i); q++) {
                int l = q + 1;
                tmp = cl3buf->rank[q * 3 + 2];
                if (tmp < cl3buf->rank[l * 3 + 2]) {
                    cl3buf->rank[q * 3 + 2] = cl3buf->rank[l * 3 + 2];
                    cl3buf->rank[l * 3 + 2] = tmp;
                    tmp = cl3buf->rank[q * 3];
                    cl3buf->rank[q * 3] = cl3buf->rank[l * 3];
                    cl3buf->rank[l * 3] = tmp;
                    tmp = cl3buf->rank[q * 3 + 1];
                    cl3buf->rank[q * 3 + 1] = cl3buf->rank[l * 3 + 1];
                    cl3buf->rank[l * 3 + 1] = tmp;
                }
            }
        }
    }
    tmp = cl3buf->rank[1];
    a = 1;
    cl3buf->order[0] = a;
    for (i = 1; i < cl3buf->shown; i++) {
        if (cl3buf->rank[i * 3 + 1] < tmp) {
            tmp = cl3buf->rank[i * 3 + 1];
            a = i + 1;
        }
        cl3buf->order[i] = a;
    }
    g_init_font_moji(&cl3buf->font);
    for (i = 0; i < 2; i++) {
        g_set_DefMenuEnv(cl3buf->env[i]);
        g_make_mode_moji_vifgt(cl3buf->modes[i]);
        p = &cl3buf->packets[i];
        g_set_vifcode4(p, 192);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag (the page's recorder says the tags as calls) */
#else
        p->tag[0] = GR_TAG[0] + 2;
        p->tag[1] = GR_TAG[1];
#endif
        g_init_briefing_stagename_back(p->background);
        g_init_briefing_back(cl3buf->backs[i]);
    }
    g_set_briefing_stagename(&cl3buf->font);
    for (i = 0; i < 4; i++) g_set_font_moji3(&cl3buf->font, cl3_moji[i], cl3_mj_xy.headings[i].v, 0);
    for (i = 0; i < cl3buf->shown; i++) {
        const Cl3RectPair *glyphs = cl3_mj_xy.values;
#if DW2_REGION >= DW2_REGION_US
        const Cl3Pos *r01 = &cl3_mj_xy.values[0].rows[1];
#endif
        const Cl3RectPair *g1 = &cl3_mj_xy.values[1];
#if DW2_REGION >= DW2_REGION_US
        const Cl3Pos *r11 = &cl3_mj_xy.values[1].rows[1];
#endif
        short *v = xy.rect.v;
        tmp = i * 28;
        g_strcpy2(cl3buf->text, cl3_data[0]);
#if DW2_REGION >= DW2_REGION_US
        xy.rect = glyphs[0].rows[0];
#else
        xy.head = glyphs[0].words64[0];
        xy.rect.words[2] = glyphs[0].rows[0].words[2];
#endif
        v[1] += tmp;
        g_kPutNum3(&cl3buf->font, cl3buf->text, xy.rect.v, cl3buf->order[i]);
#if DW2_REGION >= DW2_REGION_US
        xy.rect = *r01;
#else
        xy.rect = glyphs[0].rows[1];
#endif
        v[1] += tmp;
        g_set_font_moji3(&cl3buf->font, chara_name[cl3buf->rank[i * 3]], xy.rect.v, 0);
        g_strcpy2(cl3buf->text, cl3_data[1]);
#if DW2_REGION >= DW2_REGION_US
        xy.rect = g1->rows[0];
#else
        xy.head = g1->words64[0];
        xy.rect.words[2] = g1->rows[0].words[2];
#endif
        v[1] += tmp;
        g_kPutNum3(&cl3buf->font, cl3buf->text, xy.rect.v, cl3buf->rank[i * 3 + 1]);
        g_strcpy2(cl3buf->text, cl3_data[2]);
#if DW2_REGION >= DW2_REGION_US
        xy.rect = *r11;
#else
        xy.rect = glyphs[1].rows[1];
#endif
        v[1] += tmp;
        g_kPutNum3(&cl3buf->font, cl3buf->text, xy.rect.v, cl3buf->rank[i * 3 + 2]);
    }
}
