/* Isolated Linux Vulkan test. Use generated headers in $LIN/obj from host_linux/build.sh.
   gcc -O2 -DDW2_HOST_LINUX -Iport/host_linux -Iport/include -I"$LIN/obj" port/tests/skin_reuse.c \
       -l:libSDL2-2.0.so.0 -lpthread -lm -ldl -o "$OUT/skin_reuse"
   xvfb-run -a "$OUT/skin_reuse"
   Synthetic vertices and textures only. The reference submits each triangle independently. */
#include <stdarg.h>
#include <assert.h>
#include <math.h>
#define DW2_POSE_READBACK_TEST
#include "../host_windows/vk.c"

extern int SDL_Init(unsigned flags);
extern void *SDL_CreateWindow(const char *, int, int, int, int, unsigned);
extern int SDL_Vulkan_GetInstanceExtensions(void *, unsigned int *, const char **);
extern int SDL_Vulkan_CreateSurface(void *, void *, void *);
static void *window;
volatile LONG video_frames;
char host_dir[MAX_PATH];

void linux_drawable_size(int *w, int *h) { *w = *h = 128; }
int linux_vk_extensions(const char **names, int max)
{
    unsigned n = max;
    assert(SDL_Vulkan_GetInstanceExtensions(window, &n, names));
    return n;
}
int linux_vk_surface(void *inst, void *ptr) { return SDL_Vulkan_CreateSurface(window, inst, ptr); }
int linux_window_is_front(void) { return 1; }
long long host_now_us(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return 1000000LL * ts.tv_sec + ts.tv_nsec / 1000;
}
void video_post_shot(void *job) {}
void video_gpu_shown(void) {}
int video_option(int n) { return 0; }
void host_fatal(const char *s, ...)
{
    va_list a;
    va_start(a, s);
    vfprintf(stderr, s, a);
    va_end(a);
    fputs("\n", stderr);
    exit(2);
}
void host_log(const char *s, ...)
{
    va_list a;
    va_start(a, s);
    vfprintf(stdout, s, a);
    va_end(a);
    puts("");
}

typedef union { float f[4]; uint32_t u[4]; } vec;
static vec unit[32][14], mesh[13], copies[32][13];
static dw2_gpu_skin_row rows[32];
static uint32_t tex[32], pixels[128 * 128], ref[128 * 128], color[32];
static unsigned char ids[32];

/* Retire only overlapping submissions, even for a reservation spanning
   more than one live interval. Empty command buffers suffice for ownership. */
static void ring_test(void)
{
    int slot[4];
    submit(1, 0, 0);
    V.ring_pos = V.ring_begin = V.ring_safe = 0;
    for (int i = 0; i < 4; i++) {
        cmd();
        slot[i] = V.cb_i;
        assert(ring_alloc(i == 3 ? RING_BYTES - 384 : 128, 16) == i * 128);
        V.unit_size = 32;
        submit(0, 0, 0);
        assert(!V.unit_size);
        if (i < 3) assert(!ring_next_picture());
    }
    assert(ring_next_picture() && !V.ring_pos && !V.ring_begin && !V.ring_safe);
    assert(V.cb_busy[slot[0]] && V.cb_busy[slot[3]]);
    assert(ring_alloc(128, 16) == 0);
    assert(!V.cb_busy[slot[0]] && V.cb_busy[slot[1]] && V.cb_busy[slot[2]] && V.cb_busy[slot[3]]);
    assert(ring_alloc(144, 16) == 128);
    assert(!V.cb_busy[slot[1]] && !V.cb_busy[slot[2]] && V.cb_busy[slot[3]]);
    submit(1, 0, 0);

    /* Test ownership boundaries only. Never dereference offsets beyond
       the actual 96 MiB test allocation. */
    ring_bytes = CROWD_RING;
    ring_field(1);
    V.ring_pos = V.ring_begin = CROWD_RING - (32u << 20);
    uint32_t epoch = V.input_epoch;
    assert(!ring_next_picture());
    ring_field(1);
    assert(V.input_epoch == epoch && V.ring_pos);
    ring_field(2);
    assert(V.input_epoch == epoch + 1 && !V.ring_pos && !V.ring_begin && !V.ring_safe);
    ring_bytes = RING_BYTES;
    V.scene_recent = V.scene_field = 0;
}

/* Read back the two sets of transformed rows in the test only. Compare
   against the render thread's four products in their actual rounding mode. */
static uint32_t seed = 77;
static float sample(void)
{
    seed = seed * 1664525u + 1013904223u;
    return (int32_t)seed * 0x1.8p-27f;
}

static void pose_test(void)
{
    enum { N = 128, ROWS = 256, INPUT = 14 + ROWS, OUTPUT = 6 + ROWS * 2 };
    static vec raw[N][INPUT], result[N][OUTPUT];
    uint32_t old = _mm_getcsr();
    assert(V.pose_pipeline && sizeof result <= V.rbuf_size);
    _mm_setcsr(0xffc0);
    for (int i = 0; i < N; i++) {
        raw[i][0].u[3] = 64;
        raw[i][1].u[2] = DW2_RAW_POSE;
        for (int j = 6; j < INPUT; j++)
            for (int h = 0; h < 4; h++) raw[i][j].f[h] = sample();
        memcpy(result[i], raw[i], 6 * sizeof(vec));
        for (int m = 0; m < 2; m++)
            for (int j = 0; j < ROWS; j++)
                for (int h = 0; h < 4; h++) {
                    vec *x = &raw[i][6 + m * 4];
                    float *y = raw[i][14 + j].f;
                    float value = x[0].f[h] * y[0];
                    for (int r = 1; r < 4; r++) value = value + x[r].f[h] * y[r];
                    result[i][6 + m * ROWS + j].f[h] = value;
                }
    }
    _mm_setcsr(old);
    uint32_t at = ring_alloc(2 * sizeof raw + 8 * N, 16);
    memcpy(V.ring_map + at, raw, sizeof raw);
    V.pose_list = (at + 2 * sizeof raw) / 16;
    V.pose_count = N;
    uint32_t *list = (uint32_t *)(V.ring_map + 16 * V.pose_list);
    for (int i = 0; i < N; i++) {
        list[2 * i] = at / 16 + i * INPUT;
        list[2 * i + 1] = at / 16 + i * OUTPUT;
    }
    VkMemoryBarrier b = { VK_STRUCTURE_TYPE_MEMORY_BARRIER };
    b.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
    b.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         0, 1, &b, 0, 0, 0, 0);
    VkBufferCopy copy = { at, 0, sizeof result };
    vkCmdCopyBuffer(V.cur, V.poses, V.rbuf, 1, &copy);
    submit(1, 0, 0);
    assert(!memcmp(V.rbuf_map, result, sizeof result));
    printf("GPU matched %u bone matrix components\n", N * ROWS * 8);
