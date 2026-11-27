#include "004_view.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define CV_STEP 0.01f
#define CV_SHIFT_DIST 375.0f
#define CV_SHIFT_RATE 0.18450184f
#define CV_SPIN_FRAMES 33
#define CV_HALF_SEC 25.0f
#else
#define CV_STEP 0.008333334f
#define CV_SHIFT_DIST 450.0f
#define CV_SHIFT_RATE 0.15384616f
#define CV_SPIN_FRAMES 40
#define CV_HALF_SEC 30.0f
#endif

extern void LevelContOfView(View *view, VuVector target, float off, float range);
extern void GuideOfView(View *view);
extern void CheckColliOfView(View *view);
extern void RangeOfView_Target(View *view, VuVector target);
extern int ShiftOfView(VuVector target, VuVector dir, float pitch, float height, float dist, float rate);

/* Circle the view around the target (same body as in ShiftOfView). */
static __inline__ void circle_of_view_target(View *view, VuVector target, float ang)
{
    VuVector v;
    VuVector normal;
    VuVector d;
    int ground;
    int *groundp;
    float r = view->fac;
    float y, dist, dx;

    ee_copy16(v, &view->zd);
    sceVu0Normalize(v, v);
    ang += ee_vu0_atan2(v[0], v[2]) - 3.1415927f;
    v[0] = ee_vu0_sin(ang) * r;
    v[1] = 0.0f;
    v[2] = ee_vu0_cos(ang) * r;
    y = view->pos.v.y;
    v[3] = 0.0f;
    /* FAKEMATCH: the no-clobber vadd variant (MATCH-only rule in ee_macros.h); the original shows no clobber effect: in the inline copies
       reload_cse drops this pos.y store and flow2 its load (CircleOfView_Target keeps both). */
    ee_vadd_xyzw_nomem(&view->pos, target, v);
    view->pos.v.y = y;
    groundp = &ground;
    ground = 1;
    y = get_height2(view->pos.f, normal, &groundp, 1) - 30.0f;
    if (y < view->pos.v.y)
        view->pos.v.y = y;
    ee_vsub_xyzw(d, &view->at, &view->pos);
    dx = d[0];
    y = d[2];
    dist = ee_vu0_sqrt(dx * dx + y * y);
    view->rot.v.x = -ee_vu0_atan2(d[1], dist);
    view->rot.v.y = ee_vu0_atan2(dx, y);
    if (view->mode == 1)
        PushOfViewData();
}

/* Body of ColliCheckTransparent, expanded inline. */
static __inline__ int colli_check_transparent(VuVector from, VuVector to, VuVector pos, VuVector normal)
{
    VuVector hit0, hit1, norm0, norm1;
    float dist;
    int found;
    ColliObj *obj;

    found = CollisionDetectFobjCamera(hit0, norm0, from, to);
    obj = CollisionDetectCobjCameraTrans(hit1, norm1, from, to, &dist);
    if (obj) {
        if (obj->flags & 0x20)
            obj = 0;
        else if (obj->model && !(obj->flags & 4))
            obj = 0;
    }
    if (found && obj) {
        if (DistVector3D(from, hit0) < DistVector3D(from, hit1)) {
            ee_copy16(pos, hit0);
            ee_copy16(normal, norm0);
        } else {
            ee_copy16(pos, hit1);
            ee_copy16(normal, norm1);
        }
    } else if (obj) {
        found = 1;
        ee_copy16(pos, hit1);
        ee_copy16(normal, norm1);
    } else if (found) {
        ee_copy16(pos, hit0);
        ee_copy16(normal, norm0);
    }
    return found;
}

/* Camera axes and world->view matrix from the view angles. */
static __inline__ void view_camera_matrix(View *view)
{
    static VuVector zd = { 0.0f, 0.0f, 1.0f, 0.0f };
    static VuVector yd = { 0.0f, 1.0f, 0.0f, 0.0f };
    VuMatrix m;

    ee_unit_matrix(m);
    ee_vu0_rot_matrix_z(m, m, view->rot.v.z);
    ee_vu0_rot_matrix_x(m, m, view->rot.v.x);
    ee_vu0_rot_matrix_y(m, m, view->rot.v.y);
    sceVu0ApplyMatrix(view->zd.f, m, zd);
    sceVu0ApplyMatrix(view->up.f, m, yd);
    sceVu0CameraMatrix(GsWVMATRIX, view->pos.f, view->zd.f, view->up.f);
}

