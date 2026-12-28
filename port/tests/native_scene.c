/* Synthetic motion clip, hierarchy, camera, and producer/consumer test.
   Build on the local guest with tools/pc_port/check_native_scene.sh. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/game_c/010_motion/run_frame_motion.c"
#include "dw2_scene.h"
#include "dw2_host.h"
#include "004_view.h"
#include "009_gsfunc.h"

typedef float Matrix[4][4];
static dw2_host_api test_host;
dw2_host_api *dw2_host = &test_host;
static unsigned tick;
static GsCoord root, bones[2];
static Matrix final[2], out[2];
static FrameMotionModel model;
static int clip[8];
static dw2_scene_clock sample;
View GameView;
Matrix GsVWMATRIX, GsWSMATRIX, GsWCMATRIX2;
unsigned int dw2_heap_changes = 1;
unsigned int dw2_script_clock(void) { return tick; }
int dw2_in_heap(__UINTPTR_TYPE__ p) { return p == (__UINTPTR_TYPE__)clip; }
void *dw2_big_alloc(unsigned int n) { return calloc(1, n); }

static int dw2_scene_world(const void *owner, unsigned phase, void *out, unsigned bones)
{
    dw2_scene_pose pose = dw2_scene_find_pose(owner, bones);
    return dw2_scene_sample(&pose, phase, out);
}

static void near(float actual, float want)
{
    assert(__builtin_fabsf(actual - want) < 0.0001f);
}

static dw2_stage_view stage_bounds(float width, float pitch, float yaw)
{
    Matrix saved;
    dw2_stage_view bounds = { width + 1, 241, 0 };
    float old_pitch = GameView.v60.f[0], old_yaw = GameView.v60.f[1];
    memcpy(saved, GsVWMATRIX, sizeof saved);
    GameView.v60.f[0] = pitch;
    GameView.v60.f[1] = yaw;
    ee_vu0_rot_matrix_x(GsVWMATRIX, GsVWMATRIX, pitch);
    ee_vu0_rot_matrix_y(GsVWMATRIX, GsVWMATRIX, yaw);
    dw2_scene_stage_bounds(&bounds, 400);
    GameView.v60.f[0] = old_pitch;
    GameView.v60.f[1] = old_yaw;
    memcpy(GsVWMATRIX, saved, sizeof saved);
    return bounds;
}

static void cadence(unsigned usec, unsigned total)
{
    dw2_scene_clock c = {0};
    assert(dw2_scene_keep_blank(usec, 5000, usec, usec, 1));
    assert(dw2_scene_keep_blank(usec, 5000, usec + usec/2 - 1, usec, 1));
    assert(!dw2_scene_keep_blank(usec, 5000, usec - 1, usec, 1));
    assert(!dw2_scene_keep_blank(usec, usec + 1, usec + 100, usec, 1));
    assert(dw2_scene_keep_blank(usec, 5000, usec + usec/2, usec, 1));
    assert(!dw2_scene_keep_blank(usec, usec, usec + usec/2, usec, 1));
    assert(dw2_scene_keep_blank(usec, 5000, 2*usec - 1, usec, 1));
    assert(dw2_scene_keep_blank(usec, 5000, 2*usec + 1100, usec, 1));
    assert(dw2_scene_keep_blank(usec, usec + 1, 2*usec, usec, 1));
    assert(!dw2_scene_keep_blank(usec, 2*usec, 2*usec + 1100, usec, 1));
    assert(!dw2_scene_keep_blank(usec, 5000, 2*usec + 5000, usec, 1));
    assert(!dw2_scene_keep_blank(usec, usec + 1, 3*usec, usec, 1));
    assert(!dw2_scene_keep_blank(usec, 5000, 2*usec + 1100, usec, 0));
    assert(!dw2_scene_keep_blank(usec, 5000, usec + 100, usec, 0));
    assert(!dw2_scene_defer_second(2*usec, 2*usec - 1, 2*usec + 1000, usec));
    assert(dw2_scene_defer_second(2*usec, 2*usec, 2*usec + 1000, usec) == 2*usec);
    assert(dw2_scene_defer_second(2*usec, 2*usec + 500, 3*usec - 1, usec) == 2*usec);
    assert(dw2_scene_defer_second(2*usec, 3*usec - 1, 3*usec + 500, usec) == 3*usec + 500);
    assert(!dw2_scene_defer_second(2*usec, 3*usec, 3*usec + 500, usec));
    unsigned n = 0;
    for (unsigned t = 0; t < 12500; ++t) {
        dw2_scene_advance(&c, usec);
        assert(c.count == 4 || c.count == 5);
        for (unsigned i = 0; i < c.count; ++i) {
            assert(c.phase[i] > 0 && c.phase[i] <= 1);
            assert(!i || c.phase[i] > c.phase[i-1]);
        }
        n += c.count;
        assert(n == (unsigned)((t + 1ull) * usec * 240 / 1000000));
    }
    assert(n == total && !c.remainder);
}

static unsigned field(float frame, int override)
{
    GsCoord copy[2];
    MotionBone *b = (MotionBone *)bones;
    float pivot[3] = {0, 0, 0};
    ++tick;
    dw2_scene_advance(&sample, 16683);
    assert(dw2_scene_begin(0));
    dw2_scene_actor(1, &model, clip, bones, 2);
    b->mask = 8;
    b->target_rot[0] = 9;
    memcpy(copy, bones, sizeof copy);
    dw2_scene_motion(clip, &model, b, 1, frame, 1);
    assert(!memcmp(copy, bones, sizeof copy));
    if (frame >= 0) run_frame_motion(clip, &model, 0, 1, frame);
    else b->rot[0] += (9 - b->rot[0]) / -frame;
    dw2_scene_end_motion(&model);
    if (override) b->rot[0] = 23;
    dw2_scene_layers();
    for (int i = 0; i < 2; ++i) {
        ee_unit_matrix(bones[i].matrix);
        bones[i].matrix[3][0] = bones[i].translation[0];
    }
    root.translation[0] = (tick - 1) * 8;
    GameView.v50.f[0] = GsVWMATRIX[3][0] = root.translation[0];
    dw2_scene_orbit(pivot);
    /* The full width survives at rest. A moving eye also needs room
       beside nearby objects even with no change of angle. */
    const float widths[] = {320, 384, 427, 560};
    for (unsigned i = 0; tick <= 2 && i < sizeof widths / sizeof widths[0]; ++i) {
        dw2_stage_view b = stage_bounds(widths[i], 0, 0);
        near(b.width, widths[i] + 1);
        near(b.height, 241);
        if (tick == 2) assert(b.back * b.width / 400 >= 5.9f);
    }
    if (tick == 2) {
        dw2_stage_view b = stage_bounds(320, 0, 0.01f);
        assert(b.width > 324 && b.width < 335);
        near(stage_bounds(320, 0, -0.01f).width, b.width);
        assert(stage_bounds(320, 0, .15f).width > 390);
        assert(stage_bounds(560, 0, .15f).width > 690);
        assert(stage_bounds(427, .12f, 0).height > 280);
        b = stage_bounds(560, .5f, .5f);
        assert(b.width <= 2043 && b.height <= 2040);
        b = stage_bounds(320, 0, .8f); /* cut */
        near(b.width, 321);
        near(b.back, 0);
    }
    memcpy(copy, bones, sizeof copy);
    dw2_scene_resolve(1, bones, &root, 0, 0);
    assert(!memcmp(copy, bones, sizeof copy));
    return dw2_scene_ticket(&model, tick);
}