#ifdef DW2_TEST_CELLS
    extern void stage_case(void *, void *, int);
    static vec cells[N][18 + 4 * 48], projected[N][2 * 48];
    _mm_setcsr(0xffc0);
    for (int i = 0; i < N; i++) stage_case(cells[i], projected[i], i & 1);
    _mm_setcsr(old);
    at = ring_alloc(sizeof cells + 8 * N, 16);
    memcpy(V.ring_map + at, cells, sizeof cells);
    V.pose_list = (at + sizeof cells) / 16;
    V.pose_count = N;
    list = (uint32_t *)(V.ring_map + 16 * V.pose_list);
    for (int i = 0; i < N; i++) {
        list[2 * i] = at / 16 + i * (18 + 4 * 48);
        list[2 * i + 1] = at / 16 + i * 96;
    }
    copy.srcOffset = at;
    copy.size = sizeof projected;
    vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         0, 1, &b, 0, 0, 0, 0);
    vkCmdCopyBuffer(V.cur, V.poses, V.rbuf, 1, &copy);
    submit(1, 0, 0);
    assert(!memcmp(V.rbuf_map, projected, sizeof projected));
    printf("GPU matched %u projected stage vertices including %u recomputed reciprocals\n", N * 48, N * 24);

    /* Same translated shared corner and depth as pose_history.c. The
       unrounded x would land one 1/16 pixel column too far to the right. */
    vec *cell = cells[0];
    memset(cell + 3, 0, 4*sizeof(vec));
    memset(cell + 14, 0, 4*sizeof(vec));
    cell[6] = (vec){ .f = {(2048+40.05f)*256, (2048-20)*256, 4194304-32*256, 256} };
    cell[17] = (vec){ .f = {10,-5,120,256} };
    cell[21].f[3] = 1.0f/256;
    at = ring_alloc(sizeof cells[0] + 16, 16);
    memcpy(V.ring_map + at, cell, sizeof cells[0]);
    V.pose_list = (at + sizeof cells[0])/16;
    V.pose_count = V.has_stage = V.view.projected = 1;
    V.view.change[3][0] = 32*256;
    V.view.change[3][2] = 64;
    V.view.az = 4194304;
    list = (uint32_t *)(V.ring_map + 16*V.pose_list);
    list[0] = list[1] = at/16;
    copy.srcOffset = at;
    copy.size = 2*sizeof(vec);
    vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         0, 1, &b, 0, 0, 0, 0);
    vkCmdCopyBuffer(V.cur, V.poses, V.rbuf, 1, &copy);
    submit(1, 0, 0);
    vec captured[2];
    memcpy(captured, V.rbuf_map, sizeof captured);
    assert(captured[1].u[0] == 32768+921 && captured[1].u[1] == 32768-256);
    assert(captured[0].f[2] == 1.0f/320);
    assert(fabsf(captured[1].f[2] - (4194304.0f/320-32)) < .002f);
    assert(!V.has_stage && !V.view.projected);
    puts("GPU camera matched clipped corner after endpoint rounding");

    /* Only the original field has matching CPU-clipped replacement
       geometry. Translating the camera through a plane must neither
       discard its surviving triangle nor reintroduce a clipped one. */
    for (int pass = 0; pass < 3; ++pass) {
        int outside = pass == 1;
        int farther = pass != 0;
        cell[17].f[0] = outside ? 300 : 250;
        /* Pass 2 moves an uncut triangle farther away, from Z = 4 to -2.4.
           Its retained vertices must stay at the back of the depth buffer. */
        cell[6].f[2] = 4 * 256;
        for (int j = 0; j < 3; ++j) {
            cell[18 + 4*j].f[3] = j;
            cell[21 + 4*j].f[3] = 1.0f/256;
        }
        at = ring_alloc(sizeof cells[0] + 16, 16);
        memcpy(V.ring_map + at, cell, sizeof cells[0]);
        V.pose_list = (at + sizeof cells[0])/16;
        V.pose_count = V.has_stage = V.view.projected = 1;
        V.view.change[3][2] = farther ? 64 : -64;
        V.view.az = 8192;
        list = (uint32_t *)(V.ring_map + 16*V.pose_list);
        list[0] = list[1] = at/16;
        copy.srcOffset = at + 4*sizeof(vec);
        vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                             0, 1, &b, 0, 0, 0, 0);
        vkCmdCopyBuffer(V.cur, V.poses, V.rbuf, 1, &copy);
        submit(1, 0, 0);
        memcpy(captured, V.rbuf_map, sizeof captured);
        assert(captured[0].f[2] == (farther ? 1.0f/320 : 1.0f/192));
        assert(!!(captured[1].u[3] & 32768) == outside);
        assert(fabsf(captured[1].f[2] - (farther ? 0 : 4 + 32.0f/3)) < .0001f);
    }
    puts("GPU terrain kept the original triangle mask and bounded the projected depth");
#endif
}

/* Alternate two non-square material sizes. Exercise wrapping outside
   [0,1] so both the vertex scale and fragment bounds have to agree. */
