/* On the build guest, compile with tools/pc_port/check_crowd_motion.sh.
   Exercise the same data through the original game loops and the x64 paths. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "../../src/game_c/010_motion/run_frame_motion.c"
#include "../../src/game_c/037_stageclp/mark_field2.c"
#include "../../src/game_c/036_collisionf/SearchPoly.c"
#include "009_gsfunc.h"

void dw2m_pose_rows(void *, int);
void linear_motion(int *, FrameMotionModel *, unsigned, unsigned, float);
void linear_field(BaseCell *, float, float);
float linear_polygon(FobjPolygon *, CVector *, const float *, float *);
void dw2m_OuterProduct(float *, const float *, const float *);
void sceVu0OuterProduct(CVector *out, const CVector *a, const CVector *b)
{
    dw2m_OuterProduct(out->v, a->v, b->v);
}
unsigned int dw2_heap_changes = 1;
static int tracked = 1;
int dw2_in_heap(__UINTPTR_TYPE__ a) { return a && tracked; }
void *dw2_big_alloc(unsigned n) { return calloc(1, n); }

static unsigned seed = 0x194f72b3;
static unsigned word(void)
{
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

static float number(void) { return (int)word() * 0x1p-25f; }

static void check_polygons(void)
{
    CVector vertices[16];
    CPolygon faces[8];
    FobjPolygon block = { .polygons = faces };
    float p[4], a[4], b[4];
    for (int trial = 0; trial < 50000; trial++) {
        block.count = word() % 9;
        for (int i = 0; i < 16; i++)
            for (int j = 0; j < 4; j++)
                vertices[i].v[j] = number();
        for (int i = 0; i < block.count; i++) {
            faces[i].count = 3 + (word() & 1);
            for (int j = 0; j < 4; j++) {
                faces[i].vertex[j] = word() % 16;
                faces[i].plane.v[j] = number();
            }
            if (i % 3 == 1)
                faces[i].vertex[3] = faces[i].vertex[0];
            if (i == 0 && trial % 4 == 0)
                faces[i].plane.v[1] = 0;
        }
        for (int j = 0; j < 4; j++)
            p[j] = trial % 7 ? number() : vertices[0].v[j];
        memset(a, 0xcd, sizeof a);
        memcpy(b, a, sizeof b);
        float u = linear_polygon(&block, vertices, p, a);
        float v = SearchPoly(&block, vertices, p, b);
        assert(!memcmp(&u, &v, sizeof u));
        assert(!memcmp(a, b, sizeof a));
    }
}

static void check_rotations(void)
{
    GsCoord a[64], b[64];
    float angles[96][4];
    for (int i = 0; i < 96; i++)
        for (int j = 0; j < 4; j++)
            angles[i][j] = number();
    for (int k = 0; k < 10000; k++) {
        int n = word() % 65;
        memset(a, 0, sizeof a);
        for (int i = 0; i < n; i++) {
            a[i].dirty = k % 11 ? (word() & 3) == 0 : 1;
            memcpy(a[i].angles, angles[word() % 96], sizeof a[i].angles);
            if (word() & 1)
                a[i].angles[0] = number();
            if (i % 5 == 0)
                a[i].angles[1] = k & 1 ? 0.0f : -0.0f;
            for (int j = 0; j < 4; j++)
                a[i].translation[j] = number();
        }
        memcpy(b, a, sizeof a);
        _mm_setcsr(k % 3 ? 0xffc0 : 0x9fc0);
        for (int i = 0; i < n; i++) {
            if (b[i].dirty)
                b[i].dirty = 0;
            else
                dw2m_rotzyx_trans(b[i].matrix, b[i].angles, b[i].translation);
        }
        unsigned control = _mm_getcsr();
        dw2m_pose_rows(a, n);
        assert(control == _mm_getcsr());
        assert(!memcmp(a, b, sizeof a));
    }
    _mm_setcsr(0xffc0);
}

static void check_motion(void)
{
    static int stream[2 + 160 * 31];
    FrameMotionModel a = { .bones = 0 }, b = { .bones = 0 };
    MotionBone bones[48], ref[48];
    a.bones = bones;
    b.bones = ref;
    for (int trial = 0; trial < 5000; trial++) {
        int *p = stream + 2;
        unsigned first = trial % 5, last = 33 + trial % 15;
        float frame = trial % 30;
        tracked = trial % 10 != 0;
        if (tracked)
            dw2_heap_changes++;
        stream[0] = trial % 3 ? 108 : 160;
        for (int i = 0; i < stream[0]; i++) {
            unsigned bone = i == 0 ? 0 : word() % 48;
            unsigned channel = i == 0 ? 4 : word() % 8;
            int stride = word() & 1 ? 5 : 1;
            int keys = stride == 1 ? 1 : 6;
            *p++ = bone | channel << 8 | stride << 13 | keys << 18;
            for (int j = 0; j < keys; j++) {
                float *f = (float *)p;
                f[0] = stride == 1 ? number() : 6.0f * j;
                for (int k = 1; k < stride; k++)
                    f[k] = number();
                p += stride;
            }
        }
        for (int i = 0; i < 6; i++) {
            memset(bones, word() & 255, sizeof bones);
            memcpy(ref, bones, sizeof ref);
            if (i == 2) first = 0;
            if (i == 4) frame += 0.5f;
            a.scale = b.scale = number();
            linear_motion(stream, &b, first, last, frame);
            run_frame_motion(stream, &a, first, last, frame);
            assert(!memcmp(ref, bones, sizeof bones));
        }
        /* Cross key boundaries, including an exact key, with a pitch
           wider than the animated bones. The remaining rows and channels
           must retain their initial bits. */
        {
            static float rows[DW2_SCENE_MAX * 48][4][4];
            float times[DW2_SCENE_MAX];
            unsigned int count = 4 + trial % 2;
            a.scale = b.scale = number();
            for (unsigned int k = 0; k < count; ++k) {
                times[k] = (float)(trial % 29) + k * 0.375f;
                memset(rows + k * 48, k + 1, 48 * sizeof *rows);
            }
            dw2_scene_clip(stream, &a, rows, last + 1, 48, times, count);
            for (unsigned int k = 0; k < count; ++k) {
                memset(ref, k + 1, sizeof ref);
                linear_motion(stream, &b, 0, last, times[k]);
                for (int j = 0; j < 48; ++j)
                    assert(!memcmp(rows[k * 48 + j], &ref[j], 32));
            }
        }
    }
}