static void check_sample(unsigned i, float channel)
{
    Matrix camera;
    float f = sample.phase[i];
    assert(dw2_scene_world(&model, i, out, 2));
    near(out[1][3][0], 8 * (tick - 2 + f) + 3);
    near(out[0][3][0], out[1][3][0] + channel);
    dw2_scene_camera(i, camera);
    near(camera[3][0], 8 * (1 - f));
    near(camera[1][1], 1);
    const dw2_scene_projection *stage = dw2_scene_stage(i);
    assert(stage);
    near(stage->change[3][0] / 400, camera[3][0]);
    near(stage->clip[0], 0.5f / 400);
}

/* The motion coordinate jumps 480 units on a clip change while the
   character advances eight. Joint zero cancels the origin change. */
static void rebased_fields(void)
{
    static int owner[2];
    static GsCoord joints[2], base;
    Matrix pose[2], endpoint;
    base.angles[1] = -3.1415927f;
    /* The origin continuity check reads all three axes, even though
       this fixture moves only along X. */
    ee_unit_matrix(endpoint);
    joints[0].parent = &base;
    joints[0].workm[0] = endpoint;
    joints[1].parent = &joints[0];
    ee_unit_matrix(joints[0].matrix);
    ee_unit_matrix(joints[1].matrix);
    joints[1].matrix[3][0] = 6;
    for (int frame = 0; frame < 4; ++frame) {
        int *id = owner + (frame == 3);
        ++tick;
        dw2_scene_advance(&sample, 16683);
        assert(dw2_scene_begin(0));
        dw2_scene_actor(12, id, clip, joints, 2);
        base.translation[0] = frame == 0 ? 480 : 0;
        endpoint[3][0] = frame == 3 ? 270 : 100 + 8*frame;
        joints[0].matrix[3][0] = endpoint[3][0] - base.translation[0];
        dw2_scene_resolve(12, joints, &base, 0, 0);
        unsigned n = dw2_scene_acquire(dw2_scene_ticket(id, tick));
        assert(n == sample.count);
        for (unsigned i = 0; i < n; ++i) {
            /* The caller supplies the current solution on a new slot. */
            pose[0][3][0] = endpoint[3][0];
            pose[1][3][0] = endpoint[3][0] + 6;
            assert(dw2_scene_world(id, i, pose, 2));
            float x = frame == 0 || frame == 3 ? endpoint[3][0] :
                100 + 8*(frame-1 + sample.phase[i]);
            near(pose[0][3][0], x);
            near(pose[1][3][0], x+6);
        }
        dw2_scene_release();
    }
}