static void terrain_sizes_test(dw2_gpu_draw d, dw2_gpu_skin s)
{
    vec cell[18 + 4 * 9] = {0};
    dw2_gpu_skin_row row[3];
    unsigned char indices[3] = {0, 1, 0};
    uint32_t table[2], wraps[4], texels[16];
    const int ex[2] = {1, 3}, ey[2] = {2, 1};
    int tables = V.tables;
    cell[0].u[3] = 9;
    cell[1].u[2] = DW2_RAW_STAGE;
    cell[1].f[0] = 255;
    cell[2].f[0] = 128;
    cell[3].f[0] = cell[4].f[1] = cell[6].f[3] = cell[17].f[3] = 1;
    for (int i = 0; i < 2; ++i) {
        for (int k = 0; k < 16; k++) texels[k] = 0x80000000u | ((i*16+k+1)*391721u & 0xffffffu);
        table[i] = gpu_texture(-1, 1<<ex[i], 1<<ey[i], texels);
        wraps[2*i] = (1u << 26) | (ex[i] << 22);
        wraps[2*i+1] = (1u << 26) | (ey[i] << 22);
    }
    for (int i = 0; i < 3; ++i) {
        row[i] = (dw2_gpu_skin_row){0, 0, 3, 2, 3, 3*i, 0};
        for (int j = 0; j < 3; ++j) {
            vec *v = cell + 18 + 4*(3*i+j);
            v[0] = (vec){.f = {40*i + (j == 1 ? 38 : 0), j == 2 ? 48 : 0, 0, j}};
            v[3] = (vec){.f = {j == 1 ? 2.25f : -.25f, j == 2 ? 2.5f : .125f, 0, 1}};
        }
    }
    d.texture = table[0];
    d.tw = 1<<ex[0]; d.th = 1<<ey[0];
    s.textures = table; s.texture_indices = indices;
    s.ntextures = 2; s.wraps = wraps;
    for (int pass = 0; pass < 2; ++pass) {
        memset(ref, 0, sizeof ref);
        gpu_write(0, 0, 0, 128, 128, ref);
        gpu_write(1, 0, 0, 128, 128, ref);
        V.tables = !pass;
        d.target = 0;
        uint32_t before = V.table_draws;
        gpu_skin_draw(&d, 0, &s, row, 3, cell, sizeof cell);
        assert(V.table_draws == before + !pass);
        dw2_gpu_skin single = s;
        single.ntextures = 1; single.wraps = 0;
        dw2_gpu_draw part = d;
        part.target = 1;
        for (int i = 0; i < 3; ++i) {
            int k = indices[i];
            part.texture = table[k]; part.tw = 1<<ex[k]; part.th = 1<<ey[k];
            gpu_skin_draw(&part, 0, &single, row+i, 1, cell, sizeof cell);
        }
        gpu_read(0, 0, 0, 128, 128, pixels);
        gpu_read(1, 0, 0, 128, 128, ref);
        assert(!memcmp(pixels, ref, sizeof ref));
        assert(pixels[3*128+4] != pixels[3*128+44]);
    }
    V.tables = tables;
    puts("Mixed terrain sizes matched individual draws with tables and fallback");

    /* One corner passes the left edge of the 12.4 coordinate range,
       with all three still well left of the viewport. Masking its sign
       would turn this invisible triangle into a stripe across the view. */
    dw2_scene_projection camera = {0};
    s.wraps = 0; s.ntextures = 1;
    s.ofx = 1000 * 16;
    cell[0].u[3] = 3;
    cell[6].f[3] = 8;
    for (int j = 0; j < 3; ++j) {
        vec *v = cell + 18 + j*4;
        v[0].f[0] = (1010 + 10*j)*8;
        v[0].f[1] = (j == 1 ? 110 : 10)*8;
        v[3].f[3] = 1.0f/8;
    }
    memset(ref, 0, sizeof ref);
    for (int pass = 0; pass < 3; ++pass) {
        s.projection = pass ? &camera : 0;
        camera.change[3][0] = (pass == 2 ? 3072 : -1016)*8;
        gpu_write(0, 0, 0, 128, 128, ref);
        gpu_skin_draw(&d, 0, &s, row, 1, cell, (18 + 3*4)*sizeof(vec));
        gpu_read(0, 0, 0, 128, 128, pixels);
        if (!pass) assert(memcmp(pixels, ref, sizeof ref));
        else assert(!memcmp(pixels, ref, sizeof ref));
    }
    puts("Projected terrain stayed outside both edges of the viewport");
}

/* Cross a submission, then recycle both sources of GPU addresses. A
   later view may borrow an input but never the earlier camera's output. */
