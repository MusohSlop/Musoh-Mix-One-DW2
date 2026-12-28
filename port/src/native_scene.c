/* Independent battle poses on the display clock. The game resolves commands,
   collisions, contacts and all triggers exactly once. During that same tick
   evaluate the source motion curves into private storage, then apply the
   resolved root motion. No drawing job retains a live game pointer to read. */
#if __SIZEOF_POINTER__ == 8
#pragma GCC optimize ("O3", "fp-contract=off")
#include "dw2_scene.h"
#include "dw2_host.h"
#include "dw2_regions.h"
#include "disp_slots.h"
#include "dw2_display_layout.h"
#include "009_gsfunc.h"
#include "010_motion.h"
#include "ee_float.h"
#include "004_view.h"

extern void *dw2_big_alloc(unsigned int);
extern void dw2m_scene_rows(float (*)[4][4], const dw2_scene_joint *, int, unsigned long long);
extern unsigned int dw2_script_clock(void);
extern float GsVWMATRIX[4][4], GsWSMATRIX[4][4], GsWCMATRIX2[4][4];
typedef unsigned int uint;
typedef float Matrix[4][4];
typedef struct { float angle[4], pos[4]; } Transform;
typedef struct {
    const void *owner, *info, *coords, *clip;
    float time;
    uint visited, resolved;
    Transform root;
    float origin[3];
    int has_origin;
} History;
typedef struct {
    const void *owner;
    uint ticket, count, animated, stationary;
    unsigned long long locked;
    /* During motion evaluation these hold angle/translation pairs. Once
       collision is resolved the same storage holds world matrices. */
    Matrix *rows;
} Actor;
#define ACTORS DISP_LIST_MAX
#define LOOKUP 16384
#define BUFFERS 5
/* Keep the active actors contiguous. The draw thread holds a complete
   scene slot, so its pages can be rewound together on the next acquire. */
#define PAGE_ROWS 16384
typedef struct RowPage {
    struct RowPage *next;
    Matrix rows[PAGE_ROWS] __attribute__((aligned(16)));
} RowPage;
typedef struct {
    uint busy, ticket, published, usable;
    dw2_scene_clock clock;
    Matrix camera[DW2_SCENE_MAX];
    dw2_scene_projection stage[DW2_SCENE_MAX];
    RowPage *first, *page;
    uint used;
    Actor *index[LOOKUP];
    Actor actor[ACTORS];
} Scene;
int dw2_scene_enabled;
static Scene *pool, *writing, *reading;
static History *history, *prev;
static Actor *building;
/* The layer mask covers only the animated prefix. Parent coordinates
   beyond that prefix still take part in world matrix composition. */
DW2_DISPLAY_CHECK(SceneLayerMask, DW2_SKIN_MAX_BONES <= 8 * sizeof(((Actor *)0)->locked));
static Transform main_pose[DW2_SKIN_MAX_BONES];
static uint token, token_generation;
static uint sequence, sample_tick;

/* Written and queried by the game thread. A menu or load can leave
   the last snapshot in memory after new samples have stopped. */
int dw2_scene_recent(uint tick)
{
    return sample_tick && tick - sample_tick <= 1 &&
           __atomic_load_n(&dw2_scene_enabled, __ATOMIC_ACQUIRE);
}
static dw2_scene_clock timer;
static Transform prior_camera;
static uint camera_tick;
static float pivot[3], last_pivot[3];
static uint orbit, last_orbit;

void dw2_scene_orbit(const float *target)
{
    __builtin_memcpy(pivot, target, sizeof pivot);
    ++orbit;
}

static uint hash_owner(const void *owner)
{
    return (uint)(((__UINTPTR_TYPE__)owner * 0x9e3779b97f4a7c15ull) >> 50);
}

static void finish_jobs(void);
static void close_writer(void)
{
    if (writing) {
        finish_jobs();
        __atomic_store_n(&writing->busy, 0, __ATOMIC_RELEASE);
        writing = 0;
    }
}

/* A stale packet can miss a scene. Never wait for a slot, or overwrite
   the drawing thread's samples while it is recording GPU commands. */