/* A visible child can depend on a coordinate above the 64-bit layer
   mask. The player in the US replay uses 65 coordinates, 42 skinned
   bones and a 34-bone motion. Other officers use the full slot. */
static void officer_fields(int count, int drawn, int animated)
{
    static GsCoord joints[66], base;
    static int owner[67];
    Matrix pose[66];
    int *id = owner + count;
    base.angles[1] = -3.1415927f;
    for (int j = 0; j < count; ++j) {
        joints[j].parent = &base;
        ee_unit_matrix(joints[j].matrix);
    }
    joints[0].parent = &joints[count-1];
    joints[count-1].matrix[3][0] = 7;
    for (int frame = 0; frame < 2; ++frame) {
        ++tick;
        dw2_scene_advance(&sample, 16683);
        assert(dw2_scene_begin(0));
        dw2_scene_actor(0, id, clip, joints, count);
        dw2_scene_motion(clip, id, joints, animated-1, frame, 1);
        dw2_scene_end_motion(id);
        /* The last animated bone is overridden by a second clip. */
        joints[animated-1].translation[0] = frame + 3;
        joints[animated-1].matrix[3][0] = frame + 3;
        dw2_scene_layers();
        dw2_scene_resolve(0, joints, &base, 0, 0);
        dw2_scene_actor(1, &owner[0], clip, joints, 67);

        /* A 65-coordinate hierarchy fits, but a clip that tries to
           animate 65 bones must leave the original packet intact. */
        dw2_scene_actor(2, &owner[1], clip, joints, count);
        dw2_scene_motion(clip, &owner[1], joints, 64, -2, 1);
        dw2_scene_end_motion(&owner[1]);
        dw2_scene_layers();
        dw2_scene_resolve(2, joints, &base, 0, 0);

        unsigned n = dw2_scene_acquire(dw2_scene_ticket(id, tick));
        assert(n == sample.count);
        dw2_scene_pose retained = dw2_scene_find_pose(&owner[1], drawn);
        assert(retained.phases == n && !retained.rows);
        pose[0][3][0] = 123;
        assert(dw2_scene_sample(&retained, n-1, pose));
        near(pose[0][3][0], 123);
        for (unsigned i = 0; i < n; ++i) {
            assert(!dw2_scene_world(&owner[0], i, pose, 1));
            assert(!dw2_scene_world(id, i, pose, count + 1));
            assert(dw2_scene_world(id, i, pose, drawn));
            if (frame) {
                near(pose[0][3][0], 7 + sample.phase[i]*sample.phase[i]);
                near(pose[animated-1][3][0], 4);
            }
        }
        dw2_scene_release();
        assert(!dw2_scene_find_pose(id, drawn).phases);
    }
}

