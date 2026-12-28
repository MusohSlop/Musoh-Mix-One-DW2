/* Synthetic skinned interpolation test, from the checkout on the build guest.
   gcc -m64 -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections -Iport/include -Iinclude \
       -DDW2_PLATFORM=1 -DDW2_REGION=1 port/tests/pose_history.c -o "$OUT/pose_history"
   "$OUT/pose_history" */
#define nanosleep pose_test_sleep
#include "../src/render_gpu.c"

static long long test_time;
static int shown_calls, last_id;
volatile int dw2_draw_present_hold;
long long dw2_now_us(void) { return test_time++; }
int pose_test_sleep(const struct dw2_ts *req, struct dw2_ts *rem)
{
    (void)rem;
    test_time += req->tv_nsec / 1000;
    return 0;
}
static void record_show(int id, int x, int y, int w, int h)
{
    (void)x; (void)y; (void)w; (void)h;
    ++shown_calls;
    last_id = id;
}

extern void *calloc(__SIZE_TYPE__, __SIZE_TYPE__);
extern int printf(const char *, ...);
#define CHECK_POSE(v) do { if (!(v)) { printf("pose history failed at line %d\n", __LINE__); return 1; } } while (0)
void *dw2_big_alloc(unsigned int n) { return calloc(1, n); }
void dw2_log(const char *a, const char *b) { printf("%s%s\n", a, b); }

static void sample(u32 id, u32 model, u32 serial, float x, float z, u32 bones)
{
    u32 ids[] = { id, 10, model, 20 };
    float unit[4 * (6 + 8 * 2)] __attribute__((aligned(16))) = {0};
    unit[0] = x;
    __builtin_memcpy(unit + 3, &bones, 4);
    unit[6 * 4] = x;
    unit[9 * 4] = x * z;
    unit[9 * 4 + 3] = z;
    unit[13 * 4] = -x;
    pose_save((const u32 *)unit, (6 + bones * 8) * 16, ids, serial);
}