int dw2_scene_begin(int mode)
{
    static uint last;
    uint tick;
    close_writer();
    token = 0;
    sample_tick = 0;
    building = 0;
    if (!__atomic_load_n(&dw2_scene_enabled, __ATOMIC_ACQUIRE) ||
        (mode & (0x1400 | 0x300 | 0xfe))) {
        camera_tick = 0;
        timer.remainder = 0;
        return 0;
    }
    if (!pool) {
        Scene *p = dw2_big_alloc(BUFFERS * sizeof(Scene));
        history = dw2_big_alloc(ACTORS * sizeof(History));
        __atomic_store_n(&pool, p, __ATOMIC_RELEASE);
    }
    tick = dw2_script_clock();
    sequence = (sequence + 1) & ~DW2_SCENE_TAG;
    if (!sequence) sequence = 1;
    if (tick - last != 1) camera_tick = 0;
    last = tick;
    dw2_scene_advance(&timer, DW2_FIELD_US_OF(DW2_PAL));
    writing = pool + sequence % BUFFERS;
    if (__atomic_exchange_n(&writing->busy, 1, __ATOMIC_ACQUIRE)) {
        writing = 0;
        return 0;
    }
    sample_tick = tick;
    writing->ticket = sequence | DW2_SCENE_TAG;
    writing->published = writing->usable = 0;
    writing->clock = timer;
    writing->page = writing->first;
    writing->used = 0;
    __builtin_memset(writing->index, 0, sizeof writing->index);
    return 1;
}

void dw2_scene_actor(int slot, const void *owner, const void *info, void *coords, int count)
{
    uint h;
    building = 0;
    if (!writing || (uint)slot >= ACTORS || count <= 0 || count > DW2_SLOT_COORDINATES) return;
    prev = history + slot;
    if (prev->owner != owner || prev->coords != coords || prev->info != info || prev->visited + 1 != sequence) {
        prev->owner = owner;
        prev->coords = coords;
        prev->info = info;
        prev->clip = 0;
        prev->resolved = 0;
    }
    prev->visited = sequence;
    building = writing->actor + slot;
    building->owner = owner;
    building->count = count;
    building->ticket = writing->ticket;
    building->animated = 0;
    building->stationary = 0;
    building->locked = 0;
    uint need = timer.count * count;
    if (!writing->page || need > PAGE_ROWS - writing->used) {
        RowPage **next = writing->page ? &writing->page->next : &writing->first;
        if (!*next) {
            *next = dw2_big_alloc(sizeof(RowPage));
            (*next)->next = 0;
        }
        writing->page = *next;
        writing->used = 0;
    }
    building->rows = writing->page->rows + writing->used;
    writing->used += need;
    h = hash_owner(owner);
    while (writing->index[h]) h = (h + 1) & (LOOKUP - 1);
    writing->index[h] = building;
}