/* Resolve more actors than either worker ring or a scene page can
   hold. Mutate the original skeleton immediately after each enqueue. */
static void crowded_fields(void)
{
    /* An odd total leaves partial batches on both worker queues. */
    enum { N = 523, JOINTS = 12 };
    static int owners[N];
    static GsCoord joints[JOINTS], base;
    Matrix pose[JOINTS];
    base.angles[1] = -3.1415927f;
    for (int j = 0; j < JOINTS; ++j) {
        ee_unit_matrix(joints[j].matrix);
        joints[j].parent = j ? &joints[j-1] : &base;
    }
    for (int frame = 0; frame < 12; ++frame) {
        ++tick;
        assert(dw2_scene_begin(0));
        for (int i = 0; i < N; ++i)
            dw2_scene_actor(i, owners+i, clip, joints, JOINTS);
        for (int i = 0; i < N; ++i) {
            base.translation[0] = 4*frame;
            joints[0].matrix[3][1] = i;
            dw2_scene_resolve(i, joints, &base, 0, 0);
            joints[0].matrix[3][1] = -999;
        }
        unsigned tag = dw2_scene_ticket(owners, tick);
        unsigned n = dw2_scene_acquire(tag);
        assert(n >= 4 && n <= 5);
        if (frame) for (int i = 0; i < N; ++i) {
            for (unsigned k = 0; k < n; ++k) {
                assert(dw2_scene_world(owners+i, k, pose, JOINTS));
                near(pose[JOINTS-1][3][1], i);
                assert(pose[0][3][0] >= 4*(frame-1) && pose[0][3][0] <= 4*frame);
            }
        }
        dw2_scene_release();
    }
}

