/* port/src/native_model.c: the battle's skinned models drawn without the vector unit (PC build only;
   docs/pc_port/NATIVE_PLAN.md, Step 1; docs/pc_port/native/model_format.md has the data's layout).

   On the PS2, draw_model_vu1 (008_mdlview) sends a unit's packet and its model's blocks to VU1, where MPG_Start's
   INIT_POLY multiplies every bone by the camera and DRAW_POLY turns each batch of vertices into a GS packet: for
   each vertex its texture coordinates, a colour lit by three directional lights and an ambient term, and its
   screen position, blended from two bones by weights already folded into the data, with the depth fog of the
   model's origin and the "do not draw" bit for a triangle beyond the far plane.

   Here the game's packet carries, in place of the unit's upload and the model's blocks, a VIF MARK naming the
   model (0xc000 | slot << 12 | index); when the stream reaches it (vu.c, on the DMA thread, in the stream's
   order), dw2_native_mark computes the model in C, from the same memory the vector unit would read at that moment
   (the unit's packet, the camera InitDrawVU1 put in the stream, the fog constants set_stage_draw_env put there),
   and hands each finished GS packet to the GS as the vector unit's kick would have. No VIF code is interpreted
   and no vector-unit program runs for it.

   Daniel's rule is pixel-identical (2026-11-30): every value is computed as the vector unit computes it (the
   EE's rounding, products and sums rounded one at a time in the program's order), so each GS packet is the one
   the vector unit kicks, word for word, but the fourth word of each STQ, which the GS does not read. A model
   whose arithmetic leaves the finite range is given to the vector unit after all, there and then (its packets
   go into the VIF where the MARK was). Models the game draws outside disp_unit, or whose blocks are not the
   shape described in model_format.md, are the vector unit's as before.

   DW2_NATIVE=models turns it on (a list of families, docs/pc_port/NATIVE_PLAN.md 4.3). DW2_NATIVECHECK=1 computes
   each model here at its MARK and lets the vector unit draw it too, comparing every batch the vector unit kicks
   with the one computed here (the first differences go to the log). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float v4 __attribute__((vector_size(16), may_alias));
typedef int v4i __attribute__((vector_size(16), may_alias));
typedef float v4u __attribute__((vector_size(16), aligned(4), may_alias));

char *getenv(const char *name);
void *dw2_big_alloc(unsigned int size);
void dw2_log(const char *a, const char *b);
int snprintf(char *out, unsigned int size, const char *format, ...);
void dw2_gs_native(const u32 *qw, unsigned int n, unsigned int name, unsigned int size);
void dw2_vif1_data(const void *qw, unsigned int count, int tte);
void dw2_vu1_vf_get(int r, unsigned int out[4]);
void sceVif1PkCnt(void *pk, unsigned int flag);
void sceVif1PkAddCode(void *pk, unsigned int code);
void *sceVif1PkTerminate(void *pk);
void sceVif1PkAlign(void *pk, int bit, int pos);
void sceVif1PkRef(void *pk, const void *addr, unsigned int qwc, unsigned int opt1, unsigned int opt2, unsigned int flag);
extern float GsWSMATRIX[4][4];

/* ---------------------------------------------------------------- switches */

/* DW2_NATIVE (dw2.ini native=): a list of the families done natively, of models, stage, clipped, effects, vu0,
   render, 2d; unset or "all", every one; "none" (or any list without a family), the packet path for it */
int dw2_native_on(const char *family)
{
    static char list[256];
    static int read;
    const char *p;
    int n = 0;
    if (!read) {
        const char *e = getenv("DW2_NATIVE");
        if (!e || !e[0] || !__builtin_strcmp(e, "all"))
            e = "models,stage,clipped,effects,vu0,render,2d";
        int k;
        for (k = 0; e && e[k] && k < (int)sizeof list - 1; k++)
            list[k] = e[k];
        read = 1;
    }
    while (family[n])
        n++;
    for (p = list; *p;) {
        const char *w = p;
        int k = 0;
        while (*p && *p != ',' && *p != ' ')
            p++;
        while (w + k < p && family[k] && w[k] == family[k])
            k++;
        if (k == n && w + k == p)
            return 1;
        if (*p)
            p++;
    }
    return 0;
}

/* ---------------------------------------------------------------- the frame's models

   The game builds a frame's packets in one of two buffers (the word at 0x70003ffc), and the vertical-blank handler
   sends a finished frame's buffer (main_callback). A model to draw here is noted in the frame's table when its
   packet is built and computed when the stream reaches its MARK. The tables are kept in four slots by the frame's
   number, so a stream the DMA thread reads late still finds its own. */