void dw2_scene_motion(int *data, void *model, void *bones, int last, float frame, float step)
{
    const MotionBone *source = bones;
    uint i, j, k, count = (uint)last + 1;
    float start;
    int same;
    if (!building || !writing || prev->owner != model || prev->coords != bones ||
        !count || count > building->count || count > DW2_SKIN_MAX_BONES) return;
    start = prev->time;
    same = prev->clip == data && start >= 0 && frame > start && frame - start <= 2.0f;
    prev->clip = data;
    prev->time = frame;
    /* Never read past the last key to predict a loop or a change of clip. */
    if (!(frame < 0) && !same) return;
    building->animated = count;
    if (frame < 0) {
        /* The same masked step as the game, including PAL's per-player
           rate. Compute each division only once, without advancing a key. */
        for (j = 0; j < count; ++j) {
            const MotionBone *b = source + j;
            float da[3] = {0}, dt[3] = {0};
            for (k = 0; k < 3; ++k) {
                if (b->mask & (1u << (k + 3)))
                    dt[k] = ee_div_s((b->target_rot[k] - b->rot[k]) * step, -frame);
                if (b->mask & (1u << k))
                    da[k] = ee_div_s((b->target_trans[k] - b->trans[k]) * step, -frame);
            }
            for (i = 0; i < timer.count; ++i) {
                float (*v)[4] = building->rows[i * building->count + j];
                __builtin_memcpy(v, b->trans, 32);
                for (k = 0; k < 3; ++k) {
                    v[0][k] += timer.phase[i] * da[k];
                    v[1][k] += timer.phase[i] * dt[k];
                }
            }
        }
        return;
    }
    float times[DW2_SCENE_MAX];
    for (i = 0; i < timer.count; ++i)
        times[i] = start + (frame - start) * timer.phase[i];
    /* Read each widely spaced game bone once for the whole time batch. */
    Matrix *rows = building->rows;
    uint pitch = building->count;
    if (timer.count == 4) {
        for (j = 0; j < count; ++j) {
            Transform seed;
            __builtin_memcpy(&seed, source[j].trans, sizeof seed);
            __builtin_memcpy(rows[j], &seed, sizeof seed);
            __builtin_memcpy(rows[pitch+j], &seed, sizeof seed);
            __builtin_memcpy(rows[2*pitch+j], &seed, sizeof seed);
            __builtin_memcpy(rows[3*pitch+j], &seed, sizeof seed);
        }
    } else {
        for (j = 0; j < count; ++j)
            for (i = 0; i < timer.count; ++i)
                __builtin_memcpy(rows[i*pitch+j], source[j].trans, sizeof(Transform));
    }
    dw2_scene_clip(data, model, building->rows, count, building->count, times, timer.count);
}

/* Face animation and aim constraints run after the main clip. Keep their
   final local transforms and any prebuilt nodes in the sampled hierarchy. */
void dw2_scene_end_motion(const void *model)
{
    uint j;
    if (building && model == building->owner)
        for (j = 0; j < building->animated; ++j)
            __builtin_memcpy(main_pose + j, ((const GsCoord *)prev->coords)[j].angles, sizeof(Transform));
}

void dw2_scene_layers(void)
{
    uint j;
    if (!building) return;
    for (j = 0; j < building->animated; ++j) {
        const GsCoord *c = (const GsCoord *)prev->coords + j;
        if (c->dirty || __builtin_memcmp(main_pose + j, c->angles, sizeof(Transform)))
            building->locked |= 1ull << j;
    }
    building = 0;
}

static float turn(float a, float b, float f)
{
    float d = b - a;
    if (d > 3.1415927f) d -= 6.2831855f;
    if (d < -3.1415927f) d += 6.2831855f;
    return a + f * d;
}

static int continuous(const Transform *a, const Transform *b, float limit)
{
    int i;
    for (i = 0; i < 3; ++i)
        if (!(__builtin_fabsf(a->pos[i] - b->pos[i]) < limit)) return 0;
    return 1;
}

static void advance_transform(Transform *out, const Transform *a, const Transform *b, float f)
{
    int i;
    for (i = 0; i < 3; ++i) {
        out->pos[i] = a->pos[i] + f * (b->pos[i] - a->pos[i]);
        out->angle[i] = turn(a->angle[i], b->angle[i], f);
    }
    out->pos[3] = 1;
    out->angle[3] = 0;
}

/* Each worker receives a private copy of the local transforms and parent
   indices. Only the game thread visits live objects. Keep the job ring
   bounded and resolve inline if there is no space or a worker is absent. */
typedef struct {
    Actor *actor;
    Transform from, to;
    dw2_scene_clock clock;
    dw2_scene_joint joint[DW2_SLOT_COORDINATES];
    float offset[DW2_SLOT_COORDINATES][3];
    int mounted, anchor;
    float start[3], end[3];
} PoseJob;

