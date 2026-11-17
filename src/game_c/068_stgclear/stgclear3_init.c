typedef unsigned long long u64;
typedef union { short v[6]; unsigned int words[3]; } Cl3Pos;
struct Cl3Packet { char vif[16]; u64 tag[2]; char background[160]; };
struct Clear3 {
    char modes[2][1440], env[2][144];
    struct Cl3Packet packets[2];
    char backs[2][112], font[464], model0[16], model1[16], model2[16], model3[16], text[64];
    int rank[510 * 3];
    int order[10];
    int shown, count;
    char pad[8];
};
typedef struct { char pad[0x3e]; short kills; int value; char pad44[8]; unsigned char *data; } Cl3Group;

extern struct Clear3 *cl3buf;
extern Cl3Group group_info[2][255];
extern int cl3_data_max[];
extern Cl3Pos cl3_mj_xy[] __attribute__((aligned(8)));
extern const char *cl3_moji[4], *cl3_data[3], *chara_name[];
extern u64 GR_TAG[2];
extern void *memalign(unsigned, unsigned);
extern void FlushCache(int), setup_View(void), stgclear_model_init(void *, void *, void *, void *);
extern void g_IntMinMaxClip(int *, int, int), g_init_font_moji(void *), g_set_DefMenuEnv(void *);
extern void g_make_mode_moji_vifgt(void *), g_set_vifcode4(void *, int), g_init_briefing_stagename_back(void *);
extern void g_init_briefing_back(void *), g_set_briefing_stagename(void *), g_strcpy2(char *, const char *);
extern int g_set_font_moji3(void *, const char *, const Cl3Pos *, int), g_kPutNum3(void *, const char *, const Cl3Pos *, int);

void stgclear3_init(void)
{
    int tmp;
    int i, j, k, n, m, end;
    Cl3Group *g;
    struct Cl3Packet *p;
    Cl3Pos xy;

    cl3buf = memalign(16, sizeof(struct Clear3));
    FlushCache(0);
    setup_View();
    stgclear_model_init(cl3buf->model2, cl3buf->model3, cl3buf->model0, cl3buf->model1);
    cl3buf->count = 0;
    m = 0;
    do {
        i = m++;
        for (j = 0; j < 255; j++) {
            g = &group_info[i][j];
            if (g->data[16] < 5) {
                cl3buf->rank[cl3buf->count * 3] = g->data[10];
                tmp = g->value;
                g_IntMinMaxClip(&tmp, -cl3_data_max[1], cl3_data_max[1]);
                cl3buf->rank[cl3buf->count * 3 + 1] = tmp;
                tmp = g->kills;
                g_IntMinMaxClip(&tmp, 0, cl3_data_max[2]);
                cl3buf->rank[cl3buf->count * 3 + 2] = tmp;
                cl3buf->count++;
            }
        }
    } while (m < 2);
    cl3buf->shown = cl3buf->count > 10 ? 10 : cl3buf->count;
    for (i = 0; i < cl3buf->count - 1; i = m) {
        m = i + 1;
        for (j = 0; j < cl3buf->count - m; j++) {
            k = j + 1;
            tmp = cl3buf->rank[j * 3 + 1];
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
        n = 0;
        k = i + 1;
        if (k < cl3buf->count && cl3buf->rank[k * 3 + 1] == tmp) {
            do {
                n++;
                k++;
            } while (k < cl3buf->count && cl3buf->rank[k * 3 + 1] == tmp);
        }
        end = i + n;
        for (k = i; k < end; k++) {
            for (j = i; j < end - (k - i); j++) {
                int l = j + 1;
                tmp = cl3buf->rank[j * 3 + 2];
                if (tmp < cl3buf->rank[l * 3 + 2]) {
                    cl3buf->rank[j * 3 + 2] = cl3buf->rank[l * 3 + 2];
                    cl3buf->rank[l * 3 + 2] = tmp;
                    tmp = cl3buf->rank[j * 3];
                    cl3buf->rank[j * 3] = cl3buf->rank[l * 3];
                    cl3buf->rank[l * 3] = tmp;
                    tmp = cl3buf->rank[j * 3 + 1];
                    cl3buf->rank[j * 3 + 1] = cl3buf->rank[l * 3 + 1];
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
    g_init_font_moji(cl3buf->font);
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
    g_set_briefing_stagename(cl3buf->font);
    for (i = 0; i < 4; i++) g_set_font_moji3(cl3buf->font, cl3_moji[i], &cl3_mj_xy[i], 0);
    for (i = 0; i < cl3buf->shown; i++) {
        tmp = i * 28;
        g_strcpy2(cl3buf->text, cl3_data[0]);
        xy = cl3_mj_xy[4];
        xy.v[1] += tmp;
        g_kPutNum3(cl3buf->font, cl3buf->text, &xy, cl3buf->order[i]);
        xy = cl3_mj_xy[5];
        xy.v[1] += tmp;
        g_set_font_moji3(cl3buf->font, chara_name[cl3buf->rank[i * 3]], &xy, 0);
        g_strcpy2(cl3buf->text, cl3_data[1]);
        xy = cl3_mj_xy[6];
        xy.v[1] += tmp;
        g_kPutNum3(cl3buf->font, cl3buf->text, &xy, cl3buf->rank[i * 3 + 1]);
        g_strcpy2(cl3buf->text, cl3_data[2]);
        xy = cl3_mj_xy[7];
        xy.v[1] += tmp;
        g_kPutNum3(cl3buf->font, cl3buf->text, &xy, cl3buf->rank[i * 3 + 2]);
    }
}