#define SLOTS 4
#define JOBS 4096
#define OUT_QW (64 * 1024)
typedef struct { const u32 *unit; const void *header; const u32 *camera, *fog; float depth; u32 unit_qwc; } njob;
static njob (*jobs)[JOBS];                  /* [SLOTS] (dw2_big_alloc: statics this large would take the game's heap) */
static int njobs[SLOTS];
static int nwjobs[SLOTS];
static int last_parity = -1;
static u32 frames;                           /* frames the game has started building */
static u32 *out;                             /* one model's GS packets, on their way (DMA thread) */

static int slot_now(void)
{
    int p = *(volatile int *)0x70003ffc & 1;
    if (!jobs)
        jobs = dw2_big_alloc(SLOTS * sizeof *jobs);
    if (p != last_parity) {
        last_parity = p;
        frames++;
        njobs[frames & (SLOTS - 1)] = 0;
        nwjobs[frames & (SLOTS - 1)] = 0;
    }
    return (int)(frames & (SLOTS - 1));
}

/* ---------------------------------------------------------------- state from the game's side

   Where the stream holds what the vector unit's registers would hold when a model is drawn:
   * the camera, the GsWSMATRIX copy InitDrawVU1 puts in the stream for INITIALIZE, and the depth range of the
     entry it calls (INITIALIZE_NEAR, _NORMAL or _EVENT);
   * the fog constants base and scale (register vf30 .z .w), which the stage's set-up program loads from the
     quadword set_stage_draw_env puts in the stream (Fog_inf[4], Fog_inf[5]). Other programs overwrite them
     (particles, arrows, the scene engines); in the battle's order (GameLoop) none runs between the stage's set-up
     (draw_stage) and the units' models (disp_unit): the far scene and the shadows are GS packets, and the items
     run the stage's programs, whose MulMatrix loads only .x. So a model is drawn here only inside disp_unit's
     model loop, in a frame whose stage set-up was seen. */
static const u32 *camera_at;
static float depth_range;
static const u32 *fog_at;
static u32 fog_frame;
static int in_units;
unsigned int *dw2_native_camera_words;      /* InitDrawVU1 (PC): where its packet holds the camera */

static u32 camera_frame;
void dw2_native_camera(int entry)
{
    camera_at = dw2_native_camera_words;
    slot_now();
    camera_frame = frames;
    depth_range = entry == 0x0c ? 4185600.0f : entry == 0x0e ? 4192000.0f : 4166400.0f;
}

/* set_stage_draw_env (PC): `words` is the quadword of its packet that holds Fog_inf[4] and Fog_inf[5] in .z .w */
void dw2_native_fog_at(const void *words)
{
    fog_at = (const u32 *)words;
    slot_now();
    fog_frame = frames;
}

void dw2_native_units(int on)
{
    in_units = on;
    if (!on)
        fog_at = 0;
}

/* ---------------------------------------------------------------- the arithmetic

   The vector unit's MULA/MADDA/MADD: a product rounded, then the sum rounded, in the program's order. With the
   EE's rounding mode on the DMA thread (dw2_fpu_mode: toward zero, denormals flushed, exceptions masked) a C
   product and sum round the same way. */
#define SPLAT(x, k) ((v4)__builtin_ia32_shufps((x), (x), (k) * 0x55))
static __inline__ v4 ld(const void *p) { return *(const v4u *)p; }

static __inline__ v4 mat4_mul(const v4 *rows, v4 b)        /* rows[0]*b.x + rows[1]*b.y + rows[2]*b.z + rows[3]*b.w */
{
    v4 acc = rows[0] * SPLAT(b, 0);
    acc = acc + rows[1] * SPLAT(b, 1);
    acc = acc + rows[2] * SPLAT(b, 2);
    return acc + rows[3] * SPLAT(b, 3);
}

/* the VU's FTOI0/FTOI4: x times 1 or 16, truncated, the positive overflow saturated */
static __inline__ v4i ftoi(v4 x, float scale)
{
    v4 sc = x * (v4){ scale, scale, scale, scale };
    v4i r = (v4i)__builtin_ia32_cvttps2dq(sc);
    return r ^ (v4i)(sc >= (v4){ 2147483648.0f, 2147483648.0f, 2147483648.0f, 2147483648.0f });
}

static __inline__ int finite_lane(float f)
{
    u32 u;
    __builtin_memcpy(&u, &f, 4);
    return ((u >> 23) & 0xff) != 0xff;
}

static __inline__ int finite3(v4 x) { return finite_lane(x[0]) && finite_lane(x[1]) && finite_lane(x[2]); }
static __inline__ int finite4(v4 x) { return finite3(x) && finite_lane(x[3]); }