static void resolve_job(const PoseJob *job)
{
    Actor *actor = job->actor;
    Transform sampled;
    unsigned char order[DW2_SLOT_COORDINATES], path[DW2_SLOT_COORDINATES];
    unsigned char seen[DW2_SLOT_COORDINATES] = {0};
    int count = actor->count, i, j, k, n = 0;
    for (j = 0; j < count; ++j) {
        int depth = 0;
        k = j;
        while (k >= 0 && !seen[k]) {
            seen[k] = 1;
            path[depth++] = k;
            k = job->joint[k].parent;
        }
        while (depth) order[n++] = path[--depth];
    }
    for (i = 0; i < (int)job->clock.count; ++i) {
        Matrix root_matrix;
        Matrix *world = actor->rows + i * count;
        advance_transform(&sampled, &job->from, &job->to, job->clock.phase[i]);
        dw2m_rotzyx_trans(root_matrix, sampled.angle, sampled.pos);
        dw2m_scene_rows(world, job->joint, actor->animated, actor->locked);
        for (k = 0; k < count; ++k) {
            int p;
            j = order[k];
            p = job->joint[j].parent;
            if (p == -2) {
                __builtin_memcpy(world[j], job->joint[j].matrix, sizeof(Matrix));
            } else {
                const void *local = j < (int)actor->animated && !(actor->locked >> j & 1) ?
                                    world[j] : job->joint[j].matrix;
                typedef float Row __attribute__((vector_size(16), may_alias, aligned(4)));
                const Row *a = (const Row *)(p < 0 ? root_matrix : world[p]), *b = local;
                Row *out = (Row *)world[j];
                int r;
                for (r = 0; r < 4; ++r) {
                    Row v = b[r];
                    out[r] = a[0]*v[0] + a[1]*v[1] + a[2]*v[2] + a[3]*v[3];
                }
                /* A transition can transfer hundreds of units between the
                   motion coordinate and joint zero in a single tick. Keep
                   the resolved position continuous before walking children.
                   Normal key curves still drive their own translations. */
                if (!j && job->anchor)
                    for (r = 0; r < 3; ++r)
                        world[0][3][r] = job->start[r] + job->clock.phase[i] * (job->end[r] - job->start[r]);
                if (job->mounted && p >= 0)
                    for (r = 0; r < 3; ++r) world[j][3][r] += job->offset[j][r];
            }
        }
    }
}

#define WORKERS 2
#define JOBS 64
#define POSE_BATCH 4
typedef struct {
    uint head __attribute__((aligned(64)));
    uint tail __attribute__((aligned(64)));
    uint waiting, joining;
    uint produced __attribute__((aligned(64)));     /* writer's private cursors */
    uint completed;
    PoseJob jobs[JOBS] __attribute__((aligned(64)));
} PoseQueue;
static PoseQueue *queues;
static uint workers, next_queue;
static const dw2_host_api *wait_api;
static int started;
int pthread_create(unsigned long *, const void *, void *(*)(void *), void *);
int pthread_sigmask(int, const void *, void *);
struct scene_ts { long sec, nsec; };
int nanosleep(const struct scene_ts *, struct scene_ts *);
char *getenv(const char *);

static void *pose_worker(void *arg)
{
    PoseQueue *q = arg;
    uint tail = 0, all[32];
    for (int i = 0; i < 32; ++i) all[i] = ~0u;
    all[0] &= ~(1u << 26);
    pthread_sigmask(0, all, 0);
    for (;;) {
        uint head = __atomic_load_n(&q->head, __ATOMIC_ACQUIRE);
        if (head == tail) {
            if (wait_api) {
                __atomic_store_n(&q->waiting, 1, __ATOMIC_SEQ_CST);
                if (__atomic_load_n(&q->head, __ATOMIC_SEQ_CST) == tail)
                    wait_api->wait_word(&q->head, tail);
                __atomic_store_n(&q->waiting, 0, __ATOMIC_RELAXED);
            } else {
                const struct scene_ts nap = {0, 200000};
                nanosleep(&nap, 0);
            }
            continue;
        }
        do {
            resolve_job(q->jobs + (tail & (JOBS-1)));
            ++tail;
            if (tail != head && !(tail % POSE_BATCH))
                __atomic_store_n(&q->tail, tail, __ATOMIC_RELEASE);
        } while (tail != head);
        /* Pair with the writer's join flag before deciding to wake it. */
        __atomic_store_n(&q->tail, tail, __ATOMIC_SEQ_CST);
        if (wait_api && __atomic_load_n(&q->joining, __ATOMIC_SEQ_CST))
            wait_api->wake_word(&q->tail);
    }
    return 0;
}