static void capture_test(dw2_gpu_draw d, dw2_gpu_skin s)
{
    submit(1, 0, 0);
    s.model_frame = 0;
    for (int i = 0; i < 32; i++) rows[i].unit = i * sizeof unit[i];
    assert(packed_rows);
    s.capture_id = 1;
    d.target = 0;
    d.texture = tex[ids[0]];
    for (int pass = 0; pass < 6; pass++) {
        if (pass == 2) mesh_forget();
        if (pass == 3) V.ring_pos = RING_BYTES;
        if (pass == 4) { V.packed_count = PACKED_ROWS; s.capture_id++; }
        if (pass == 5) { V.ring_pos = RING_BYTES; s.capture_id = 1; }
        uint32_t before = V.rows_reused;
        unit[7][9].f[0] += 1;
        gpu_skin_draw(&d, 0, &s, rows, 32, unit, sizeof unit);
        assert(V.rows_reused == before + (pass == 1 || pass == 3 ? 32 : 0));
        if (pass == 1) assert(V.ring_begin == captures[1].table);
        submit(0, 0, 0);
    }
    /* Each texture fallback uses a different subset of these rows. */
    uint32_t before = V.rows_reused;
    gpu_skin_draw(&d, &d, &s, rows, 32, unit, sizeof unit);
    assert(V.rows_reused == before);
    submit(1, 0, 0);
    /* Retire a complete timestamp window, including split submissions.
       Sampling is selected at show boundaries, one show in seven. */
    unsigned start_show = V.shows;
    for (int i = 0; i < 182; i++) {
        gpu_skin_draw(&d, 0, &s, rows, 32, unit, sizeof unit);
        if (i % 3 == 0) submit(0, 0, 0);
        gpu_show(0, 0, 0, 128, 128);
        assert(V.shows == start_show + i + 1);
        assert(V.timed == (V.stamps && (V.verbose || V.shows % 7 == 0)));
    }
    for (int i = 0; i < 7; i++) gpu_show(0, 0, 0, 128, 128);
    assert(!V.scene_recent && V.timed == (V.stamps && (V.verbose || V.shows % 7 == 0)));
#ifdef DW2_TEST_CELLS
    extern void stage_case(void *, void *, int);
    vec cell[2][18 + 4 * 48], expected[2 * 48];
    dw2_gpu_skin_row row[2] = {{0, 0, 3, 2, 3, 0, 0}, {0, 0, 3, 2, 3, 0, sizeof cell[0]}};
    dw2_scene_projection camera = {0};
    stage_case(cell[0], expected, 0);
    stage_case(cell[1], expected, 1);
    s.capture_id = 3;
    s.ntextures = 1;
    gpu_skin_draw(&d, 0, &s, row, 2, cell, sizeof cell);
    assert(V.pose_count == 2 && captures[3].jobs == 2);
    uint32_t *packed = packed_rows + 4 * captures[3].first;
    assert((packed[6] & 0x07ffffffu) * 4 == sizeof cell[0] / 2);
    assert(!packed[8] && packed[9] * 16 == sizeof cell[0]);
    submit(0, 0, 0);
    uint32_t old = captures[3].input, start = V.ring_pos;
    assert(captures[3].original_stage);
    for (int phase = 0; phase < 4; ++phase) {
        uint32_t hits = V.unit_hits;
        gpu_skin_draw(&d, 0, &s, row, 2, cell, sizeof cell);
        assert(!V.pose_count && !V.has_stage && V.ring_pos == start && V.unit_hits == hits + 1);
        int pending = V.cb_i;
        submit(0, 0, 0);
        assert(V.ring_first[pending] <= old && V.ring_end[pending] == start);
    }
    before = V.unit_saved;
    camera.change[3][0] = 32;
    s.projection = &camera;
    gpu_skin_draw(&d, 0, &s, row, 2, cell, sizeof cell);
    assert(V.pose_count == 2 && V.has_stage && V.view.projected);
    uint32_t *list = (uint32_t *)(V.ring_map + 16 * V.pose_list);
    assert(list[0] * 16 == old && list[1] * 16 >= start);
    assert((list[2] - list[0]) * 16 == sizeof cell[0]);
    assert((list[3] - list[1]) * 16 == sizeof cell[0] / 2);
    assert((V.pose_list - list[1]) * 16 == sizeof cell / 2);
    assert(V.unit_saved - before == sizeof cell && V.ring_begin <= old);
    int buffer = V.cb_i;
    submit(0, 0, 0);
    assert(V.ring_first[buffer] <= old && V.ring_end[buffer] > start);
    V.ring_pos = RING_BYTES;
    assert(ring_next_picture());
    before = V.rows_reused;
    gpu_skin_draw(&d, 0, &s, row, 2, cell, sizeof cell);
    assert(V.rows_reused == before + 2 && captures[3].input < old);
    list = (uint32_t *)(V.ring_map + 16 * V.pose_list);
    assert(list[0] == list[1] && 16 * list[0] == captures[3].input);
    assert((list[2] - list[0]) * 16 == sizeof cell[0]);
    assert((list[3] - list[1]) * 16 == sizeof cell[0] / 2);
    assert(!captures[3].original_stage);
    submit(1, 0, 0);
    /* The new lap was seeded by a moved camera. Its output must never
       stand in for an unprojected draw, even with the same capture id. */
    s.projection = 0;
    /* Retire the CPU index independently. Its GPU input can still be
       borrowed, but the next dispatch has to rebuild its cell offsets. */
    V.packed_epoch++;
    packed_rows[4 * captures[3].first + 9] = 0;
    gpu_skin_draw(&d, 0, &s, row, 2, cell, sizeof cell);
    assert(V.pose_count == 2 && V.has_stage && !V.view.projected);
    list = (uint32_t *)(V.ring_map + 16 * V.pose_list);
    assert((list[2] - list[0]) * 16 == sizeof cell[0]);
    submit(1, 0, 0);
#endif
    puts("Captured rows and terrain passed camera changes, fences, fallback and wrap");
}

/* All units use the same texture, each with its own clamp. Compare a combined
   draw with individual submissions, then force the texture table fallback. */