/* ---------------------------------------------------------------- a skinned model

   The unit's packet (draw_model_vu1's `temp_s4`, uploaded to VU data from quadword 4):
     qw 0-3    FLUSH, DIRECT 3: the GIF tag and the A+D writes of TEX0 and ALPHA (sent to the GS as they are)
     qw 4      the UNPACK of what follows
     qw 5-8    the light-direction matrix (normal to light space), SetLightWithLocal
     qw 9-12   the light-colour matrix: three light colours and the ambient
     qw 13     .y added to every batch's TEX0 word .y (the palette's place), .z the bones, .w the alpha
     qw 14 ..  four rows per bone: the bone's matrix (local to world)
   The model's blocks (header->references): batches of [UNPACK V4-32 n to 0 +TOPS][n quadwords][MSCAL 0x00 or
   0x10] (0x00, INIT_POLY, for the first: it falls through into DRAW_POLY). A batch:
     qw 0-2    a GIF tag and two A+D writes (qw 2: TEX0, its .y moved by the unit's qw 13 .y)
     qw 3      the vertices' GIF tag; .x & 0x7fff the vertex count
     qw 4 ..   per vertex S, T and the quadword offsets of its two bones' rows (in .z and .w)
     then      per vertex four quadwords: normal and position, each as two parts already weighted for the two
               bones (n0, n1, p0, p1); n0.w is the vertex's fog offset
   The kicked packet: qw 0-3 as given (qw 2 moved), then per vertex STQ (S, T, 1), RGBA (the lit colour, the
   unit's alpha), XYZF2 (screen x, y, z times 16, and (fog + n0.w) times 16 with the ADC bit when the triangle
   ending here lies beyond the far plane). */
typedef struct { u32 first, qwc; const u32 *data; u32 last; } nref;
typedef struct { u32 tag[2]; u32 reserved, ref_count; const nref *refs; } nheader;

#define MAX_BONES 64
static v4 light_rows[MAX_BONES * 4];         /* per bone: rows 0-2 of the normal transform (row 3 unused) */
static v4 screen_rows[MAX_BONES * 4];        /* per bone: the four rows to the screen */
static unsigned int stats[4];                /* drawn natively; given to the vector unit: shape, range, not ours */
static int unit_ok;                          /* the last unit's MARK was drawn here (its weapons follow it) */
static const u32 *unit_drawn;
static float unit_fog;

/* the model's blocks are this program's batches (game thread, when the packet is built) */
static int model_shape(const nheader *h)
{
    u32 r;
    if (!h->ref_count)
        return 0;
    for (r = 0; r < h->ref_count; r++) {
        const u32 *w = h->refs[r].data;
        u32 nw = h->refs[r].qwc * 4, i = 0;
        while (i < nw) {
            u32 code = w[i], n;
            if (code == 0) {                      /* NOP */
                i++;
                continue;
            }
            if (((code >> 24) & 0x7f) != 0x6c || (code & 0x3ff) != 0 || !(code & 0x8000))
                return 0;                         /* UNPACK V4-32 to 0 with TOPS, else not this program's batch */
            n = (code >> 16) & 0xff;
            if (!n) n = 256;
            if (i + 1 + n * 4 + 1 > nw)
                return 0;
            if (w[i + 1 + n * 4] != 0x14000000u && w[i + 1 + n * 4] != 0x14000002u)
                return 0;                         /* MSCAL INIT_POLY or DRAW_POLY */
            if (4 + 5 * (w[i + 1 + 12] & 0x7fff) > n)
                return 0;
            i += 1 + n * 4 + 1;
        }
    }
    return 1;
}