int Draw_cell[4];
StageLink *NowDtLink, *StLink, *StSciLink, *BsStLink, *BsSciLink, *dw2_stage_link_last;
VuMatrix GsWCMATRIX1, GsWCMATRIX2;
static StageLink links[32];
static BaseCell cells[322];
static struct item { int id, list, type; float x, z; } order[512], reference[512];
static int used;

StageLink *dw2_stage_link_start(unsigned bytes)
{
    assert(bytes == sizeof(StageLink));
    return links;
}

void draw_stage_by_link_base(StageLink *normal, StageLink *scissor)
{
    for (int l = 0; l < 2; l++) {
        for (StageLink *p = l ? scissor : normal; p; p = p->next) {
            assert(used < 511);
            order[used++] = (struct item){ (BaseCell *)p->object - cells, l, p->type, p->z, p->w };
        }
        order[used++] = (struct item){ -1, l, 0, 0, 0 };
    }
}

static int scan(void (*fn)(BaseCell *, float, float), int z)
{
    stage_init_link();
    used = 0;
    fn(cells + Draw_cell[0], Draw_cell[0] * 500.0f, z * 500.0f);
    draw_stage_by_link_base(BsStLink, BsSciLink);
    return used;
}

static void check_field(void)
{
    for (int t = 0; t < 10000; t++) {
        int z = word() % 160;
        Draw_cell[0] = t % 3 ? 0 : word() % 160;
        Draw_cell[1] = t % 3 ? 159 : Draw_cell[0] + word() % (160 - Draw_cell[0]);
        dw2_stage_link_last = links + word() % 32;
        for (int i = 0; i < 322; i++) {
            cells[i].flags = t % 3 == 0 ? 1 : (word() & 1 ? word() : 0);
            cells[i].y = number() * 500.0f;
        }
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) {
                GsWCMATRIX1[i][j] = t % 5 ? number() : 0.0f;
                GsWCMATRIX2[i][j] = number();
            }
        if (t % 7 == 0) {
            unsigned u = word();
            memcpy(&GsWCMATRIX1[0][0], &u, 4);
            u = t & 1 ? 0xff800000u : 0x7fffffffu;
            memcpy(&cells[Draw_cell[0]].y, &u, 4);
        }
        int n = scan(linear_field, z);
        memcpy(reference, order, n * sizeof *order);
        assert(scan(mark_field2, z) == n);
        assert(!memcmp(reference, order, n * sizeof *order));
    }
}

int main(void)
{
    _mm_setcsr(0xffc0);
    check_motion();
    check_field();
    check_polygons();
    check_rotations();
    puts("30000 single and 22500 batched motion samples, 10000 terrain rows, 50000 height queries and 10000 skeletons matched");
    return 0;
}