static void mixed_test(dw2_gpu_draw d, dw2_gpu_skin s)
{
    static vec raw[32][18];
    uint32_t wraps[64], palette[16];
    int tables = V.tables;
    for (int i = 0; i < 16; i++) palette[i] = color[i];
    d.texture = gpu_texture(-1, 4, 4, palette);
    d.tw = d.th = 4;
    for (int i = 0; i < 32; i++) {
        unit[i][9].f[0] = (i % 8) * 16;
        unit[i][9].f[1] = (i / 8) * 16;
        memcpy(raw[i], unit[i], 6 * sizeof(vec));
        raw[i][1].u[2] = DW2_RAW_POSE;
        for (int k = 0; k < 4; k++) raw[i][6 + k].f[k] = 1;
        memcpy(raw[i] + 14, unit[i] + 6, 4 * sizeof(vec));
        rows[i].unit = i * sizeof raw[i];
        ids[i] = i;
        tex[i] = d.texture;
        wraps[2*i] = (3u << 20) | ((i & 3) << 10);
        wraps[2*i+1] = (3u << 20) | (((i >> 2) & 3) << 10);
    }
    s.model_frame = 77;
    s.wraps = wraps;
    for (int pass = 0; pass < 2; pass++) {
        V.tables = pass == 0;
        d.target = 0;
        V.ring_pos = RING_BYTES - 128;
        gpu_skin_draw(&d, 0, &s, rows, 32, raw, sizeof raw);
        assert(V.pose_count == 32);
        dw2_gpu_skin one = s;
        one.wraps = 0;
        one.ntextures = 1;
        d.target = 1;
        d.wrap_u = d.wrap_v = 3;
        for (int i = 0; i < 32; i++) {
            dw2_gpu_skin_row item = rows[i];
            item.unit = i * sizeof unit[i];
            d.clamp[1] = i & 3;
            d.clamp[3] = (i >> 2) & 3;
            gpu_skin_draw(&d, 0, &one, &item, 1, unit, sizeof unit);
        }
        gpu_read(0, 0, 0, 128, 128, pixels);
        gpu_read(1, 0, 0, 128, 128, ref);
        assert(!memcmp(pixels, ref, sizeof ref));
        assert(pixels[2 * 128 + 4] != pixels[2 * 128 + 20]);
    }
    V.tables = tables;
    puts("compact pose and mixed wraps matched split draws");
    if (V.visibility) {
        /* Three workgroups. The middle group is entirely outside, the
           first retains 97 of 128 triangles and the last retains 45.
           Layer distinct materials over each other to test draw order. */
        dw2_gpu_skin_row many[301];
        unsigned char indices[301];
        vec poses[33][18];
        VkDrawIndirectCommand command[3];
        VkPipeline pipeline = V.visibility;
        VkMemoryBarrier barrier = { VK_STRUCTURE_TYPE_MEMORY_BARRIER };
        memcpy(poses, raw, sizeof raw);
        memcpy(poses[32], raw[0], sizeof poses[0]);
        poses[32][17].f[0] = 200.0f;
        for (int i = 0; i < 301; i++) {
            many[i] = rows[i % 32];
            many[i].unit = (i >= 97 && i < 256 ? 32 : i % 32) * sizeof poses[0];
            indices[i] = (i * 7 + i / 32) % 32;
        }
        s.texture_indices = indices;
        d.target = 0;
        memset(ref, 0, sizeof ref);
        gpu_write(0, 0, 0, 128, 128, ref);
        gpu_write(1, 0, 0, 128, 128, ref);
        gpu_skin_draw(&d, 0, &s, many, 301, poses, sizeof poses);
        assert(V.vis_count == 1 && V.vis[0].groups == 3);
        VkBufferCopy region = { V.vis[0].push[25] * 4u, 0, sizeof command };
        V.visibility = 0;
        d.target = 1;
        gpu_skin_draw(&d, 0, &s, many, 301, poses, sizeof poses);
        V.visibility = pipeline;
        render_end();
        barrier.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
        vkCmdPipelineBarrier(cmd(), VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                             0, 1, &barrier, 0, 0, 0, 0);
        vkCmdCopyBuffer(V.cur, V.poses, V.rbuf, 1, &region);
        submit(1, 0, 0);
        memcpy(command, V.rbuf_map, sizeof command);
        assert(command[0].vertexCount == 97 * 3 && command[0].instanceCount == 1);
        assert(!command[1].vertexCount && !command[1].instanceCount);
        assert(command[2].vertexCount == 45 * 3 && command[2].instanceCount == 1);
        assert(command[1].firstVertex == command[0].firstVertex + 128 * 3);
        assert(command[2].firstVertex == command[0].firstVertex + 256 * 3);
        gpu_read(0, 0, 0, 128, 128, pixels);
        gpu_read(1, 0, 0, 128, 128, ref);
        assert(!memcmp(pixels, ref, sizeof ref));
        assert(pixels[2 * 128 + 4] != pixels[2 * 128 + 20]);
        puts("indirect visibility matched direct draws, 97/0/45 triangles");
    }
}

/* Project the same attachment into the centre and both sides of the
   expanded picture. Coordinates here are GS pixels, before upscaling. */
static void edge_test(dw2_gpu_draw d, int pad, int scale)
{
    const int offsets[] = {0, -320 - pad, 312 + pad, 312 + pad};
    const uint32_t clear[64] = {0}, solid = 0x804793df;
    dw2_gpu_skin s = { .ofx = (2048 - 320) * 16, .ofy = (2048 - 64) * 16,
                       .zmax = 100, .zscale = .01f };
    dw2_gpu_skin_row batch[128];
    vec bone[14] = {0}, raw[18] = {0};
    uint32_t centre = 0;
    vk_set_scale(scale);
    vk_set_pad(pad);
    rescale();
    gpu_target(2, 640, 128, 1, 0);
    d.target = 2;
    d.texture = gpu_texture(-1, 1, 1, &solid);
    d.sc[2] = 639;
    for (int i = 0; i < 128; i++)
        batch[i] = (dw2_gpu_skin_row){mesh, sizeof mesh, 3, 1, 3, 0, 0};
    bone[0].u[1] = 128;
    bone[0].u[3] = 1;
    bone[1].f[0] = bone[1].f[1] = 100;
    for (int i = 0; i < 4; i++) bone[6+i].f[i] = raw[6+i].f[i] = 1;
    bone[9].f[1] = 2048;
    memcpy(raw, bone, 6 * sizeof(vec));
    raw[1].u[2] = DW2_RAW_POSE;
    for (int pass = 0; pass <= (V.visibility ? 2 : V.pose_pipeline ? 1 : 0); pass++) {
        for (int i = 0; i < 4; i++) {
            int x = 320 + offsets[i];
            d.wide = i != 3;
            bone[9].f[0] = 2048 + offsets[i];
            memcpy(raw + 14, bone + 6, 4 * sizeof(vec));
            gpu_write(2, x, 64, 8, 8, clear);
            gpu_skin_draw(&d, 0, &s, batch, pass == 2 ? 128 : 1,
                          pass ? raw : bone, pass ? sizeof raw : sizeof bone);
            if (pass == 2) assert(V.vis_count == 1);
            gpu_read(2, x, 64, 8, 8, pixels);
            if (!pass && !i) centre = pixels[2 * 8 + 3];
            uint32_t sample = pixels[2 * 8 + 3], expected = pad && !d.wide ? 0 : centre;
            if (!centre || sample != expected)
                fprintf(stderr, "edge: pad %d scale %d pass %d x %d wide %d expected %08x got %08x\n",
                        pad, scale, pass, x, d.wide, expected, sample);
            assert(centre && sample == expected);
        }
    }
}