/* one batch at `in`, its packet at `o`; the quadwords written, or 0 if a value left the finite range */
static u32 draw_batch(const u32 *in, u32 *o, const u32 *unit, float fog, float depth)
{
    const u32 *qw13 = unit + 13 * 4;
    u32 count = in[12] & 0x7fff, j, clip = 0;
    float w26 = depth < 0 ? -depth : depth;
    v4 c12 = ld(unit + 9 * 4), c13 = ld(unit + 10 * 4), c14 = ld(unit + 11 * 4), c15 = ld(unit + 12 * 4);
    const v4 lim = { 255.0f, 255.0f, 255.0f, 255.0f }, zero = { 0, 0, 0, 0 };
    {   /* the header: qw 2 .y plus the unit's qw 13 .y (as floats, then back to an integer) */
        float y = (float)(s32)in[9] + (float)(s32)qw13[1];
        __builtin_memcpy(o, in, 64);
        o[9] = (u32)ftoi((v4){ 0, y, 0, 0 }, 1.0f)[1];
    }
    for (j = 0; j < count; j++) {
        const u32 *e = in + (4 + j) * 4;
        const u32 *d = in + (4 + count + 4 * j) * 4;     /* (the data follows a VIF word: 4-byte aligned) */
        u32 a = e[2] & 0xffff, b = e[3] & 0xffff, *v = o + (4 + 3 * j) * 4, f = 0;
        v4 n0 = ld(d), n1 = ld(d + 4), p0 = ld(d + 8), p1 = ld(d + 12), nrm, col, pos, scr;
        v4i ci, pi;
        float w, qv, w18;
        if (a + 3 >= MAX_BONES * 4 || b + 3 >= MAX_BONES * 4)
            return 0;
        /* normal: rows 0-2 of bone a times n0, of bone b times n1 */
        nrm = light_rows[a] * SPLAT(n0, 0);
        nrm = nrm + light_rows[a + 1] * SPLAT(n0, 1);
        nrm = nrm + light_rows[a + 2] * SPLAT(n0, 2);
        nrm = nrm + light_rows[b] * SPLAT(n1, 0);
        nrm = nrm + light_rows[b + 1] * SPLAT(n1, 1);
        nrm = nrm + light_rows[b + 2] * SPLAT(n1, 2);
        if (!finite3(nrm))
            return 0;
        nrm = __builtin_ia32_maxps(nrm, zero);
        /* colour */
        col = c12 * SPLAT(nrm, 0);
        col = col + c13 * SPLAT(nrm, 1);
        col = col + c14 * SPLAT(nrm, 2);
        col = col + c15;
        if (!finite3(col))
            return 0;
        col = __builtin_ia32_minps(col, lim);
        /* position: the four rows of bone a times p0, of bone b times p1 */
        pos = screen_rows[a] * SPLAT(p0, 0);
        pos = pos + screen_rows[a + 1] * SPLAT(p0, 1);
        pos = pos + screen_rows[a + 2] * SPLAT(p0, 2);
        pos = pos + screen_rows[a + 3] * SPLAT(p0, 3);
        pos = pos + screen_rows[b] * SPLAT(p1, 0);
        pos = pos + screen_rows[b + 1] * SPLAT(p1, 1);
        pos = pos + screen_rows[b + 2] * SPLAT(p1, 2);
        pos = pos + screen_rows[b + 3] * SPLAT(p1, 3);
        if (!finite4(pos) || !finite_lane(n0[3]))
            return 0;
        w = pos[3];
        if (w == 0.0f) {                          /* the VU's division by zero: the largest value, w's sign */
            u32 u, sg;
            __builtin_memcpy(&sg, &w, 4);
            u = (sg & 0x80000000u) | 0x7f7fffffu;
            __builtin_memcpy(&qv, &u, 4);
        } else {
            qv = 1.0f / w;
        }
        if (pos[0] > w26) f |= 1; if (pos[0] < -w26) f |= 2;
        if (pos[1] > w26) f |= 4; if (pos[1] < -w26) f |= 8;
        if (pos[2] > w26) f |= 16; if (pos[2] < -w26) f |= 32;
        clip = ((clip << 6) | f) & 0xffffffu;
        w18 = fog + n0[3];
        if (clip & 0x010410u)                     /* this vertex and the two before beyond the far plane */
            w18 = w18 + 2048.0f;
        scr = pos * (v4){ qv, qv, qv, qv };
        ci = ftoi(col, 1.0f);
        pi = ftoi(scr, 16.0f);
        v[0] = e[0];                              /* STQ: S, T, 1 */
        v[1] = e[1];
        v[2] = 0x3f800000u;
        v[3] = 0;
        v[4] = (u32)ci[0];                        /* RGBA */
        v[5] = (u32)ci[1];
        v[6] = (u32)ci[2];
        v[7] = qw13[3];
        v[8] = (u32)pi[0];                        /* XYZF2 */
        v[9] = (u32)pi[1];
        v[10] = (u32)pi[2];
        v[11] = (u32)ftoi((v4){ w18, 0, 0, 0 }, 16.0f)[0];
    }
    return 4 + 3 * count;
}

/* ---------------------------------------------------------------- the check (DW2_NATIVECHECK)

   At a model's MARK its batches are computed and kept by where their data lies; the vector unit then draws the
   model, and each of its kicks is compared with the batch that came from the same data (the UNPACK that brought
   it, vu.c). */
int dw2_native_checking;
const u32 *dw2_vu_unpack_src;
#define CHECK_N 512
static struct { const u32 *in; u32 at, n; } check_batch[CHECK_N];
static int check_n;
static unsigned int checked, mismatched;