static void start_workers(void)
{
    const char *opt = getenv("DW2_SCENE_WORKERS");
    started = 1;
    if (!dw2_host || (opt && *opt == '0')) return;
    if (dw2_host->version >= 14 && dw2_host->wait_word && dw2_host->wake_word)
        wait_api = dw2_host;
    /* The game's allocator is not required to return cache-line alignment. */
    __UINTPTR_TYPE__ mem = (__UINTPTR_TYPE__)dw2_big_alloc(WORKERS*sizeof(PoseQueue) + 63);
    queues = (PoseQueue *)((mem + 63) & ~(__UINTPTR_TYPE__)63);
    for (; workers < WORKERS; ++workers) {
        unsigned long thread;
        PoseQueue *q = queues + workers;
        q->head = q->tail = q->waiting = q->joining = q->produced = q->completed = 0;
        if (pthread_create(&thread, 0, pose_worker, q)) break;
    }
}

/* A burst of actors needs only one publication and at most one wake
   per batch. The last few jobs are released together before either
   worker is joined, including a field with just one moving actor. */
static void pose_publish(PoseQueue *q)
{
    __atomic_store_n(&q->head, q->produced, __ATOMIC_SEQ_CST);
    if (wait_api && __atomic_load_n(&q->waiting, __ATOMIC_SEQ_CST))
        wait_api->wake_word(&q->head);
}

/* The game thread publishes or discards this field only after all the
   jobs have released its matrices, even on a camera cut or mode switch. */
static void finish_jobs(void)
{
    for (uint i = 0; i < workers; ++i) {
        PoseQueue *q = queues + i;
        if (q->produced != __atomic_load_n(&q->head, __ATOMIC_RELAXED))
            pose_publish(q);
    }
    for (uint i = 0; i < workers; ++i) {
        PoseQueue *q = queues + i;
        uint head = __atomic_load_n(&q->head, __ATOMIC_RELAXED);
        if (__atomic_load_n(&q->tail, __ATOMIC_ACQUIRE) == head) continue;
        __atomic_store_n(&q->joining, 1, __ATOMIC_SEQ_CST);
        for (;;) {
            uint tail = __atomic_load_n(&q->tail, __ATOMIC_ACQUIRE);
            if (tail == head) break;
            if (wait_api) wait_api->wait_word(&q->tail, tail);
            else {
                const struct scene_ts nap = {0, 20000};
                nanosleep(&nap, 0);
            }
        }
        __atomic_store_n(&q->joining, 0, __ATOMIC_RELAXED);
    }
}