int main(void)
{
    unsigned tag, count, i;
    float keys[] = { 4, 0, 16, 0, 0 }; /* x = frame squared */
    cadence(16683, 50049);
    cadence(20000, 60000);
    clip[0] = 1;
    clip[2] = (3 << 8) | (5 << 13) | (1 << 18);
    memcpy(clip + 3, keys, sizeof keys);
    model.bones = (MotionBone *)bones;
    model.scale = 1;
    root.angles[1] = -3.1415927f;
    bones[0].parent = &bones[1]; /* intentionally unordered */
    bones[1].parent = &root;
    bones[1].translation[0] = 3;
    bones[0].workm[0] = final[0];
    bones[1].workm[0] = final[1];
    ee_unit_matrix(GsVWMATRIX);
    GsWSMATRIX[0][0] = 400;
    GsWSMATRIX[1][1] = 200;
    GsWSMATRIX[2][3] = 1;
    GsWCMATRIX2[0][0] = 0.5f;
    assert(!dw2_scene_begin(0));
    near(stage_bounds(427, 0, 0).width, 428);
    assert(dw2_scene_prior_field(tick, 0, 0) == 0);
    dw2_scene_enabled = 1;
    assert(!field(0, 0)); /* establish the clip and camera */
    tag = field(1, 0);
    assert(dw2_scene_recent(tick) && dw2_scene_recent(tick + 1));
    assert(!dw2_scene_recent(tick + 2));
    /* An arbitrarily late display clock cannot change the field that
       the old callback's loop would have accepted. */
    for (unsigned int parity = 0; parity < 2; ++parity) {
        assert(dw2_scene_prior_field(tick, 0, parity) == 1);
        assert(dw2_scene_prior_field(tick + 1, ~0u, parity) == 0);
        assert(dw2_scene_prior_field(tick + 2, 1, parity) == (int)parity);
        dw2_scene_enabled = 0;
        assert(dw2_scene_prior_field(tick, 0, parity) == (int)parity);
        dw2_scene_enabled = 1;
    }
    assert(tag && !dw2_scene_ticket(&model, tick+2));
    count = dw2_scene_acquire(tag);
    assert(count == 4);
    assert(!dw2_scene_acquire(tag));
    assert(!dw2_scene_world(&model, count, out, 2));
    assert(!dw2_scene_world(&root, 0, out, 1));
    assert(!dw2_scene_world(&model, 0, out, 3));
    for (i = 0; i < count; ++i) check_sample(i, sample.phase[i] * sample.phase[i]);
    dw2_scene_release();
    tag = field(-2, 0);
    assert(dw2_scene_acquire(tag) == 4);
    for (i = 0; i < 4; ++i) check_sample(i, 1 + 4 * sample.phase[i]);
    dw2_scene_release();
    tag = field(-2, 1);
    assert(dw2_scene_acquire(tag) == 4);
    for (i = 0; i < 4; ++i) check_sample(i, 23);
    /* Keep a read in flight through a full ring. The producer must yield
       the occupied entry without invalidating the active reader. */
    for (i = 0; i < 4; ++i) assert(field(-2, 0));
    ++tick;
    assert(!dw2_scene_begin(0));
    assert(!dw2_scene_ticket(&model, tick));
    assert(!dw2_scene_recent(tick));
    assert(dw2_scene_prior_field(tick, 1, 1) == 1);
    assert(dw2_scene_world(&model, 0, out, 2));
    near(out[0][3][0] - out[1][3][0], 23);
    dw2_scene_release();
    assert(!dw2_scene_begin(4));
    sample.remainder = 0; /* mirror the timer reset on leaving battle */
    assert(!field(0, 0));
    GameView.v50.f[1] = 5000;
    assert(!field(1, 0)); /* camera position discontinuity */
    /* A sudden turn into bow view leaves the actors in motion. Every
       phase uses the new camera with no intermediate terrain rotation. */
    GameView.v60.f[1] = 2.913f;
    tag = field(1, 0);
    count = dw2_scene_acquire(tag);
    assert(count == 4);
    for (i = 0; i < count; ++i) {
        Matrix camera, identity;
        ee_unit_matrix(identity);
        dw2_scene_camera(i, camera);
        assert(!memcmp(camera, identity, sizeof camera));
        assert(!dw2_scene_stage(i));
        assert(dw2_scene_world(&model, i, out, 2));
        near(out[1][3][0], 8 * (tick - 2 + sample.phase[i]) + 3);
    }
    dw2_scene_release();
    GameView.v60.f[1] = 0;
    for (i = 0; i < 5; ++i) field(1, 0);
    assert(!dw2_scene_acquire(tag));
    /* Begin with a fresh camera and cadence after the cut checks. */
    assert(!dw2_scene_begin(4));
    sample.remainder = 0;
    assert(!field(0, 0));
    rebased_fields();
    officer_fields(65, 42, 34);
    officer_fields(66, 43, 34);
    officer_fields(66, 64, 64);
    crowded_fields();
    puts("native scene: officer hierarchies, crowded snapshots, cadence, source keys, transition, override, camera, cut and slot reuse passed");
    return 0;
}