void dw2_native_check(const unsigned char *mem, unsigned int addr, unsigned int size)
{
    int k;
    u32 j;
    for (k = 0; k < check_n; k++)
        if (check_batch[k].in == dw2_vu_unpack_src)
            break;
    if (k == check_n)
        return;
    checked++;
    for (j = 0; j < check_batch[k].n * 4; j++) {
        u32 vu = *(const u32 *)(mem + ((addr * 16 + j * 4) & (size - 1))), mine = out[check_batch[k].at * 4 + j];
        if (j >= 16 && (j - 16) % 12 == 3)
            continue;                                   /* STQ's fourth word: not the GS's */
        if (vu != mine) {
            if (++mismatched <= 20) {
                char line[160];
                snprintf(line, sizeof line, "batch at %08x, quadword %u word %u: the vector unit %08x, here %08x (%u checked, %u differ)",
                         (u32)dw2_vu_unpack_src, j / 4, j % 4, vu, mine, checked, mismatched);
                dw2_log("native check: ", line);
            }
            return;
        }
    }
    if (checked % 100000 == 0) {
        char line[96];
        snprintf(line, sizeof line, "%u batches checked, %u differ", checked, mismatched);
        dw2_log("native check: ", line);
    }
}

/* ---------------------------------------------------------------- at the MARK (DMA thread) */

/* compute job `jb` into `out`; the blocks' ends (per reference) in ends[]; 0 if a value left the finite range */
static int compute(const njob *jb, u32 *ends)
{
    const u32 *unit = jb->unit;
    const nheader *h = (const nheader *)jb->header;
    u32 nb = unit[13 * 4 + 2], k, r, used = 0;
    float fog;
    v4 nl[4], wsr[4];
    if (!nb || nb > MAX_BONES)
        return 0;
    /* INIT_POLY: every bone through the light-direction matrix and through the camera */
    for (r = 0; r < 4; r++) {
        nl[r] = ld(unit + (5 + r) * 4);
        wsr[r] = ld(jb->camera + r * 4);
    }
    for (k = 0; k < nb * 4; k++) {
        v4 row = ld(unit + (14 + k) * 4);
        light_rows[k] = mat4_mul(nl, row);
        screen_rows[k] = mat4_mul(wsr, row);
    }
    {   /* the fog of the model: its origin's depth (bone 0's row 3 .w, at least 1) */
        float w = screen_rows[3][3], qv, t, base, scale;
        if (jb->fog) {
            __builtin_memcpy(&base, jb->fog + 2, 4);
            __builtin_memcpy(&scale, jb->fog + 3, 4);
        } else {                                  /* vf30 as the vector unit holds it here (see dw2_native_skinned) */
            u32 r30[4];
            dw2_vu1_vf_get(30, r30);
            __builtin_memcpy(&base, &r30[2], 4);
            __builtin_memcpy(&scale, &r30[3], 4);
        }
        if (!(w > 1.0f))
            w = 1.0f;
        qv = 1.0f / w;
        t = scale * qv;
        t = t + base;
        if (t > 255.0f) t = 255.0f;
        if (!(t > 0.0f)) t = 0.0f;
        fog = t;
    }
    unit_fog = fog;
    check_n = 0;
    for (r = 0; r < h->ref_count; r++) {
        const u32 *w = h->refs[r].data;
        u32 nw = h->refs[r].qwc * 4, i = 0;
        while (i < nw) {
            u32 code = w[i], n, got;
            if (code == 0) {
                i++;
                continue;
            }
            n = (code >> 16) & 0xff;
            if (!n) n = 256;
            if (used + 4 + 3 * 256 > OUT_QW)
                return 0;
            got = draw_batch(w + i + 1, out + used * 4, unit, fog, jb->depth);
            if (!got)
                return 0;
            if (dw2_native_checking && check_n < CHECK_N) {
                check_batch[check_n].in = w + i + 1;
                check_batch[check_n].at = used;
                check_batch[check_n].n = got;
                check_n++;
            }
            used += got;
            i += 1 + n * 4 + 1;
        }
        ends[r] = used;
    }
    return 1;
}

/* ---------------------------------------------------------------- a unit's weapon

   disp_unit draws a unit's weapons right after the unit (draw_weapon): a DIRECT write of the weapon's TEX0, an
   upload of VU quadword 12 (.y the palette's place, .z the bone whose rows hold the weapon: 128 for the first,
   132 for the second hand), and the weapon's blocks, batches of [UNPACK V4-32 n to 0 +TOPS][n quadwords][MSCAL
   0x50] for DRAW_POLY_NW. That program reads what the unit's INIT_POLY left: the bone's screen and light rows,
   the light colours, the fog of the unit's origin, its alpha (vf19.w) and the guard window (vf27.w 1708,
   vf25.w 2388, vf27.x 2048). A batch:
     qw 0-3    as DRAW_POLY's (qw 2 .y moved by quadword 12 .y)
     qw 4 ..   per vertex S, T
     then      per vertex two quadwords: the normal (w: the fog offset) and the position
   For each vertex: position through the bone's four screen rows, normal through its three light rows, the colour
   as DRAW_POLY's; the vertex lies beyond the far plane when z - I is not negative (I 4192000 for the first vertex
   of a batch, 4185600 for the rest); its XYZF2 gets the ADC bit when it does, or when its screen x or y is over
   2388 or under -1708 (the program's two CLIPW against the guard window). */