void dw2_scene_resolve(int slot, void *coords, void *root, int frame, int mounted)
{
    GsCoord *c = coords, *mc = root;
    Transform current;
    static PoseJob local;
    PoseJob *job = &local;
    PoseQueue *q = 0;
    uint head = 0;
    int count, j, k, anchor, direct;
    float origin[3], prior[3];
    History *old;
    Actor *actor;
    if (!writing || (uint)slot >= ACTORS) return;
    actor = writing->actor + slot;
    if (actor->ticket != writing->ticket) return;
    old = history + slot;
    count = actor->count;
    __builtin_memcpy(&current, mc->angles, sizeof current);
    current.angle[1] += 3.1415927f;
    direct = c->parent == mc && c->workm[frame] != 0;
    anchor = direct && old->has_origin &&
        (!actor->animated || (actor->locked & 1) || old->time < 0);
    if (!old->resolved || old->resolved + 1 != sequence || !continuous(&old->root, &current, 500.0f)) {
        anchor = 0;
        old->root = current;
        actor->animated = 0;
    }
    old->resolved = sequence;
    old->has_origin = direct;
    if (direct) {
        __builtin_memcpy(origin, c->workm[frame][3], sizeof origin);
        if (anchor) {
            __builtin_memcpy(prior, old->origin, sizeof prior);
            for (k = 0; k < 3; ++k)
                if (!(__builtin_fabsf(origin[k] - prior[k]) < 500.0f)) anchor = 0;
        }
        __builtin_memcpy(old->origin, origin, sizeof origin);
    }
    if (!actor->animated && !__builtin_memcmp(&current, &old->root, sizeof current) &&
        (!anchor || !__builtin_memcmp(origin, prior, sizeof prior))) {
        actor->stationary = 1;
        return;
    }
    if (!started) start_workers();
    if (workers) {
        q = queues + next_queue;
        if (++next_queue == workers) next_queue = 0;
        head = q->produced;
        if (head - q->completed >= JOBS)
            q->completed = __atomic_load_n(&q->tail, __ATOMIC_ACQUIRE);
        if (head - q->completed < JOBS)
            job = q->jobs + (head & (JOBS-1));
        else q = 0;
    }
    job->actor = actor;
    job->clock = timer;
    job->from = old->root;
    job->to = current;
    job->mounted = mounted;
    job->anchor = anchor;
    if (anchor) {
        __builtin_memcpy(job->start, prior, sizeof prior);
        __builtin_memcpy(job->end, origin, sizeof origin);
    }
    for (j = 0; j < count; ++j) {
        __UINTPTR_TYPE__ off = (__UINTPTR_TYPE__)c[j].parent - (__UINTPTR_TYPE__)c;
        int p = c[j].parent == mc ? -1 :
            off < count * sizeof *c && !(off % sizeof *c) ? (int)(off / sizeof *c) : -2;
        job->joint[j].parent = p;
        __builtin_memcpy(job->joint[j].angles, c[j].angles, 12);
        __builtin_memcpy(job->joint[j].matrix, p == -2 ? c[j].workm[frame] : c[j].matrix, sizeof(Matrix));
        /* Preserve the game's resolved saddle displacement exactly. */
        if (mounted && p >= 0) {
            const float (*m)[4] = c[p].workm[frame];
            const float *t = c[j].matrix[3];
            for (k = 0; k < 3; ++k) {
                float v = m[0][k]*t[0] + m[1][k]*t[1] + m[2][k]*t[2] + m[3][k]*t[3];
                job->offset[j][k] = c[j].workm[frame][3][k] - v;
            }
        }
    }
    old->root = current;
    building = 0;
    if (q) {
        q->produced = head + 1;
        if (!(q->produced % POSE_BATCH)) pose_publish(q);
    } else resolve_job(job);
}

/* Solve the orbit about the moving player in the sampled yaw basis. The
   radial offset at each boundary already includes the wall correction.
   Thus a turn about a stationary player follows an arc at constant radius. */
static void orbit_position(Transform *sample, const Transform *camera, float f)
{
    float a = sample->angle[1] - prior_camera.angle[1];
    float b = sample->angle[1] - turn(prior_camera.angle[1], camera->angle[1], 1);
    float x = prior_camera.pos[0] - last_pivot[0], z = prior_camera.pos[2] - last_pivot[2];
    float u = camera->pos[0] - pivot[0], v = camera->pos[2] - pivot[2];
    float sa, ca, sb, cb;
    if (a == 0 && b == 0) return;
    if (x*x + z*z > 4000000.0f || u*u + v*v > 4000000.0f) return;
    ee_vu0_sincos(a, &sa, &ca);
    ee_vu0_sincos(b, &sb, &cb);
    ca -= 1;
    cb -= 1;
    sample->pos[0] += (1-f)*(x*ca + z*sa) + f*(u*cb + v*sb);
    sample->pos[2] += (1-f)*(z*ca - x*sa) + f*(v*cb - u*sb);
}

/* Projected terrain comes in two forms. The GPU has P V W for each
   object's local coordinates. The CPU clipper has already divided by
   depth. Both must receive the camera change on the view side of W.
   Use centred screen coordinates [fx*X,fy*Y,Z,1] to avoid undoing the
   projection's 2048 pixel origin in the inner loop. */