static int check_scene(void)
{
    u32 fraction = 0, prior_fraction = 0;
    long long due = 1000000, legacy = due;
    int before = 0, after = 0;
    /* A one-time shift in draw readiness, then perfect game cadence.
       Every later field used to drop three slots at this offset. */
    for (int tick = 0; tick < 60; ++tick) {
        long long ready = 1000000 + tick * 16683 + 13000;
        if (scene_reanchor(ready, due, fraction)) {
            due = scene_first_due(ready, due);
            fraction = 0;
        }
        for (int i = 0; i < 4; ++i) {
            due = scene_advance_due(due, &fraction);
            legacy = scene_advance_due(legacy, &prior_fraction);
            before += ready > legacy;
            after += ready > due;
        }
    }
    CHECK_POSE(due == 2017166 && fraction == 0 && before == 180 && !after);
    CHECK_POSE(!scene_reanchor(due + 700, due, fraction));
    CHECK_POSE(scene_reanchor(due + 2000, due, fraction));
    CHECK_POSE(scene_first_due(10, 0) == 8343);
    CHECK_POSE(scene_first_due(12000, 10000) == 12000);
    CHECK_POSE(scene_first_due(14166, 10000) == 14166);
    CHECK_POSE(scene_first_due(14167, 10000) == 18333);
    CHECK_POSE(!scene_first_draw_delay(10000, 9080));
    CHECK_POSE(!scene_first_draw_delay(10000, 10700));
    CHECK_POSE(scene_first_draw_delay(10000, 11500) == 1500);
    CHECK_POSE(scene_first_draw_delay(10000, 13000) == 2083);
    CHECK_POSE(!scene_first_draw_delay(10000, 14167));
    CHECK_POSE(!scene_first_phase(90000, 0, 4, 0, 0));
    CHECK_POSE(!scene_first_phase(10100, 10000, 4, 9000, 0));
    CHECK_POSE(scene_first_phase(19300, 10000, 4, 9000, 0) == 2);
    CHECK_POSE(scene_first_phase(90000, 10000, 4, 9000, 0) == 3);
    CHECK_POSE(scene_first_phase(90000, 10000, 5, 9000, 0) == 4);
    CHECK_POSE(!scene_first_phase(10000, 28500, 5, 9000, 0));
    CHECK_POSE(scene_first_phase(10000, 36000, 4, 9000, 0) == 1);
    CHECK_POSE(!scene_first_phase(10000, 36000, 1, 9000, 0));
    /* A 1.76 s gap with ordinary pictures in between. All four views
       of the new field start on a fresh clock, one slot from now. */
    {
        long long now = 1769871;
        CHECK_POSE(scene_first_phase(now, 10000, 4, 0, 1) == 3);
        CHECK_POSE(scene_first_phase(10000 + 8*4167 - 1, 10000, 4, 0, 0) == 3);
        CHECK_POSE(!scene_first_phase(10000 + 8*4167, 10000, 4, 0, 0));
        CHECK_POSE(!scene_first_phase(now, 10000, 4, 0, 0));
        long long next = scene_first_due(now, 10000);
        u32 carry = 0;
        for (int j = 1; j <= 4; ++j) {
            long long show = scene_deadline(now, &next, &carry, 0);
            CHECK_POSE(show == now + 4166 + (j - 1) * 1000000 / 240);
        }
        CHECK_POSE(!scene_first_phase(now + 16683, next, 4, (u32)now + 12500, 1));
    }
    CHECK_POSE(scene_reanchor(due + 4200, due, fraction));
    /* A drained queue can restart one phase sooner, with no change
       to the deadline of the last phase or the following field. */
    CHECK_POSE(!scene_resume_early(14166, 10000, 5000, 0, 1));
    CHECK_POSE(scene_resume_early(14167, 10000, 10000, 0, 1));
    CHECK_POSE(!scene_resume_early(14167, 10000, 10001, 0, 1));
    CHECK_POSE(!scene_resume_early(20000, 10000, 9000, 1, 1));
    CHECK_POSE(!scene_resume_early(20000, 10000, 9000, 0, 0));
    CHECK_POSE(!scene_resume_early(20000, 0, 9000, 0, 1));
    CHECK_POSE(!scene_resume_early(90000, 10000, 9000, 0, 1));
    CHECK_POSE(scene_resume_early(0x100000005LL, 0xffffdff0LL, 0xffffe000u, 0, 1));
    CHECK_POSE(scene_resume_index(3, 16683, 20000) == 2);
    CHECK_POSE(scene_resume_index(3, 41000, 10000) == 2);
    CHECK_POSE(scene_resume_index(3, 51000, 35000) == 2);
    CHECK_POSE(scene_resume_index(1, 16683, 4200) == 0);
    /* A 41.5 ms input interval at tick 6425. The two fields after it
       arrived on time but previously started 8.6 and 4.1 ms late. */
    {
        long long ready = 100000;
        due = ready - 19259;
        u32 expired = scene_first_phase(ready, due, 4, 76574, 0);
        CHECK_POSE(expired == 3 && scene_resume_early(ready, due, 76574, 0, 1));
        CHECK_POSE(!scene_resume_index(expired, 41512, 23426));
        due = scene_first_due(ready, due);
        fraction = 0;
        for (int field = 0; field < 3; ++field) {
            if (field) {
                CHECK_POSE(!scene_first_phase(ready, due, 4, 76574, 0));
                CHECK_POSE(!scene_reanchor(ready, due, fraction));
            }
            for (int j = 0; j < 4; ++j) {
                long long deadline = scene_deadline(ready, &due, &fraction, !field && !j);
                CHECK_POSE(deadline >= ready - 1000 && due - deadline >= 4166);
            }
            ready += field ? 16200 : 16950;
        }
        CHECK_POSE(due == 149999 && fraction == 80);
    }
    for (u32 n = 4; n <= 5; ++n) {
        for (u32 missed = 1; missed < n; ++missed) {
            long long now = 10000 + missed * 4167;
            u32 first = scene_first_phase(now, 10000, n, 9000, 0);
            int early = scene_resume_early(now, 10000, 9000, 0, 1);
            CHECK_POSE(first == missed && early);
            due = legacy = scene_first_due(now, 10000);
            fraction = prior_fraction = 0;
            for (u32 i = first - early; i < n; ++i) {
                long long deadline = scene_deadline(now, &due, &fraction, i < first);
                if (i >= first) {
                    CHECK_POSE(deadline == legacy);
                    legacy = scene_advance_due(legacy, &prior_fraction);
                } else CHECK_POSE(deadline == now);
                CHECK_POSE(due - deadline >= 4166);
            }
            CHECK_POSE(due == legacy && fraction == prior_fraction);
        }
    }
    /* A translated stage object meets a clipped triangle. A 32 pixel
       shift and a depth change act on their shared corner identically. */
    dw2_scene_projection p = {0};
    gstate st = {0};
    dw2_gpu_vertex v = {0};
    st.ofx = (2048 - 320)*16;
    st.ofy = (2048 - 112)*16;
    st.zscale = 1.0f / 65536;
    p.change[3][0] = 32 * 256;
    p.change[3][2] = 64;
    p.clip[0] = 1.0f / 1024;
    p.az = 4194304;
    p.cz = -32;
    v.x = 360; v.y = 92; v.q = 1.0f/256; v.z = (16384-32)*st.zscale;
    v.s = 12*v.q; v.t = 18*v.q;
    scene_corner(&v, &st, &p);
    CHECK_POSE(v.x == 377.5625f && v.y == 96.0f);
    CHECK_POSE(__builtin_fabsf(v.z - st.zscale*(4194304.0f/320 - 32)) < 0.00001f);
    CHECK_POSE(__builtin_fabsf(v.s/v.q - 12) < 0.001f && __builtin_fabsf(v.t/v.q - 18) < 0.001f);
    /* An offscreen corner can cross zero in the projected coordinate
       system without coming anywhere near the visible left edge. */
    p.change[3][0] = -256.0f*128;
    p.change[3][2] = 0;
    v.x = 320 - 2000; v.q = 1.0f/256;
    scene_corner(&v, &st, &p);
    CHECK_POSE(v.x == 320 - 2128);
    /* A camera against a hill can see a clipped strip and no compute
       cells. Require real terrain on this target, not a menu quad. */
    {
        grun r = {0};
        graw raw[5] = {0};
        r.st.target = 7;
        r.type = 4;
        r.n = 3;
        r.first = 1;
        raw[3].kick = 1;
        for (int i = 1; i < 4; ++i) raw[i].v = v;
        CHECK_POSE(!scene_cpu_terrain(7, &r, 1, raw));
        raw[1].stage = raw[2].stage = raw[3].stage = 1;
        CHECK_POSE(scene_cpu_terrain(7, &r, 1, raw));
        CHECK_POSE(!scene_cpu_terrain(6, &r, 1, raw));
        r.st.skip = 1;
        CHECK_POSE(!scene_cpu_terrain(7, &r, 1, raw));
        r.st.skip = 0;
        raw[3].kick = 0;
        CHECK_POSE(!scene_cpu_terrain(7, &r, 1, raw));
        raw[3].kick = 1;
        raw[2].v.q = 0;
        CHECK_POSE(!scene_cpu_terrain(7, &r, 1, raw));
        raw[2].v = v;
        r.type = 6;
        CHECK_POSE(!scene_cpu_terrain(7, &r, 1, raw));
        r.n = 4;
        raw[4] = raw[3];
        raw[3].kick = 0;
        r.type = 3;
        CHECK_POSE(!scene_cpu_terrain(7, &r, 1, raw));
        r.type = 5;
        CHECK_POSE(scene_cpu_terrain(7, &r, 1, raw));
        raw[1].stage = 0;
        CHECK_POSE(!scene_cpu_terrain(7, &r, 1, raw));
        r.type = 4;
        CHECK_POSE(scene_cpu_terrain(7, &r, 1, raw));
    }
    return 0;
}