/* A close-up must clip the portion beyond the camera plane, keep the
   rest, and never fold an outlying corner through the 12.4 coordinate
   range. Exercise both mesh layouts, with and without pose compute. */
static void event_clip_test(dw2_gpu_draw d)
{
    static vec body[19];
    const uint32_t clear[32 * 16] = {0}, solid = 0x804793df;
    dw2_gpu_skin s = { .ofx = (2048 - 320) * 16, .ofy = (2048 - 64) * 16,
                       .zmax = 100, .zscale = .01f };
    dw2_gpu_skin_row batch[128];
    vk_set_scale(1);
    vk_set_pad(240);
    rescale();
    gpu_target(2, 640, 128, 1, 0);
    d.target = 2;
    d.texture = gpu_texture(-1, 1, 1, &solid);
    d.sc[2] = 639;
    d.wide = 1;
    for (int j = 0; j < 3; j++)
        body[9 + 4*j] = mesh[8 + 2*j];   /* positions on the first bone */
    for (int weapon = 0; weapon <= 1; weapon++) {
        for (int i = 0; i < 128; i++)
            batch[i] = (dw2_gpu_skin_row){weapon ? mesh : body, weapon ? sizeof mesh : sizeof body,
                                         3, weapon, 3, 0, 0};
        for (int pass = 0; pass <= (V.visibility ? 2 : V.pose_pipeline ? 1 : 0); pass++) {
            enum { NEAR, WRAP, BEHIND, BREAK };
            for (int kind = NEAR; kind <= BREAK; kind++) {
                vec bone[14] = {0}, raw[18] = {0};
                bone[0].u[1] = 128;
                bone[0].f[2] = 100;
                bone[0].u[3] = 1;
                bone[1].f[0] = bone[1].f[1] = 100;
                bone[1].f[3] = 1;
                for (int j = 0; j < 4; j++) bone[6+j].f[j] = raw[6+j].f[j] = 1;
                bone[9].f[0] = bone[9].f[1] = 2048;
                bone[9].f[2] = 49;
                if (kind == WRAP) {
                    bone[6].f[0] = -4082.0f / 14; /* wraps to +14 in unsigned 12.4 */
                } else if (kind == BEHIND) {
                    /* The last corner is behind the eye. At y=3.5 the
                       triangle meets the near plane at w=0.5, screen y=7. */
                    bone[7].f[3] = -1.0f / 7;
                    bone[7].f[0] = 2048 * bone[7].f[3];
                    bone[7].f[1] = 1 + bone[7].f[0];
                } else if (kind == BREAK) {
                    bone[0].f[0] = 2048;           /* authored ADC bit */
                } else {
                    bone[7].f[2] = 100.0f / 14;   /* top edge at 50, last corner at 150 */
                }
                memcpy(raw, bone, 6 * sizeof(vec));
                raw[1].u[2] = DW2_RAW_POSE;
                memcpy(raw + 14, bone + 6, 4 * sizeof(vec));
                gpu_write(2, 312, 64, 32, 16, clear);
                gpu_skin_draw(&d, 0, &s, batch, pass == 2 ? 128 : 1,
                              pass ? raw : bone, pass ? sizeof raw : sizeof bone);
                if (pass == 2) assert(V.vis_count == 1);
                gpu_read(2, 312, 64, 32, 16, pixels);
                if (kind == BREAK) {
                    assert(!memcmp(pixels, clear, sizeof clear));
                } else if (kind == WRAP) {
                    assert(pixels[2 * 32 + 3] && !pixels[2 * 32 + 10]);
                } else {
                    assert(pixels[2 * 32 + 10] && !pixels[9 * 32 + 10]);
                }
            }
        }
    }
    puts("cinematic body and weapon clipping passed");
}

#include "aa_coverage.h"

/* draw_solid and draw_clears leave out alpha tests, blends and rectangles that cannot matter. Draw the same random
   list with and without them (V.plain) and compare every pixel, alpha and depth included: the depth decides what
   the later draws of a round leave visible. */