static void stage_projection(dw2_scene_projection *p, Matrix view)
{
    Matrix eye, screen, clip;
    float scale[4];
    uint j, k;
    ee_vu0_mul_matrix(eye, view, GsVWMATRIX);
    ee_vu0_mul_matrix(screen, GsWSMATRIX, GsVWMATRIX);
    ee_vu0_mul_matrix(clip, GsWCMATRIX2, GsVWMATRIX);
    scale[0] = screen[0][0];
    scale[1] = screen[1][1];
    scale[2] = scale[3] = 1.0f;
    if (!(scale[0] > 0 && scale[1] > 0)) return;
    for (j = 0; j < 4; ++j) {
        for (k = 0; k < 3; ++k)
            p->change[j][k] = (eye[j][k] - (j == k)) * scale[k] / scale[j];
        p->change[j][3] = 0;
    }
    for (j = 0; j < 3; ++j) p->clip[j] = clip[j][j] / scale[j];
    p->cz = screen[2][2];
    p->az = screen[3][2];
    p->moved = 1;
}

enum camera_sample { CAMERA_NONE, CAMERA_TRACK, CAMERA_SNAP };

static enum camera_sample sample_camera(Transform *camera)
{
    __builtin_memcpy(camera->pos, GameView.v50.f, 16);
    __builtin_memcpy(camera->angle, GameView.v60.f, 16);
    if (!camera_tick || camera_tick + 1 != sequence ||
        !continuous(&prior_camera, camera, 1200.0f)) return CAMERA_NONE;
    for (uint i = 0; i < 3; i++)
        if (__builtin_fabsf(turn(prior_camera.angle[i], camera->angle[i], 1) - prior_camera.angle[i]) > 0.6f)
            return CAMERA_SNAP;
    return CAMERA_TRACK;
}

/* The same sampled eye and axes drive both selection and drawing. */
static void camera_axes(Transform *sample, Matrix local, const Transform *camera, float phase)
{
    advance_transform(sample, &prior_camera, camera, phase);
    if (last_orbit && orbit == last_orbit + 1)
        orbit_position(sample, camera, phase);
    ee_unit_matrix(local);
    ee_vu0_rot_matrix_z(local, local, sample->angle[2]);
    ee_vu0_rot_matrix_x(local, local, sample->angle[0]);
    ee_vu0_rot_matrix_y(local, local, sample->angle[1]);
}

static float along_axis(const float *v, uint i)
{
    return v[0]*GsVWMATRIX[i][0] + v[1]*GsVWMATRIX[i][1] + v[2]*GsVWMATRIX[i][2];
}

/* The endpoint selects the stage once for the entire field. Enclose the
   four corner rays of each earlier sample in that eye's coordinate system.
   A fixed pixel cap loses the outside strip of fast pans, particularly
   with a wide view. Stop at the game's second (scissor) volume. */
void dw2_scene_stage_bounds(dw2_stage_view *bounds, float projection)
{
    Transform camera, sample;
    Matrix local;
    float sx, sy;
    if (!(projection > 0 && projection < 1e6f) || !writing ||
        sample_camera(&camera) != CAMERA_TRACK || !__builtin_memcmp(&prior_camera, &camera, sizeof camera))
        return;
    sx = bounds->width / projection;
    sy = bounds->height / projection;
    for (uint i = 0; i < timer.count; ++i) {
        float offset[3], shift, dz;
        if (timer.phase[i] == 1) continue;
        camera_axes(&sample, local, &camera, timer.phase[i]);
        for (uint corner = 0; corner < 4; ++corner) {
            float ray[3], x, y, z;
            for (uint k = 0; k < 3; ++k)
                ray[k] = local[2][k] + (corner & 1 ? sx : -sx)*local[0][k]
                                     + (corner & 2 ? sy : -sy)*local[1][k];
            z = along_axis(ray, 2);
            x = z > 0 ? projection * __builtin_fabsf(along_axis(ray, 0)) / z : 2043;
            y = z > 0 ? projection * __builtin_fabsf(along_axis(ray, 1)) / z : 2040;
            if (x > bounds->width) bounds->width = x < 2043 ? x : 2043;
            if (y > bounds->height) bounds->height = y < 2040 ? y : 2040;
        }
        /* Each sampled eye must also be inside both pairs of side planes.
           At depth z they enclose +/- (z + back) * half_extent / f. */
        for (uint k = 0; k < 3; ++k) offset[k] = sample.pos[k] - camera.pos[k];
        dz = along_axis(offset, 2);
        shift = __builtin_fabsf(along_axis(offset, 0)) * projection / bounds->width - dz;
        if (shift > bounds->back) bounds->back = shift;
        shift = __builtin_fabsf(along_axis(offset, 1)) * projection / bounds->height - dz;
        if (shift > bounds->back) bounds->back = shift;
    }
}