/* Angle difference reduced into [-pi, pi]. */
static __inline__ float norm_angle(float a)
{
    if (ee_fabs_mask(a) > 6.2831855f)
        a -= (int)((a) / (6.2831855f)) * 6.2831855f;
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

/* Offset of length dist behind the direction angle t (start of MoveRearOfTarget's tail). */
static __inline__ float *rear_offset(float *v, float t, float dist)
{
    v[0] = ee_vu0_sin(t);
    v[1] = 0.0f;
    v[2] = ee_vu0_cos(t);
    v[3] = 0.0f;
    sceVu0ScaleVector(v, v, -dist);
    return v;
}

/* Body of MoveRearOfTarget, expanded at the call site (the original keeps one copy of its
   vector add per call; only the trailing sin/cos tail is shared). */
#define MOVE_REAR_OF_TARGET(view, target, dir, ang, dist, rate) { \
    VuVector d_; \
    VuVector v_; \
    float dist_ = (dist), rate_ = (rate); \
    float cur_, r_, base_, a_, y_, t_, u_; \
    if (!ViewDebFlag && !(view)->mode) { \
        cur_ = ee_vu0_dist2d(target, &(view)->pos); \
        r_ = (dist_ - cur_) * rate_ + cur_; \
        ee_vsub_xyzw(d_, &(view)->pos, target); \
        base_ = ee_vu0_atan2(d_[0], d_[2]); \
        a_ = norm_angle((ang) - base_ - 3.1415927f); \
        if (!(ee_fabs_mask(a_) < 0.06283186f)) { \
            t_ = (dir)[1]; \
            rear_offset(v_, t_, dist_); \
            EE_VADD_XYZW(v_, target, v_); \
            u_ = a_ * rate_ + base_; \
            y_ = (view)->pos.v.y; \
            (view)->pos.v.x = ee_vu0_sin(u_) * r_ + (target)[0]; \
            (view)->pos.v.z = ee_vu0_cos(u_) * r_ + (target)[2]; \
            (view)->pos.v.y = y_ + (y_ - y_) * rate_; \
        } \
    } }

/* Target inside the horizontal view cone. */
static __inline__ int view_in_xz(View *view, VuVector target)
{
    VuVector d, t;

    ee_copy16(t, target);
    ee_vsub_xyzw(d, t, &view->pos);
    sceVu0ApplyMatrix(d, GsWVMATRIX, d);
    sceVu0Normalize(d, d);
    if (ee_fabs_mask(d[0]) > MAX_XZANG)
        return 0;
    return 1;
}

/* Target inside the vertical view cone. */
static __inline__ int view_in_yz(View *view, VuVector target)
{
    VuVector d;

    ee_vsub_xyzw(d, target, &view->pos);
    sceVu0ApplyMatrix(d, GsWVMATRIX, d);
    sceVu0Normalize(d, d);
    if (ee_fabs_mask(d[1]) > MAX_YZANG)
        return 0;
    return 1;
}

static __inline__ void vu0_add_vector(float *out, float *left, float *right)
{
    EE_VADD_XYZW(out, left, right);
}

/* Keep the view between near and far of the target in the xz plane, height unchanged. The original
   keeps two copies of this tail (0x2058c8 and 0x205978), so each range gets its own helper and the near
   one adds through vu0_add_vector (other asm line); with one shared helper the tails are cross-jumped. */
static __inline__ void clamp_view_far(View *view, VuVector target, float range)
{
    VuVector v;
    float y = view->pos.v.y;
    ee_vsub_xyzw(v, &view->pos, target);
    v[1] = 0.0f;
    sceVu0Normalize(v, v);
    sceVu0ScaleVector(v, v, range);
    ee_vadd_xyzw(&view->pos, target, v);
    view->pos.v.y = y;
}

static __inline__ void clamp_view_near(View *view, VuVector target, float range)
{
    VuVector v;
    float y = view->pos.v.y;
    ee_vsub_xyzw(v, &view->pos, target);
    v[1] = 0.0f;
    sceVu0Normalize(v, v);
    sceVu0ScaleVector(v, v, range);
    vu0_add_vector(view->pos.f, target, v);
    view->pos.v.y = y;
}