typedef struct { const nref *refs; u32 count, y, bone; } wjob;
static wjob (*wjobs)[JOBS / 2];              /* [SLOTS], dw2_big_alloc */

static u32 draw_batch_nw(const u32 *in, u32 *o, const u32 *unit, float fog, u32 y12, u32 bone)
{
    const u32 *qw13 = unit + 13 * 4;
    u32 count = in[12] & 0x7fff, j;
    v4 c12 = ld(unit + 9 * 4), c13 = ld(unit + 10 * 4), c14 = ld(unit + 11 * 4), c15 = ld(unit + 12 * 4);
    const v4 lim = { 255.0f, 255.0f, 255.0f, 255.0f }, zero = { 0, 0, 0, 0 };
    const v4 *S = &screen_rows[bone], *L = &light_rows[bone];
    {
        float y = (float)(s32)in[9] + (float)(s32)y12;
        __builtin_memcpy(o, in, 64);
        o[9] = (u32)ftoi((v4){ 0, y, 0, 0 }, 1.0f)[1];
    }
    for (j = 0; j < count; j++) {
        const u32 *st = in + (4 + j) * 4, *d = in + (4 + count + 2 * j) * 4;
        u32 *v = o + (4 + 3 * j) * 4, flags = 0;
        v4 n = ld(d), p = ld(d + 4), pos, nrm, col, scr;
        v4i ci, pi;
        float qv, wout, z_minus_i, aw;
        int beyond;
        pos = S[0] * SPLAT(p, 0);
        pos = pos + S[1] * SPLAT(p, 1);
        pos = pos + S[2] * SPLAT(p, 2);
        pos = pos + S[3] * SPLAT(p, 3);
        nrm = L[0] * SPLAT(n, 0);
        nrm = nrm + L[1] * SPLAT(n, 1);
        nrm = nrm + L[2] * SPLAT(n, 2);
        if (!finite4(pos) || !finite3(nrm) || !finite_lane(n[3]))
            return 0;
        z_minus_i = pos[2] - (j == 0 ? 4192000.0f : 4185600.0f);
        beyond = !(z_minus_i < 0.0f);
        if (pos[3] == 0.0f) {
            u32 u, sg;
            __builtin_memcpy(&sg, &pos[3], 4);
            u = (sg & 0x80000000u) | 0x7f7fffffu;
            __builtin_memcpy(&qv, &u, 4);
        } else {
            qv = 1.0f / pos[3];
        }
        nrm = __builtin_ia32_maxps(nrm, zero);
        wout = fog + n[3];
        scr = pos * (v4){ qv, qv, qv, qv };
        col = c12 * SPLAT(nrm, 0);
        col = col + c13 * SPLAT(nrm, 1);
        col = col + c14 * SPLAT(nrm, 2);
        col = col + c15;
        if (!finite3(col) || !finite3(scr))
            return 0;
        col = __builtin_ia32_minps(col, lim);
        /* CLIPW against w 1708 (the older six flags) and 2388 (the newer): +x 1, -x 2, +y 4, -y 8 */
        aw = 1708.0f;
        if (scr[0] < -aw) flags |= 2 << 6;
        if (scr[1] < -aw) flags |= 8 << 6;
        aw = 2388.0f;
        if (scr[0] > aw) flags |= 1;
        if (scr[1] > aw) flags |= 4;
        if (beyond || (flags & 0x285))
            wout = wout + 2048.0f;
        ci = ftoi(col, 1.0f);
        pi = ftoi(scr, 16.0f);
        v[0] = st[0];
        v[1] = st[1];
        v[2] = 0x3f800000u;
        v[3] = 0;
        v[4] = (u32)ci[0];
        v[5] = (u32)ci[1];
        v[6] = (u32)ci[2];
        v[7] = qw13[3];
        v[8] = (u32)pi[0];
        v[9] = (u32)pi[1];
        v[10] = (u32)pi[2];
        v[11] = (u32)ftoi((v4){ wout, 0, 0, 0 }, 16.0f)[0];
    }
    return 4 + 3 * count;
}

