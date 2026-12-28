/* Link with skin_reuse.c for GPU readback. Compile this file with
   -O2 -ffunction-sections -fdata-sections -DDW2_PLATFORM=1 -DDW2_REGION=1
   -Iport/include -Iinclude and link the host test with -DDW2_TEST_CELLS
   -Wl,--gc-sections. No game files are needed. */
#include <assert.h>
#include <string.h>
#include "../src/native_stage.c"

int dw2_mods[DW2_MOD_COUNT];
int dw2_scene_enabled;
volatile int dw2_skin_compute = 1;
static u32 *capture;
void dw2_log(const char *a, const char *b) { assert(0); }
void r_object(__UINTPTR_TYPE__ name, unsigned int size) {}
void r_skin_unit(const void *p, u32 n, const void *slot, const void *model, u32 generation)
{
    assert(n == 18 + 48 * 4);
    memcpy(capture, p, n * 16);
}
void r_skin_list_send(r_skin_list *list, unsigned int count)
{
    assert(count == 12);
    for (u32 i = 0; i < count; ++i) {
        const r_skin_item *r = list->rows + i;
        assert(r->bone == 4*i && r->count == 4 && (r->flags & R_SK_STAGE));
    }
}

void r_skin_cell(__UINTPTR_TYPE__ name, u32 size, const void *block, u32 n, r_skin_list *list, u32 count)
{
    r_object(name, size);
    r_skin_unit(block, n, 0, 0, 0);
    r_skin_list_send(list, count);
}

static float number(void)
{
    static u32 seed = 78231;
    seed = seed * 1664525u + 1013904223u;
    return (int)seed * 0x1.6p-29f;
}

static void check_stage_depth(void)
{
    /* A one-unit surface separation at 32000 lands inside one 1/16
       bin. The textured CPU path still has enough information to order it. */
    denv.az = 4194304;
    denv.cz = -32;
    float q = 1.0f / 32000;
    u32 z = (u32)((denv.cz + denv.az*q) * 16);
    float farther = 1.0f / 32001;
    assert(z == (u32)((denv.cz + denv.az*farther) * 16));
    assert(stage_depth(z, q) > stage_depth(z, farther));
    assert(stage_depth(z, 1) == z * (1.0f/16));
    assert(stage_depth(z + 2, q) == (z + 2) * (1.0f/16));
    assert(stage_depth((u32)-17, 0) == 0);
    denv.az = denv.cz = 0;
}

static void check_cell_edges(const u32 *image)
{
    static u32 input[IN_QW * 4], saved[IN_QW * 4];
    static gpu_cell cell;
    float w[4];
    u32 clip = 0;
    in_mem = input;
    /* Reject a corrupt final set without consuming the preceding groups. */
    memcpy(input, image, sizeof input);
    input[(1 + 11 * 21) * 4 + 16] = 0xffffffffu;
    memcpy(saved, input, sizeof input);
    assert(!prepare_cell(&cell, &clip));
    assert(!memcmp(input, saved, sizeof input));

    /* All three products and the translation have the same signed zero.
       Compare the packed quad with a scalar triangle at the same depth. */
    for (int k = 0; k < 4; k++) w[k] = st.vf[k][3];
    for (int neg = 0; neg < 2; neg++) {
        for (int k = 0; k < 4; k++) st.vf[k][3] = neg ? -0.0f : 0.0f;
        for (int n = 3; n <= 4; n++) {
            memcpy(input, image, sizeof input);
            input[0] = 1;
            input[20] = n;
            for (int k = 0; k < 4 * n; k++) input[24 + k] = fbits(1.0f);
            assert(prepare_cell(&cell, &clip));
            assert(cell.count == 1 && cell.qwc == 18 + 4 * n);
            for (int k = 0; k < n; k++)
                assert(fbits(cell.data[21 + 4 * k][3]) == (neg ? 0xff7fffffu : 0x7f7fffffu));
        }
    }
    for (int k = 0; k < 4; k++) st.vf[k][3] = w[k];
}

void stage_case(void *input, void *expected, int moved)
{
    static u32 a[IN_QW * 4], b[IN_QW * 4], out[256 * 4];
    u32 *dst = expected;
    u32 c1 = 0, c2 = 0, base = 1;
    check_stage_depth();
    capture = input;
    memset(st_lanes, 15, sizeof st_lanes);
    st_own_I = 1;
    st_I = 255.0f;
    MOD(UNIT_PERCENT) = 100;
    MOD(FOG_PERCENT) = 0;
    for (int i = 0; i < 31; ++i)
        for (int j = 0; j < 4; ++j) st.vf[i][j] = number();
    st.vf[29] = (v4){128,0,72,180};
    if (moved) {
        /* A depth with an exact reciprocal. Poison the cached Q below
           so the readback requires a fresh projection in the shader. */
        st.vf[0][3] = st.vf[1][3] = st.vf[2][3] = 0;
        st.vf[3][3] = 2;
    }
    a[0] = 12;
    for (int i = 0; i < 12; ++i) {
        u32 *h = a + base * 4;
        h[0] = 1;
        h[4] = 2; h[5] = DW2_RUN_PAIRS;
        h[10] = 9; h[14] = 7;
        h[16] = 4; h[17] = DW2_RUN_VERTICES_PRIM; h[18] = i & 1 ? 572 : 636;
        for (int j = 0; j < 64; ++j) h[20+j] = fbits(number());
        base += 21;
    }
    check_cell_edges(a);
    {
        gpu_cell cell;
        u32 clip = 0;
        MOD(UNIT_PERCENT) = 0;
        MOD(FOG_PERCENT) = 100;
        /* prepare_cell consumes the input. Preserve the scalar reference. */
        memcpy(b, a, sizeof a);
        in_mem = b;
        assert(!prepare_cell(&cell, &clip));
        dw2_scene_enabled = 1;
        assert(prepare_cell(&cell, &clip));
        dw2_scene_enabled = 0;
        MOD(UNIT_PERCENT) = 49;
        MOD(FOG_PERCENT) = 51;
    }
    memcpy(b, a, sizeof a);
    in_mem = a;
    assert(third(out, 256, &c1) == 192);
    in_mem = b;
    assert(gpu_third(0, 0, &c2));
    assert(c1 == c2 && !memcmp(a, b, sizeof a));
    if (moved) {
        capture[7] = fbits(1);
        for (int i = 0; i < 48; ++i)
            capture[(18 + 4*i + 3)*4 + 3] = fbits(7);
    }
    for (int i = 0; i < 48; ++i) {
        const u32 *v = out + 64 * (i / 4) + 16 + 12 * (i % 4);
        memcpy(dst, v, 12);
        dst[3] = (v[4] & 255) | (v[5] & 255) << 8 | (v[6] & 255) << 16 | v[7] << 24;
        memcpy(dst + 4, v + 8, 16);
        /* Position XY, flags and fog still follow the VU reference.
           Compare Z before the old XYZF conversion loses the fraction. */
        v4 p;
        memcpy(&p, capture + (18 + 4*i)*4, 16);
        v4 screen = stage_xyz(st.vf[0], st.vf[1], st.vf[2], p) + st.vf[3];
        float z = screen[2] * bitsf(v[2]);
        dst[6] = fbits(z > 0 ? z : 0);
        dst += 8;
    }
}