void ChaseOfView(VuVector target, VuVector dir, float off, float near, float far, float speed)
{
    View *view = &GameView;
    float *prev;
    VuVector hit;
    VuVector n0;
    VuVector n1;
    VuVector d;
    float dist, dot;
    int c0, c1, found;

    view->ia0 = 0;
    if (ViewDebFlag)
        return;
    if (view->mode) {
        if (gGameMode & 0x400) {
            if (view->fac != 0.0f)
                circle_of_view_target(view, target, view->fb0);
            if (ColliSetTransparent(view, target, view->pos.f, hit, n1, 1)) {
                view->fb0 *= -0.5f;
                ee_copy16(&view->pos, &view->v50);
            }
            view_atp2rt(view);
            if ((unsigned int)view->mode < CV_SPIN_FRAMES)
                view->fb0 *= 0.9f;
        } else {
            if (view->fac != 0.0f)
                circle_of_view_target(view, target, view->fb0);
            ee_copy16(&view->at, target);
            if (ColliSetTransparent(view, target, view->pos.f, hit, n1, 1)) {
                view->fb0 *= -0.5f;
                ee_copy16(&view->pos, &view->v50);
            }
            view_atp2rt(view);
        }
        ee_copy16(&view->at, target);
        return;
    }
    {
        float near_prev = ee_vu0_dist3d(&view->v70, target);

        prev = GameView.v70.f;
        if (near_prev < 1.0f)
            ee_copy16(target, prev);
    }
    LevelContOfView(view, target, off, near);
    dist = ee_vu0_dist2d(target, prev);
    ee_vsub_xyzw(d, target, prev);
    sceVu0Normalize(d, d);
    dot = ee_vdot3(d, &view->zd);
    if (dist > 1.5f && (dist < speed - 1.0f || dot > 0.3f)
        && !(view_in_xz(view, target) && view_in_yz(view, target))) {
        if (dot > -0.85f) {
            VuVector v;

            float ang;

            ee_copy16(v, dir);
            v[1] = ang = ee_vu0_atan2(d[0], d[2]);
            MOVE_REAR_OF_TARGET(view, target, v, ang, (near + far) * 0.5f, CV_STEP)
        } else
            MOVE_REAR_OF_TARGET(view, target, dir, dir[1], (near + far) * 0.5f, CV_STEP)
    }
    if (ee_vu0_dist2d(&view->pos, target) > far) {
        clamp_view_far(view, target, far);
    } else if (ee_vu0_dist2d(&view->pos, target) < near) {
        clamp_view_near(view, target, near);
    }
    found = 0;
    GuideOfView(view);
    c0 = ColliSetTransparent(view, target, view->pos.f, hit, n0, 0);
    c1 = ColliSetTransparent(view, view->pos.f, target, hit, n1, 0);
    if (c0 && c1) {
        if (ee_fabs_mask(ee_vdot3(n0, n1)) > 0.99f)
            found = colli_check_transparent(target, view->pos.f, hit, n0);
        else {
            VuVector v;
            VuVector w;
            float a0, a, b;

            a0 = ee_vu0_atan2(n0[0], n0[2]);
            a = norm_angle(a0 - ee_vu0_atan2(n1[0], n1[2]));
            ee_vsub_xyzw(w, target, prev);
            b = ee_fabs_mask(norm_angle(a0 - ee_vu0_atan2(w[0], w[2])));
            ee_copy16(v, dir);
            if (a < 0.0f)
                v[1] = a0 - 1.5707964f;
            else
                v[1] = a0 + 1.5707964f;
            if (b < 1.5f)
                b = 0.35f;
            if (speed < 15.0f)
                MOVE_REAR_OF_TARGET(view, target, v, v[1], (near + far) * 0.5f, ((b) / (CV_HALF_SEC)))
            else
                MOVE_REAR_OF_TARGET(view, target, v, v[1], (near + far) * 0.5f, ((b) / (CV_HALF_SEC)))
            ee_copy16(&view->v80, v);
            view->f90 = b;
            view->i9c = 10;
            if (ee_fabs_mask(n0[1] - n1[1]) > 0.1f) {
                VuVector t;
                VuVector u;

                ee_copy16(t, target);
                ee_copy16(u, dir);
                ShiftOfView(t, u, -8.0f, -70.0f, CV_SHIFT_DIST, CV_SHIFT_RATE);
            }
            view_camera_matrix(view);
            RangeOfView_Target(view, target);
        }
    } else if (view->i9c) {
        if (speed < 15.0f) {
            float *dv = view->v80.f;

            MOVE_REAR_OF_TARGET(view, target, dv, dv[1], (near + far) * 0.5f, ((view->f90) / (CV_HALF_SEC)))
        } else {
            float *dv = view->v80.f;

            MOVE_REAR_OF_TARGET(view, target, dv, dv[1], (near + far) * 0.5f, ((view->f90) / (CV_HALF_SEC)))
        }
    } else if (c0)
        found = colli_check_transparent(target, view->pos.f, hit, n0);
    dist = near;
    if (found) {
        dist = ee_vu0_dist2d(hit, target);
        if (dist < near)
            hit[1] -= (near - dist) * 0.35f;
        else
            hit[1] = view->pos.v.y;
        ee_copy16(&view->pos, hit);
    }
    CheckColliOfView(view);
    view_camera_matrix(view);
    if (dist < 50.0f)
        target[1] += -120.0f;
    else if (dist < near)
        target[1] += -120.0f - ((-120.0f) / (near - 50.0f)) * (dist - 50.0f);
    RangeOfView_Target(view, target);
    dist = ee_vu0_dist2d(&view->pos, target);
    {
        float t = 0.0f;

        if (dist < 500.0f)
            t = ((500.0f - dist) / (500.0f)) * 25.0f;
        view->fov = t + 41.539f;
    }
    ee_copy16(prev, target);
}