static void weapon_mark(int s, int i)
{
    const wjob *w;
    u32 r, used = 0;
    static u32 ends[64];
    if (!wjobs || i >= nwjobs[s])
        return;
    w = &wjobs[s][i];
    if (unit_ok && w->count <= 64 && w->bone + 3 < MAX_BONES * 4) {
        for (r = 0; r < w->count; r++) {
            const u32 *d = w->refs[r].data;
            u32 nw = w->refs[r].qwc * 4, k = 0;
            while (k < nw) {
                u32 code = d[k], n, got;
                if (code == 0) {
                    k++;
                    continue;
                }
                n = (code >> 16) & 0xff;
                if (!n) n = 256;
                if (used + 4 + 3 * 256 > OUT_QW)
                    goto vu;
                got = draw_batch_nw(d + k + 1, out + used * 4, unit_drawn, unit_fog, w->y, w->bone);
                if (!got)
                    goto vu;
                used += got;
                k += 1 + n * 4 + 1;
            }
            ends[r] = used;
        }
        used = 0;
        for (r = 0; r < w->count; r++) {
            dw2_gs_native(out + used * 4, ends[r] - used, (u32)w->refs[r].data, w->refs[r].qwc * 16);
            used = ends[r];
        }
        return;
    }
vu: {   /* the vector unit: quadword 12 and the weapon's blocks, here in the stream */
        static u32 up[8] __attribute__((aligned(16)));
        up[0] = 0x01000404u;                       /* STCYCL 4, 4 */
        up[1] = 0;
        up[2] = 0;
        up[3] = 0x6c01000cu;                       /* UNPACK V4-32, one quadword, to 12 */
        up[4] = 0;
        up[5] = w->y;
        up[6] = w->bone;
        up[7] = 0;
        dw2_vif1_data(up, 2, 0);
        for (r = 0; r < w->count; r++)
            dw2_vif1_data(w->refs[r].data, w->refs[r].qwc, 0);
    }
}

static int last_native;                      /* (game thread) the last model drawn was taken here */

/* draw_weapon (PC guard): 1 if the weapon is drawn here (the packet `pk` has its MARK in place of the upload of
   quadword 12 and of the blocks), 0 if not (nothing added) */
int dw2_native_weapon(void *pk, const void *weapon, unsigned int y, unsigned int bone)
{
    const struct { u32 tex[2]; u32 unused, count; const nref *refs; } *wp = weapon;
    u32 r;
    int s, k;
    if (!last_native || !dw2_native_on("models") || dw2_native_checking)
        return 0;
    for (r = 0; r < wp->count; r++) {          /* this program's batches only */
        const u32 *d = wp->refs[r].data;
        u32 nw = wp->refs[r].qwc * 4, i = 0;
        while (i < nw) {
            u32 code = d[i], n;
            if (code == 0) {
                i++;
                continue;
            }
            if (((code >> 24) & 0x7f) != 0x6c || (code & 0x3ff) != 0 || !(code & 0x8000))
                return 0;
            n = (code >> 16) & 0xff;
            if (!n) n = 256;
            if (i + 1 + n * 4 + 1 > nw || d[i + 1 + n * 4] != 0x1400000au || 4 + 3 * (d[i + 1 + 12] & 0x7fff) > n)
                return 0;
            i += 1 + n * 4 + 1;
        }
    }
    s = slot_now();
    if (!wjobs)
        wjobs = dw2_big_alloc(SLOTS * sizeof *wjobs);
    if (nwjobs[s] >= JOBS / 2)
        return 0;
    k = nwjobs[s]++;
    wjobs[s][k].refs = wp->refs;
    wjobs[s][k].count = wp->count;
    wjobs[s][k].y = y;
    wjobs[s][k].bone = bone;
    sceVif1PkCnt(pk, 0);
    sceVif1PkAlign(pk, 2, 0);
    sceVif1PkAddCode(pk, 0x07000000u | 0xc800u | (u32)s << 12 | (u32)k);
    sceVif1PkTerminate(pk);
    return 1;
}

/* the VIF reached a MARK of ours (vu.c) */
static void native_mark(unsigned int imm);
void dw2_native_mark(unsigned int imm)
{
    extern volatile unsigned int dw2_dma_at[4];   /* (dmac.c: where the DMA thread is) */
    dw2_dma_at[2] = imm;
    dw2_dma_at[3] = 1;
    native_mark(imm);
    dw2_dma_at[3] = 0;
}