/* Two moving actors, a stationary one, an unavailable owner and a
   packet from a different field. Only the moving bones can be skipped
   when the initial blocks are copied. A late view can be the first. */
static float matrices[5][3][4][4];
static unsigned lookups;

dw2_scene_pose dw2_scene_find_pose(const void *owner, unsigned int count)
{
    ++lookups;
    if (owner == (const void *)1 && count == 2)
        return (dw2_scene_pose){ matrices[0], 3, 2, 5 };
    if (owner == (const void *)2 && count == 2)
        return (dw2_scene_pose){ 0, 3, 2, 5 };
    return (dw2_scene_pose){0};
}

void dw2_scene_camera(unsigned int phase, float delta[4][4])
{
    __builtin_memset(delta, 0, 64);
    for (int i = 0; i < 4; ++i) delta[i][i] = 1;
    if (phase == 2) delta[3][0] = 2;
}

static int check_pose_packets(void)
{
    enum { UNITS = 7, HEADER = 14 * 16, SIZE = HEADER + 2 * 64, STRIDE = SIZE + 16 };
    static pose_frame frame;
    u32 src[UNITS][STRIDE/4] = {0}, dest[UNITS][STRIDE/4], expected[UNITS][STRIDE/4];
    const u32 owners[UNITS] = {1, 1, 2, 3, 1, 1, 1};
    u8 *saved = poses.mixed;
    poses.mixed = (u8 *)dest;
    frame.data = (u8 *)src;
    frame.count = UNITS;
    __builtin_memset(dest, 0xed, sizeof dest);
    for (u32 i = 0; i < UNITS; ++i) {
        pose_unit *u = frame.unit + i;
        u->slot = owners[i];
        u->serial = i == 4 ? 6 : 7;
        u->at = STRIDE * i;
        u->size = i == 1 ? STRIDE : SIZE;
        src[i][3] = i == 5 ? 3 : 2;   /* invalid size on the sixth packet */
        src[i][6] = i == 6 ? 0 : DW2_RAW_POSE;
        for (int j = 0; j < 4; ++j)
            ((float *)src[i])[24 + 5*j] = 1;
        __builtin_memset((u8 *)src[i] + HEADER, 0x30 + i, STRIDE - HEADER);
    }
    for (int i = 0; i < 5; ++i)
        __builtin_memset(matrices[i], 0x40 + i, sizeof matrices[i]);

    scene_prepare(&frame, 7);
    CHECK_POSE(lookups == 4 && poses.model_count == 5);
    for (int step = 0; step < 5; ++step) {
        int phase = (step + 2) % 5;
        CHECK_POSE(scene_build(&frame, phase) == 3 && lookups == 4);
        __builtin_memset(expected, 0xed, sizeof expected);
        for (int i = 0; i < UNITS; ++i) {
            __builtin_memcpy(expected[i], src[i], frame.unit[i].size);
            if (i < 5 && phase == 2) ((float *)expected[i])[36] = 2;
            if (i < 2) __builtin_memcpy((u8 *)expected[i] + HEADER, matrices[phase], 128);
        }
        CHECK_POSE(!__builtin_memcmp(expected, dest, sizeof dest));
    }
    poses.model_count = 0;
    poses.mixed = saved;
    return 0;
}

