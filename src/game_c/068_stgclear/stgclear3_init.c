typedef unsigned long long u64;
typedef float ModelVector[4] __attribute__((aligned(16)));
typedef struct { int handles[50], used[50]; } FontSlots;
typedef union { short v[6]; unsigned int words[3]; } Cl3Pos;
struct Cl3Packet { char vif[16]; u64 tag[2]; char background[160]; };
struct Clear3 {
    char modes[2][1440], env[2][144];
    struct Cl3Packet packets[2];
    char backs[2][112];
    FontSlots font;
    char font_tail[64];
    ModelVector direction, position, camera, target;
    char text[64];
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
    Cl3GroupData *data;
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
    int i, j, k, n, m, end;
    int a, q;
    Cl3Group *g;
    struct Cl3Packet *p;
    union {
        Cl3Pos rect;
        u64 head;
    } xy;

    cl3buf = memalign(16, sizeof(struct Clear3));
    FlushCache(0);
    setup_View();
    stgclear_model_init(cl3buf->camera, cl3buf->target, cl3buf->direction, cl3buf->position);
    cl3buf->count = 0;
    a = 0;
    do {
        j = 0;
        m = a + 1;
        for (; j < 255; j++) {
            g = &group_info[a][j];
            if (g->data->side < 5) {
                cl3buf->rank[cl3buf->count * 3] = g->data->name;
                tmp = g->score;
                g_IntMinMaxClip(&tmp, -cl3_data_max[1], cl3_data_max[1]);
                cl3buf->rank[cl3buf->count * 3 + 1] = tmp;
                tmp = g->kills;
                g_IntMinMaxClip(&tmp, 0, cl3_data_max[2]);
                cl3buf->rank[cl3buf->count * 3 + 2] = tmp;
                cl3buf->count++;
            }
        }
        a = m;
    } while (a < 2);
    cl3buf->shown = cl3buf->count > 10 ? 10 : cl3buf->count;
    for (a = 0; a < cl3buf->count - 1; a = m) {
        int m2 = a + 1;
        m = m2;
        for (j = 0; j < cl3buf->count - m2; j++) {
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
    for (i = 0; i < cl3buf->count - 1; i = end + 1) {
        tmp = cl3buf->rank[i * 3 + 1];
        k = i + 1;
        n = 0;
        if (k < cl3buf->count && cl3buf->rank[k * 3 + 1] == tmp) {
            do {
                n++;
                k++;
            } while (k < cl3buf->count && cl3buf->rank[k * 3 + 1] == tmp);
        }
        end = i + n;
        for (k = i; k < end; k++) {
            for (q = i; q < end - (k - i); q++) {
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
    cl3buf->order[0] = 1;
    for (i = 1, k = 1; i < cl3buf->shown; i++) {
        if (cl3buf->rank[i * 3 + 1] < tmp) {
            tmp = cl3buf->rank[i * 3 + 1];
            k = i + 1;
        }
        cl3buf->order[i] = k;
    }
    g_init_font_moji(&cl3buf->font);
    for (i = 0; i < 2; i++) {
        g_set_DefMenuEnv(cl3buf->env[i]);
        g_make_mode_moji_vifgt(cl3buf->modes[i]);
        p = &cl3buf->packets[i];
        g_set_vifcode4(p, 192);
        p->tag[0] = GR_TAG[0] + 2;
        p->tag[1] = GR_TAG[1];
        g_init_briefing_stagename_back(p->background);
        g_init_briefing_back(cl3buf->backs[i]);
    }
    g_set_briefing_stagename(&cl3buf->font);
    for (i = 0; i < 4; i++) g_set_font_moji3(&cl3buf->font, cl3_moji[i], cl3_mj_xy.headings[i].v, 0);
    for (i = 0; i < cl3buf->shown; i++) {
        const Cl3RectPair *glyphs = cl3_mj_xy.values;
        tmp = i * 28;
        g_strcpy2(cl3buf->text, cl3_data[0]);
        xy.head = glyphs[0].words64[0];
        xy.rect.words[2] = glyphs[0].rows[0].words[2];
        xy.rect.v[1] += tmp;
        g_kPutNum3(&cl3buf->font, cl3buf->text, xy.rect.v, cl3buf->order[i]);
        xy.rect = glyphs[0].rows[1];
        xy.rect.v[1] += tmp;
        g_set_font_moji3(&cl3buf->font, chara_name[cl3buf->rank[i * 3]], xy.rect.v, 0);
        g_strcpy2(cl3buf->text, cl3_data[1]);
        xy.rect.v[1] += tmp;
        xy.head = glyphs[1].words64[0];
        xy.rect.words[2] = glyphs[1].rows[0].words[2];
        g_kPutNum3(&cl3buf->font, cl3buf->text, xy.rect.v, cl3buf->rank[i * 3 + 1]);
        g_strcpy2(cl3buf->text, cl3_data[2]);
        xy.rect = glyphs[1].rows[1];
        xy.rect.v[1] += tmp;
        g_kPutNum3(&cl3buf->font, cl3buf->text, xy.rect.v, cl3buf->rank[i * 3 + 2]);
    }
}