static unsigned roll(unsigned n) { seed = seed * 1664525u + 1013904223u; return (seed >> 9) % n; }
static void solid_test(int aa, int pad)
{
    enum { TEX = 10, DRAWS = 24, ROUNDS = 80 };
    static const unsigned char level[8] = { 0, 1, 64, 127, 128, 128, 200, 255 };
    static const int eq[6] = { 0x44, 0x44, 0x88, 0x48, 0x42, 0x64 };
    int handles[TEX], dropped = 0, cleared = 0, unblended = 0, copies = 0;
    static dw2_gpu_vertex v[DRAWS][36];
    static dw2_gpu_draw list[DRAWS];
    static int skins[DRAWS];
    static uint32_t got[2][256 * 128];
    int across = 128 + 2 * pad, scale = V.scale, before = V.pad;
    assert(across <= 256);
    vk_set_scale(1);
    vk_set_pad(pad);
    rescale();
    vk_set_aa(aa);
    gpu_show(0, 0, 0, 128, 128);             /* (a new mode starts with a picture) */
    gpu_target(4, 128, 128, 1, 1);
    gpu_target(5, 128, 128, 1, 1);
    for (int i = 0; i < TEX; i++) {
        uint32_t px[64];
        for (int k = 0; k < 64; k++)
            px[k] = roll(1 << 23) * 2 | (uint32_t)(i < 5 ? 128 : i == 5 ? 255 : level[roll(8)]) << 24;
        handles[i] = gpu_texture(-1, 8, 8, px);
        if (i == 4) { px[0] &= 0xffffffu; gpu_texture_part(handles[i], 3, 2, 1, 1, px); }
    }
    for (int round = 0; round < ROUNDS; round++) {
        for (int i = 0; i < DRAWS; i++) {
            dw2_gpu_draw *d = &list[i];
            int e = eq[roll(6)], whole = !i || !roll(9), n = whole ? 6 : 36, even = roll(3);
            uint32_t rgba = roll(1 << 23) * 2 | (uint32_t)level[roll(8)] << 24;
            memset(d, 0, sizeof *d);
            d->textured = whole ? !roll(4) : roll(5) != 0;
            d->texture = d->textured ? handles[roll(TEX)] : -1;
            d->texels = 1; d->tw = d->th = 8;
            d->texfunc = roll(4); d->texture_alpha = roll(4) != 0; d->linear = roll(2);
            d->wrap_u = roll(4); d->wrap_v = roll(4);
            for (int k = 0; k < 4; k++) d->clamp[k] = roll(8);
            d->atest_on = whole ? !roll(6) : roll(4) != 0;
            d->atest = roll(3) ? 5 + roll(3) : roll(8); d->aref = level[roll(8)];
            d->failed = d->atest_on && !roll(4);
            d->ztest_on = roll(5) != 0;
            d->ztest = whole ? (roll(5) ? R_ALWAYS : R_GEQUAL) : roll(3) ? R_GEQUAL : R_GREATER;
            d->zwrite = roll(4) != 0;
            d->blend_on = whole ? !roll(3) : roll(4) != 0;
            d->blend_a = e & 3; d->blend_b = e >> 2 & 3; d->blend_c = e >> 4 & 3; d->blend_d = e >> 6 & 3;
            d->blend_fixed = level[roll(8)];
            d->fog = !roll(4); d->fogcol = roll(1 << 23);
            d->alpha_bit = !roll(8); d->one_bit_alpha = !roll(8);
            d->wmask = roll(6) ? 15 : roll(16); d->wide = roll(2);
            d->sc[2] = d->sc[3] = 127;
            if (!roll(8)) { d->sc[0] = roll(60); d->sc[3] = 60 + roll(68); }
            d->nv = n;
            if (whole) {
                static const unsigned char cx[6] = { 0, 1, 0, 1, 1, 0 }, cy[6] = { 0, 0, 1, 0, 1, 1 };
                float z = roll(3) ? 0.0f : roll(2) ? 1.0f : .25f, edge = roll(5) ? 128 + pad : 127 - pad;
                for (int k = 0; k < 6; k++)
                    v[i][k] = (dw2_gpu_vertex){ cx[k] ? edge : -pad, cy[k] * 128, z, rgba, cx[k] * 128, cy[k] * 128, 1, 90 };
            } else
                for (int k = 0; k < n; k++) {
                    uint32_t alpha = even || roll(4) ? rgba >> 24 : level[roll(8)];
                    v[i][k] = (dw2_gpu_vertex){ roll(across + 20) - pad - 10.f, roll(150) - 10.f, roll(1000) / 1000.f,
                                                roll(1 << 23) * 2 | alpha << 24, roll(40), roll(40), 1, roll(256) };
                }
            skins[i] = !whole && !roll(3) ? level[roll(8)] | 1 << 8 | roll(2) << 9 : 0;
        }
        for (int side = 0; side < 2; side++) {
            V.plain = side;
            for (int i = 0; i < DRAWS; i++) {
                dw2_gpu_draw d = list[i];
                d.target = side; d.v = v[i];
                d.ztarget = i % 7 == 6 ? -1 : 4 + side;
                if (!side) {
                    scope_clear c;
                    dw2_gpu_draw o = d;
                    int pre, tests = d.atest_on, blends = d.blend_on;
                    draw_solid(&o, texture_low(d.texture, 8, 8, d.wrap_u, d.wrap_v, d.clamp), vertex_low(d.v, d.nv));
                    dropped += tests && !o.atest_on;
                    copies += blends && o.blend_on && !(draw_key(&o, 1, &pre) & 0x100);
                    unblended += d.blend_on && !o.blend_on;
                    cleared += draw_clears(&o, &T[0], d.ztarget < 0 ? 0 : &T[4], &c);
                }
                if (skins[i]) {              /* a model batch, one texture or a table of them, with its second draw */
                    dw2_gpu_skin s = { .zmax = 100, .zscale = .01f, .fst = 1, .textures = (unsigned *)handles,
                                       .texture_indices = ids, .ntextures = skins[i] >> 9 ? TEX : 1 };
                    dw2_gpu_draw f = d;
                    unsigned char which[32];
                    for (int k = 0; k < 32; k++) {
                        which[k] = k % TEX;
                        unit[k][0].u[1] = k < 30 ? 128 : skins[i] & 255;
                    }
                    if (d.texture < 0) { d.texture = f.texture = handles[0]; d.textured = f.textured = 1; }
                    d.failed = 0;
                    f.failed = 1; f.zwrite = 0;
                    s.texture_indices = which;
                    gpu_skin_draw(&d, d.atest_on ? &f : 0, &s, rows, 32, unit, sizeof unit);
                } else
                    gpu_draw(&d);
            }
        }
        V.plain = 0;
        for (int side = 0; side < 2; side++) gpu_read(side, -pad, 0, across, 128, got[side]);
        for (int k = 0; k < across * 128; k++)
            if (got[0][k] != got[1][k]) {
                fprintf(stderr, "solid draws: aa %d pad %d round %d pixel %d,%d is %08x, not %08x\n", aa, pad, round,
                        k % across - pad, k / across, got[0][k], got[1][k]);
                assert(0);
            }
    }
    printf("solid draws matched with aa %d and %d columns beside: %d tests, %d + %d blends and %d clearing rectangles left out\n",
           aa, pad, dropped, unblended, copies, cleared); fflush(stdout);
    assert(dropped > 100 && unblended > 50 && copies > 50 && cleared > 15);
    for (int i = 0; i < 32; i++) unit[i][0].u[1] = 128;
    vk_set_aa(DW2_AA_OFF);
    gpu_show(0, 0, 0, 128, 128);
    vk_set_scale(scale);
    vk_set_pad(before);
    rescale();
}