static void native_mark(unsigned int imm)
{
    int s = (int)((imm >> 12) & (SLOTS - 1)), i = (int)(imm & 0xfff);
    const njob *jb;
    const nheader *h;
    static u32 ends[256];
    u32 r, at = 0;
    if ((imm & 0xc000) == 0x8000) {             /* the game thread's draws (port/src/render.c) */
        void dw2_render_play(unsigned int imm);
        dw2_render_play(imm);
        return;
    }
    if ((imm & 0xc000) == 0x4000) {             /* the stage's cells (port/src/native_stage.c) */
        void dw2_native_cells_mark(unsigned int imm);
        dw2_native_cells_mark(imm);
        return;
    }
    if ((imm & 0xc800) == 0xc800) {
        weapon_mark(s, i & 0x7ff);
        return;
    }
    if ((imm & 0xc000) != 0xc000 || !jobs || i >= njobs[s]) {
        static u32 lost;
        if (++lost <= 5 || lost % 5000 == 0) {
            char line[96];
            snprintf(line, sizeof line, "a MARK %04x without its model (slot %d has %d, frame %u; %u such)", imm, s,
                     jobs ? njobs[s] : -1, frames, lost);
            dw2_log("native models: ", line);
        }
        return;
    }
    jb = &jobs[s][i];
    h = (const nheader *)jb->header;
    if (!out)
        out = dw2_big_alloc(OUT_QW * 16);
    unit_ok = 0;
    if (h->ref_count > 256 || !compute(jb, ends)) {
        /* the vector unit after all: the unit's upload and the model's blocks, here in the stream */
        if (++stats[2] <= 3 || stats[2] % 2000 == 0) {
            char line[96];
            snprintf(line, sizeof line, "%u models to the vector unit at their MARK (bones %u, references %u)",
                     stats[2], jb->unit[13 * 4 + 2], h->ref_count);
            dw2_log("native models: ", line);
        }
        if (!dw2_native_checking) {
            dw2_vif1_data(jb->unit, jb->unit_qwc, 0);
            for (r = 0; r < h->ref_count; r++)
                dw2_vif1_data(h->refs[r].data, h->refs[r].qwc, 0);
        }
        check_n = 0;
        return;
    }
    if (dw2_native_checking) {                    /* (the vector unit draws it: its packets follow the MARK) */
        static u32 marks;
        if (++marks % 2000 == 0) {
            char line[96];
            snprintf(line, sizeof line, "%u models computed at their MARK, %u batches checked, %u differ", marks, checked, mismatched);
            dw2_log("native check: ", line);
        }
        return;
    }
    stats[0]++;
    unit_ok = 1;
    unit_drawn = jb->unit;
    dw2_gs_native(jb->unit + 4, 3, (u32)jb->unit, 64);        /* qw 1-3: TEX0 and ALPHA, as DIRECT 3 gave them */
    for (r = 0; r < h->ref_count; r++) {
        dw2_gs_native(out + at * 4, ends[r] - at, (u32)h->refs[r].data, h->refs[r].qwc * 16);
        at = ends[r];
    }
    if (stats[0] % 100000 == 1) {
        char line[96];
        snprintf(line, sizeof line, "%u natively; to the vector unit: %u (shape), %u (range)", stats[0], stats[1], stats[2]);
        dw2_log("native models: ", line);
    }
}

/* draw_model_vu1 (PC guard): 1 if the model is to be drawn here and the packet `pk` has its MARK; 0 if the vector
   unit is to draw it (in check mode after a MARK naming it, else nothing was added to `pk`) */
int dw2_native_skinned(void *pk, const void *unit_packet, const void *header_p)
{
    const u32 *unit = (const u32 *)unit_packet;
    const nheader *h = (const nheader *)header_p;
    int s, k;
    {
        static int ck = -1;
        if (ck < 0)
            dw2_native_checking = ck = getenv("DW2_NATIVECHECK") != 0;
    }
    last_native = 0;
    if (!dw2_native_on("models") && !dw2_native_checking)
        return 0;
    s = slot_now();
    if (!camera_at || camera_frame != frames || njobs[s] >= JOBS)
        return 0;
    if (!model_shape(h) || unit[13 * 4 + 2] - 1 >= MAX_BONES) {
        stats[1]++;
        return 0;
    }
    k = njobs[s]++;
    jobs[s][k].unit = unit;
    jobs[s][k].header = header_p;
    jobs[s][k].camera = camera_at;
    /* the fog constants: where the stage's set-up put them in this frame (disp_unit in a battle); elsewhere
       (character select, the option screen, events without a stage) whichever program loaded vf30 last, which
       is read from the vector unit's register when the stream reaches the MARK */
    jobs[s][k].fog = fog_at && in_units && fog_frame == frames ? fog_at : 0;
    jobs[s][k].depth = depth_range;
    jobs[s][k].unit_qwc = unit[13 * 4 + 2] * 4 + 14;
    /* a data tag holding the MARK: aligned past the tag itself (the game's chains do not send a tag's upper
       half to the VIF), then closed, as draw_weapon builds its own */
    sceVif1PkCnt(pk, 0);
    sceVif1PkAlign(pk, 2, 0);
    sceVif1PkAddCode(pk, 0x07000000u | 0xc000u | (u32)s << 12 | (u32)k);
    sceVif1PkTerminate(pk);
    last_native = !dw2_native_checking;
    return !dw2_native_checking;
}
