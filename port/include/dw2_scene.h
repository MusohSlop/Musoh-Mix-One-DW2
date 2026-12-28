/* Optional x64 battle scene sampling. Only immutable data reaches the draw thread. */
#ifndef DW2_SCENE_H
#define DW2_SCENE_H
#define DW2_SCENE_TAG 0x80000000u
typedef struct dw2_scene_projection {
    float change[4][4], clip[3], cz, az;
    int moved;
} dw2_scene_projection;
/* Half extents in screen columns/lines. Back shifts only the apex of the
   broad-phase volume, never the drawing camera or its depth planes. */
typedef struct dw2_stage_view {
    float width, height, back;
} dw2_stage_view;
#if __SIZEOF_POINTER__ == 8
#define DW2_SCENE_MAX 5
typedef struct {
    float matrix[4][4], angles[3];
    int parent;
} dw2_scene_joint;
typedef struct {
    unsigned int remainder, count;
    float phase[DW2_SCENE_MAX];
} dw2_scene_clock;

/* Track the fractional time left after the last display sample in millionths
   of a sample. A 16683 us interval occasionally crosses five sample times. */
static __inline__ void dw2_scene_advance(dw2_scene_clock *c, unsigned int usec)
{
    unsigned int length = usec * 240, at = 1000000u - c->remainder;
    c->count = 0;
    for (; at <= length && c->count < DW2_SCENE_MAX; at += 1000000u)
        c->phase[c->count++] = (float)at / (float)length;
    c->remainder = (c->remainder + length) % 1000000u;
}

const dw2_scene_projection *dw2_scene_stage(unsigned int phase);
extern int dw2_scene_enabled;
void dw2_scene_orbit(const float *target);
void dw2_scene_stage_bounds(dw2_stage_view *bounds, float projection);
int dw2_scene_begin(int mode);
int dw2_scene_recent(unsigned int tick);

/* main_callback increments its counter, then waits for the opposite
   field. Native battle views own separate render targets. The preceding
   field is already known even if the display clock has slipped a tick. */
static __inline__ int dw2_scene_prior_field(unsigned int tick, unsigned int counter, int displayed)
{
    return dw2_scene_recent(tick) ? !(counter & 1u) : displayed;
}

/* When two boundaries were due on entry, let the game consume the
   first before dispatching the second. Keep the original timestamps
   unless the first callback has already taken us into a third field. */
static __inline__ long long dw2_scene_defer_second(long long second, long long entered,
                                                   long long now, long long period)
{
    if (entered < second || entered - second >= period) return 0;
    return now - second < period ? second : now;
}

/* A late packet can span a second boundary. Only the latest one can
   remain due, and only if the game handlers had already finished.
   Never carry a pause of two full fields into the next game wait. */
static __inline__ int dw2_scene_keep_blank(long long due, long long before_wait, long long now,
                                           long long period, int single_wait)
{
    if (!single_wait || now < due || now - due >= 2 * period ||
        now - before_wait >= 2 * period) return 0;
    if (now - due >= period) due += period;
    return before_wait < due;
}
void dw2_scene_actor(int slot, const void *owner, const void *info, void *coords, int count);
void dw2_scene_motion(int *data, void *model, void *bones, int last, float frame, float step);
void dw2_scene_end_motion(const void *model);
void dw2_scene_layers(void);
void dw2_scene_clip(const int *motion, const void *model, float (*rows)[4][4],
                    unsigned int bones, unsigned int pitch, const float *times, unsigned int samples);
void dw2_scene_resolve(int slot, void *coords, void *root, int frame, int mounted);
unsigned int dw2_scene_ticket(const void *owner, unsigned int generation);
unsigned int dw2_scene_acquire(unsigned int ticket);
void dw2_scene_release(void);
void dw2_scene_camera(unsigned int phase, float delta[4][4]);
/* Borrow immutable matrices from the acquired scene. The packet may
   request fewer bones than the stride of the full coordinate hierarchy.
   Keep a stationary actor's current matrices in the caller's packet.
   Neither the view nor any of its rows survives dw2_scene_release. */
typedef struct {
    const float (*rows)[4][4];
    unsigned int stride;
    unsigned short bones, phases;
} dw2_scene_pose;

dw2_scene_pose dw2_scene_find_pose(const void *owner, unsigned int bones);

static inline int dw2_scene_sample(const dw2_scene_pose *pose, unsigned int phase, void *out)
{
    if (phase >= pose->phases) return 0;
    if (pose->rows)
        __builtin_memcpy(out, pose->rows + phase * pose->stride, pose->bones * sizeof *pose->rows);
    return 1;
}
#endif
#endif