int main(void)
{
    dw2_gpu_draw d = { .ztarget = -1, .textured = 1, .texfunc = 1, .tw = 1, .th = 1,
                       .texture_alpha = 1, .sc = {0, 0, 127, 127}, .wmask = 15 };
    dw2_gpu_skin s = { .zmax = 100, .zscale = .01f, .textures = tex, .texture_indices = ids, .ntextures = 32 };
    assert(SDL_Init(0x20) == 0);
    window = SDL_CreateWindow("test", 0, 0, 128, 128, 0x10000008u);
    assert(window && vk_init(window, 1, 0, 0) && V.tables);
    ring_test();
    gpu_target(0, 128, 128, 1, 0);
    gpu_target(1, 128, 128, 1, 0);
    for (int j = 0; j < 3; j++) {
        mesh[8 + j * 2].f[0] = j == 1 ? 14 : 0;
        mesh[8 + j * 2].f[1] = j == 2 ? 14 : 0;
        mesh[8 + j * 2].f[2] = mesh[8 + j * 2].f[3] = 1;
    }
    for (int i = 0; i < 32; i++) {
        memcpy(copies[i], mesh, sizeof mesh);
        rows[i] = (dw2_gpu_skin_row){copies[i], sizeof mesh, 3, 1, 3, 0, i * sizeof unit[i]};
        unit[i][0].u[1] = 128;
        unit[i][0].u[3] = 1;
        unit[i][1].f[0] = unit[i][1].f[1] = 100;
        for (int j = 0; j < 4; j++) unit[i][6 + j].f[j] = 1;
        unit[i][9].f[1] = (i / 8) * 16;
        color[i] = 0x80000000u | ((i + 1) * 597113u & 0xffffffu);
        tex[i] = gpu_texture(-1, 1, 1, &color[i]);
        ids[i] = i;
    }
    row_cache = calloc(ROW_CACHE_SIZE, sizeof *row_cache);
    assert(row_cache);
    for (int frame = 0; frame < 5; frame++) {
        if (frame == 2) {
            mesh_forget();
            mesh_pos = MESH_BYTES - 5 * sizeof mesh;
        }
        cmd();   /* The first draw starts in an open command buffer. */
        if (!frame) V.ring_pos = RING_BYTES - 11 * sizeof mesh;
        s.model_frame = 2 * frame + 1;
        for (int i = 0; i < 32; i++) unit[i][9].f[0] = (i % 8) * 16;
        for (int pass = 0; pass < 11; pass++) {
            uint32_t before = V.rows_reused;
            int hit = pass == 1 || pass == 2 || pass == 4 || pass == 6;
            if (pass == 1) for (int i = 0; i < 32; i++) unit[i][9].f[0] += 2;
            if (pass == 3) { unsigned char a = ids[14]; ids[14] = ids[22]; ids[22] = a; }
            if (pass == 5) ++s.model_frame;
            if (pass == 7) { V.ring_pos = RING_BYTES; unit[13][9].f[1] += 1; }
            if (pass == 8) { uint32_t a = rows[9].unit; rows[9].unit = rows[11].unit; rows[11].unit = a; }
            if (pass == 9) s.model_frame = 0;   /* no immutable generation */
            d.target = 0;
            d.texture = tex[ids[0]];
            gpu_skin_draw(&d, 0, &s, rows, 32, unit, sizeof unit);
            if (!frame && !pass) assert(V.mesh_loads == 32 && V.mesh_copies == 2);
            if (frame == 2 && !pass) assert(mesh_count == 32 && mesh_pos == sizeof copies);
            assert(V.rows_reused - before == (hit ? 32 : 0));
            d.target = 1;
            dw2_gpu_skin single = s;
            single.ntextures = 1;
            for (int i = 0; i < 32; i++) {
                dw2_gpu_skin_row one = rows[i];
                one.mesh = mesh;
                d.texture = tex[ids[i]];
                gpu_skin_draw(&d, 0, &single, &one, 1, unit, sizeof unit);
            }
        }
        gpu_read(0, 0, 0, 128, 128, pixels);
        gpu_read(1, 0, 0, 128, 128, ref);
        assert(!memcmp(pixels, ref, sizeof ref));
        assert(pixels[2 * 128 + 4] != pixels[2 * 128 + 20]);
    }
    /* Same address and size in a subsequent call still requires a
       content check, even after all rows shared one mesh. */
    {
        dw2_gpu_skin_row shared[32];
        memcpy(shared, rows, sizeof shared);
        for (int i = 0; i < 32; i++) shared[i].mesh = mesh;
        s.model_frame = 0;
        uint32_t before = V.mesh_loads;
        gpu_skin_draw(&d, 0, &s, shared, 32, unit, sizeof unit);
        assert(V.mesh_loads == before);
        mesh[0].u[0] ^= 1;
        gpu_skin_draw(&d, 0, &s, shared, 32, unit, sizeof unit);
        assert(V.mesh_loads == before + 1);
        mesh[0].u[0] ^= 1;
        gpu_skin_draw(&d, 0, &s, shared, 32, unit, sizeof unit);
        assert(V.mesh_loads == before + 2);
        submit(1, 0, 0);
    }
    printf("row reuse passed, %u cached draws, %u rows\n", V.groups_reused, V.rows_reused);
    if (V.pose_pipeline) {
        pose_test();
        mixed_test(d, s);
        capture_test(d, s);
        terrain_sizes_test(d, s);
    }
    edge_test(d, 0, 1);
    edge_test(d, 107, 5);
    edge_test(d, 240, 1);
    puts("attachment edges matched at 4:3, 16:9 and 21:9");
    event_clip_test(d);
    solid_test(DW2_AA_OFF, 0);
    solid_test(DW2_AA_MSAA4, 0);
    solid_test(DW2_AA_MSAA4, 40);
    aa_test();
    return 0;
}