static void make_camera(Scene *s)
{
    Transform camera, sample;
    Matrix local, view;
    uint i, j, k;
    /* Bow view can turn nearly 180 degrees in place. Use the new camera
       immediately for every phase, with no sweep through the old view.
       The actors still have valid motion samples. Dropping their ticket
       would flush the queued views and leave a whole field between shows. */
    enum camera_sample mode = sample_camera(&camera);
    s->usable = mode != CAMERA_NONE;
    if (s->usable) for (i = 0; i < timer.count; ++i) {
        s->stage[i].moved = 0;
        if (mode == CAMERA_SNAP || timer.phase[i] == 1 || !__builtin_memcmp(&prior_camera, &camera, sizeof camera)) {
            ee_unit_matrix(s->camera[i]);
            continue;
        }
        camera_axes(&sample, local, &camera, timer.phase[i]);
        ee_unit_matrix(view);
        for (j = 0; j < 3; ++j) {
            float d = 0;
            for (k = 0; k < 3; ++k) {
                view[k][j] = local[j][k];
                d += local[j][k] * sample.pos[k];
            }
            view[3][j] = -d;
        }
        ee_vu0_mul_matrix(s->camera[i], GsVWMATRIX, view);
        stage_projection(&s->stage[i], view);
    }
    prior_camera = camera;
    __builtin_memcpy(last_pivot, pivot, sizeof pivot);
    last_orbit = orbit;
    camera_tick = sequence;
}

/* Called when the game queues the first model after SetView. Store the
   token in that model job, never an animation stream or game bone pointer. */
unsigned int dw2_scene_ticket(const void *owner, unsigned int generation)
{
    if (writing) {
        make_camera(writing);
        writing->published = 1;
        token = writing->usable ? writing->ticket : 0;
        token_generation = generation;
        close_writer();
    }
    return owner && token_generation == generation ? token : 0;
}

unsigned int dw2_scene_acquire(unsigned int ticket)
{
    Scene *p = __atomic_load_n(&pool, __ATOMIC_ACQUIRE);
    if (reading || !p || !(ticket & DW2_SCENE_TAG)) return 0;
    p += (ticket & ~DW2_SCENE_TAG) % BUFFERS;
    if (__atomic_exchange_n(&p->busy, 1, __ATOMIC_ACQUIRE)) return 0;
    if (p->ticket != ticket || !p->published || !p->usable) {
        __atomic_store_n(&p->busy, 0, __ATOMIC_RELEASE);
        return 0;
    }
    reading = p;
    return p->clock.count;
}

void dw2_scene_release(void)
{
    if (reading) __atomic_store_n(&reading->busy, 0, __ATOMIC_RELEASE);
    reading = 0;
}

const dw2_scene_projection *dw2_scene_stage(unsigned int phase)
{
    return reading && phase < reading->clock.count && reading->stage[phase].moved
           ? &reading->stage[phase] : 0;
}

void dw2_scene_camera(unsigned int phase, float delta[4][4])
{
    __builtin_memcpy(delta, reading->camera[phase], sizeof(Matrix));
}

dw2_scene_pose dw2_scene_find_pose(const void *owner, unsigned int bones)
{
    dw2_scene_pose pose = {0};
    if (!reading || !owner || !bones) return pose;
    for (uint h = hash_owner(owner); reading->index[h]; h = (h + 1) & (LOOKUP - 1)) {
        const Actor *a = reading->index[h];
        if (a->owner == owner && a->count >= bones) {
            pose.rows = a->stationary ? 0 : a->rows;
            pose.stride = a->count;
            pose.bones = bones;
            pose.phases = reading->clock.count;
            break;
        }
    }
    return pose;
}
#endif