int main(void)
{
    dw2_gpu_skin_row first_row = {0};
    CHECK_POSE(!check_scene());
    CHECK_POSE(!check_pose_packets());
    /* If retention fails on the third unit, the original draw must
       still receive the two units already queued, in order. */
    {
        u32 held[12] = {1,2,3,4,5,6,7,8,9,10,11,12}, tmp[12] = {0};
        sk.units = (u8 *)tmp;
        skin_store(held, 16, (u8 *)held);
        skin_store(held + 4, 16, (u8 *)(held + 4));
        CHECK_POSE(sk.retained == (u8 *)held && sk.used == 32 && tmp[0] == 0);
        skin_store(held + 8, 16, 0);
        CHECK_POSE(!sk.retained && sk.cur == 32 && sk.used == 48 && !__builtin_memcmp(tmp, held, 48));
        __builtin_memset(&sk, 0, sizeof sk);
    }
    const float *b;
    u32 i, n = 14 * 16;
    g_side = 0;
    sample(1, 3, 90, 30, 10, 1);
    sample(2, 4, 1800, 60, 10, 1);
    for (i = 3; i <= 7; ++i)
        sample(i, 1, 12, 40, 10, 1);
    g_side = 1;
    sample(2, 4, 1800, 70, 10, 1);           /* saturated game draw counter */
    sample(1, 3, 91, 34, 10, 1);             /* reordered */
    sample(3, 1, 1, 41, 10, 1);              /* recycled slot */
    sample(4, 1, 13, 340, 10, 1);            /* cut */
    sample(5, 1, 13, 41, -1, 1);             /* behind camera */
    sample(6, 7, 13, 41, 10, 1);             /* new model */
    sample(7, 1, 13, 41, 10, 2);             /* different bone count */
    sample(8, 1, 13, 39, 10, 1);             /* new arrival */
    g_frac = 0.5f;
    pose_mix();
    CHECK_POSE(poses.pairs == 2 && poses.singles == 6);
    b = (const float *)poses.mixed;
    CHECK_POSE(b[0] == 70 && b[6 * 4] == 65 && b[13 * 4] == -65);
    b = (const float *)(poses.mixed + n);
    CHECK_POSE(b[0] == 34 && b[6 * 4] == 32 && b[9 * 4] == 320);
    CHECK_POSE(!__builtin_memcmp(poses.mixed + 2 * n, poses.frame[1].data + 2 * n,
                                  poses.frame[1].bytes - 2 * n));
    g_frac = 0.25f;
    pose_mix();
    CHECK_POSE(b[6 * 4] == 31 && b[9 * 4] == 310);
    /* Two spans that reference the same unit need independent copies of
       the texture indices even when the caller immediately reuses its rows. */
    sk.row = &first_row;
    sk.n = 1; sk.before = 25; sk.used = n; sk.ntex = 2; sk.indices[0] = 1;
    sk.textures[1] = 17; sk.row[0].count = 33;
    pose_capture();
    sk.before = 30; sk.indices[0] = 0; sk.row[0].count = 15;
    pose_capture();
    CHECK_POSE(poses.spans == 2 && poses.rows == 2 && poses.span[0].before == 25);
    CHECK_POSE(poses.span[0].at == poses.frame[1].bytes - n && poses.span[1].at == poses.span[0].at);
    CHECK_POSE(poses.row[0].count == 33 && poses.row[1].count == 15 && poses.index[0] == 1 && !poses.index[1]);
    /* Recreate the tick 4632 byte boundary with valid, synthetic blocks.
       The next cell previously crossed 32 MiB by just 160 bytes. */
    {
        u32 cell[(18 + 4 * 56) * 4] = {0}, actor[(14 + 4 * 36) * 4] = {0};
        pose_frame *f = &poses.frame[g_side];
        scene_capture = 1;
        f->bytes = f->count = 0;
        actor[3] = 36; actor[6] = DW2_RAW_POSE;
        cell[6] = DW2_RAW_STAGE;
        for (i = 0; i < 800; ++i) {
            actor[0] = i;
            CHECK_POSE(pose_save(actor, sizeof actor, 0, 0) == f->data + i * sizeof actor);
        }
        for (i = 0; i < 8526; ++i) {
            cell[0] = i;
            cell[3] = 53 + (i < 2385);
            CHECK_POSE(pose_save(cell, 288 + 64 * cell[3], 0, 0));
        }
        CHECK_POSE(f->count == 800 && f->bytes + poses.stage_bytes == 33550720);
        poses.rows = 286378;
        sk.compact = 2;
        sk.used = sizeof cell;
        cell[3] = 56;
        for (i = 0; i < 9500; ++i) {
            cell[0] = 8526 + i;
            CHECK_POSE(pose_save(cell, sizeof cell, 0, 0));
            if (i == 0) {
                pose_capture();
                CHECK_POSE(poses.span[2].stage && poses.span[2].first == 286378);
                CHECK_POSE(poses.span[2].at + sizeof cell == poses.stage_bytes);
            }
        }
        CHECK_POSE(!g_over[1] && !poses.misses && poses.stage_bytes > (64u << 20));
        CHECK_POSE(*(u32 *)(poses.stage + poses.span[2].at) == 8526);
        CHECK_POSE(*(u32 *)(poses.stage + poses.stage_bytes - sizeof cell) == 18025);
        CHECK_POSE(*(u32 *)(f->data + f->unit[799].at) == 799);
        sk.compact = 1;
        sk.used = sizeof actor;
        poses.rows = 524288;
        pose_capture();
        CHECK_POSE(poses.spans == 4 && !poses.span[3].stage && poses.span[3].at == f->unit[799].at);
        poses.rows = POSE_ROWS;
        pose_capture();
        CHECK_POSE(g_over[1] && poses.misses == 1 && poses.spans == 4);
        g_over[1] = 0;
        poses.stage_bytes = SCENE_STAGE_BYTES - 16;
        CHECK_POSE(!pose_save(cell, sizeof cell, 0, 0));
        CHECK_POSE(g_over[1] && poses.misses == 2 && poses.stage_bytes == SCENE_STAGE_BYTES - 16);
    }
    /* Four previous samples may be waiting when another four or five
       are produced. Keep their deadlines and exclusive colour targets. */
    for (i = 0; i < 1024; ++i) {
        int id = scene_target();
        CHECK_POSE(id >= ID_IC && id < 32 && id != ID_FB && id != ID_IZ);
        CHECK_POSE(g_npend < PEND_MAX && !g_pend_at);
        if (g_npend < 6) CHECK_POSE(id < 16);
        for (int j = 0; j < g_npend; ++j) {
            CHECK_POSE(g_pend[j].id != id);
            CHECK_POSE(g_pend[j].due == i - g_npend + j);
        }
        pend_add(id, 0, 0, 640, 448, i);
        if (g_npend == 8 && (i & 4)) g_pend_at = 4;
        else if (g_npend == 9) g_pend_at = 5;
    }
    CHECK_POSE(!scene_discarded);
    /* Only an actual overflow can displace an image. */
    for (; g_npend - g_pend_at < PEND_MAX; ++i) {
        int id = scene_target();
        pend_add(id, 0, 0, 640, 448, i);
    }
    {
        int oldest = g_pend[0].id;
        CHECK_POSE(scene_target() == oldest);
        CHECK_POSE(scene_discarded == 1 && g_npend == PEND_MAX - 1);
        CHECK_POSE(g_pend[0].due == i - g_npend);
    }
    /* A full queue with the oldest deadline one refresh away must
       present that image before its colour target is used again. */
    {
        static const dw2_gpu_api recorder = { .show = record_show };
        gpu = &recorder;
        g_npend = g_pend_at = 0;
        scene_queue = 1;
        long long due = 4166;
        u32 fraction = 0;
        for (int j = 0; j < PEND_MAX; ++j) {
            int id = scene_target();
            pend_add(id, 0, 0, 640, 448, due);
            due = scene_advance_due(due, &fraction);
        }
        int id = g_pend[0].id;
        u32 discarded = scene_discarded;
        scene_make_room();
        CHECK_POSE(shown_calls == 1 && last_id == id && scene_discarded == discarded);
        CHECK_POSE(test_time >= 4166 && test_time < 4200);
        CHECK_POSE(scene_target() == id);
        CHECK_POSE(g_npend == PEND_MAX - 1 && !g_pend_at);
        scene_make_room();
        CHECK_POSE(shown_calls == 1);
    }
    /* A skin command is visible only once both its metadata and data
       are in the ring. Fall back cleanly if it would wrap or block. */
    {
        static __typeof__(*sendhash) trace;
        static u32 storage[24];
        u32 unit[20];
        for (int i = 0; i < 20; ++i) unit[i] = 41 + i;
        queue = storage;
        q_head = q_tail = 0;
        CHECK_POSE(!dw2_render_try_unit(unit, 3, unit + 12, 2));
        sendhash = &trace;
        trace.on = 1;
        CHECK_POSE(!dw2_render_try_unit(unit, 3, unit + 12, 2));
        trace.on = 0;
        q_tail = 5;
        CHECK_POSE(!dw2_render_try_unit(unit, 3, unit + 12, 2));
        CHECK_POSE(!q_head && !storage[0]);
        q_head = q_tail = QUEUE_QW - 4;
        CHECK_POSE(!dw2_render_try_unit(unit, 3, unit + 12, 2));
        CHECK_POSE(q_head == QUEUE_QW - 4);
        q_head = q_tail = 0;
        CHECK_POSE(dw2_render_try_unit(unit, 3, unit + 12, 2));
        CHECK_POSE(q_head == 5 && !q_tail && !storage[20]);
        CHECK_POSE(!__builtin_memcmp(storage, unit, sizeof unit));
    }
    /* A cell is bit-for-bit the three original commands. A short ring,
       a split command, or send hashing must publish none of it. */
    {
        static u32 storage[52];
        const dw2_uptr addr = 0x1020304050607080ull;
        const u32 block[8] = { 3, 2, 1, 4, 1, 2, DW2_RAW_STAGE, 1 };
        const r_skin_item row[2] = {{.flags=R_SK_STAGE,.count=3},{.flags=R_SK_STAGE,.count=4}};
        const u32 prefix[16] = { 0, 1, RENDER_MARK, 0, RC_OBJECT, 0x50607080, 23, 0x10203040,
                                 0, 3, RENDER_MARK, 0, RC_SKIN_UNIT, 2, 0, 0 };
        const u32 list[8] = { 0, 5, RENDER_MARK, 0, RC_SKIN_LIST, 2, 0, 0 };
        queue = storage;
        q_head = 0; q_tail = 12;
        CHECK_POSE(!dw2_render_try_cell(addr, 23, block, 2, row, 2) && !storage[1] && !q_head);
        q_head = q_tail = QUEUE_QW - 11;
        CHECK_POSE(!dw2_render_try_cell(addr, 23, block, 2, row, 2));
        q_head = 0; q_tail = 13; sendhash->on = 1;
        CHECK_POSE(!dw2_render_try_cell(addr, 23, block, 2, row, 2) && !q_head);
        sendhash->on = 0;
        CHECK_POSE(dw2_render_try_cell(addr, 23, block, 2, row, 2) && q_head == 12);
        CHECK_POSE(!__builtin_memcmp(storage, prefix, sizeof prefix));
        CHECK_POSE(!__builtin_memcmp(storage + 16, block, sizeof block));
        CHECK_POSE(!__builtin_memcmp(storage + 24, list, sizeof list));
        CHECK_POSE(!__builtin_memcmp(storage + 32, row, sizeof row) && !storage[48]);
    }
    /* A queued cell owns its bytes through the last camera sample.
       Neither a queue wrap nor running out of cells can overwrite it. */
    {
        static u32 storage[200];
        u32 block[18 * 4] = {13, 0, 0, 0, 0, 0, DW2_RAW_STAGE};
        const r_skin_item row = {.flags=R_SK_STAGE, .count=3};
        queue = storage;
        q_head = q_tail = QUEUE_QW - 7;
        CHECK_POSE(!dw2_render_try_cell(12, 8, block, 18, &row, 1) && !cells.head);
        q_head = q_tail = 0;
        cells.head = cells.released = ~7u;
        CHECK_POSE(dw2_render_try_cell(12, 8, block, 18, &row, 1));
        CHECK_POSE(q_head == 8 && storage[9] == 1 && storage[13] == 18 &&
                   storage[14] == 2 && storage[15] == 0 && cells.head == 18);
        block[0] = 42;
        CHECK_POSE(*cell_data(0) == 13 && storage[20] == RC_SKIN_LIST);
        cells.consumed = 18;
        cells.head = CELL_QW - 8;
        CHECK_POSE(dw2_render_try_cell(12, 8, block, 18, &row, 1));
        CHECK_POSE(q_head == 34 && storage[32 + 14] == 0 && storage[32 + 16] == 42);
        CHECK_POSE(*cell_data(0) == 13 && cells.head == CELL_QW - 8);
        scene_capture = 1;
        sk.borrowed = 1;
        sk.compact = 2;
        sk.used = sk.lo = 0;
        sk.n = 1;
        poses.stage_bytes = poses.rows = poses.spans = 0;
        u8 *saved = pose_save(cell_data(0), sizeof block, 0, 0);
        skin_store(cell_data(0), sizeof block, saved);
        pose_capture();
        CHECK_POSE(poses.span[0].terrain == (u8 *)cell_data(0));
        CHECK_POSE(*(const u32 *)poses.span[0].terrain == 13);
        sk.borrowed = 0;
        sk.retained = 0;
        cell_release();
        CHECK_POSE(dw2_render_try_cell(12, 8, block, 18, &row, 1));
        CHECK_POSE(q_head == 42 && cells.head == CELL_QW + 18 && *cell_data(0) == 42);
    }
    /* Repeated rows must stop at the first changed material or bad
       count and never cross the end of a span. */
    {
        static dw2_gpu_skin_row out[SK_ROWS];
        r_skin_item r[6] = {0};
        for (int j = 0; j < 6; ++j) {
            r[j].mesh = 0x100000000ull + j * 16;
            r[j].count = 3 + j; r[j].bytes = 80 + j; r[j].bone = j;
        }
        g_st.target = 0; gt[0].gen = 3; dw2_draw_stats[0] = 0;
        sk.row = out; sk.cur = 96; sk.lo = 16; sk.n = 1; sk.indices[0] = 7;
        r[3].wrap = 1;
        CHECK_POSE(skin_repeat(r, 6, 2, 4) == 3);
        CHECK_POSE(sk.n == 4 && dw2_draw_stats[0] == 6 && gt[0].gen == 6);
        for (int j = 0; j < 3; ++j) {
            dw2_gpu_skin_row *a = out + 1 + j;
            CHECK_POSE((dw2_uptr)a->mesh == r[j].mesh && a->mesh_bytes == r[j].bytes &&
                       a->unit == 80 && a->kind == 2 && a->bone == j && a->prim == 4 &&
                       a->count == r[j].count && sk.indices[1 + j] == 7);
        }
        r[3].wrap = 0; r[4].descriptor = 1;
        CHECK_POSE(skin_repeat(r, 6, 0, 3) == 4 && dw2_draw_stats[0] == 11);
        r[1].flags = 1;
        CHECK_POSE(skin_repeat(r, 6, 0, 3) == 1);
        r[1].flags = 0; r[2].count = 257;
        CHECK_POSE(skin_repeat(r, 6, 0, 3) == 2);
        sk.n = SK_ROWS - 1; sk.indices[sk.n - 1] = 5;
        CHECK_POSE(skin_repeat(r, 6, 0, 3) == 1 && sk.n == SK_ROWS && sk.indices[SK_ROWS - 1] == 5);
    }
    printf("pose history and scene target checks passed\n");
    return 0;
}
