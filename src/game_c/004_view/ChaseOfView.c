#include "004_view.h"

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
    float y, dist, dx, dz;

    ee_copy16(v, &view->zd);
    sceVu0Normalize(v, v);
    ang += ee_vu0_atan2(v[0], v[2]) - 3.1415927f;
    v[0] = ee_vu0_sin(ang) * r;
    v[1] = 0.0f;
    v[2] = ee_vu0_cos(ang) * r;
    v[3] = 0.0f;
    ee_vadd_xyzw(&view->pos, target, v);
    groundp = &ground;
    ground = 1;
    y = get_height2(view->pos.f, normal, &groundp, 1) - 30.0f;
    if (y < view->pos.v.y)
        view->pos.v.y = y;
    ee_vsub_xyzw(d, &view->at, &view->pos);
    dx = d[0];
    dz = d[2];
    dist = ee_vu0_sqrt(dx * dx + dz * dz);
    view->rot.v.x = -ee_vu0_atan2(d[1], dist);
    view->rot.v.y = ee_vu0_atan2(dx, dz);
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
        a -= (int)ee_div_s(a, 6.2831855f) * 6.2831855f;
    return wrap_angle(a);
}

/* Body of MoveRearOfTarget, expanded inline. */
static __inline__ void move_rear_of_target(View *view, VuVector target, VuVector dir, float dist, float rate)
{
    VuVector d;
    VuVector v;
    float cur, r, base, a, y, t, u;

    if (ViewDebFlag)
        return;
    if (view->mode)
        return;
    cur = ee_vu0_dist2d(target, &view->pos);
    r = (dist - cur) * rate + cur;
    ee_vsub_xyzw(d, &view->pos, target);
    base = ee_vu0_atan2(d[0], d[2]);
    a = dir[1] - base - 3.1415927f;
    if (ee_fabs_mask(a) > 6.2831855f)
        a -= (int)ee_div_s(a, 6.2831855f) * 6.2831855f;
    a = wrap_angle(a);
    if (ee_fabs_mask(a) < 0.06283186f)
        return;
    t = dir[1];
    v[0] = ee_vu0_sin(t);
    v[1] = 0.0f;
    v[2] = ee_vu0_cos(t);
    v[3] = 0.0f;
    sceVu0ScaleVector(v, v, -dist);
    ee_vadd_xyzw(v, target, v);
    u = a * rate + base;
    y = view->pos.v.y;
    view->pos.v.x = ee_vu0_sin(u) * r + target[0];
    view->pos.v.z = ee_vu0_cos(u) * r + target[2];
    view->pos.v.y = y + (y - y) * rate;
}

/* Target inside the horizontal view cone. */
static __inline__ int view_in_xz(View *view, VuVector target)
{
    VuVector t, d;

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

void ChaseOfView(VuVector target, VuVector dir, float off, float near, float far, float speed)
{
    View *view = &GameView;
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
            if ((unsigned int)view->mode < 40)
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
    if (ee_vu0_dist3d(&view->v70, target) < 1.0f)
        ee_copy16(target, &view->v70);
    LevelContOfView(view, target, off, near);
    dist = ee_vu0_dist2d(target, &view->v70);
    ee_vsub_xyzw(d, target, &view->v70);
    sceVu0Normalize(d, d);
    dot = ee_vdot3(d, &view->zd);
    if (dist > 1.5f && (dist < speed - 1.0f || dot > 0.3f)
        && !(view_in_xz(view, target) && view_in_yz(view, target))) {
        if (dot > -0.85f) {
            VuVector v;

            ee_copy16(v, dir);
            v[1] = ee_vu0_atan2(d[0], d[2]);
            move_rear_of_target(view, target, v, (near + far) * 0.5f, 0.008333334f);
        } else
            move_rear_of_target(view, target, dir, (near + far) * 0.5f, 0.008333334f);
    }
    if (ee_vu0_dist2d(&view->pos, target) > far) {
        VuVector v;
        float y = view->pos.v.y;

        ee_vsub_xyzw(v, &view->v70, target);
        v[1] = 0.0f;
        sceVu0Normalize(v, v);
        sceVu0ScaleVector(v, v, far);
        ee_vadd_xyzw(&view->pos, target, v);
        view->pos.v.y = y;
    } else if (ee_vu0_dist2d(&view->v70, target) < near) {
        VuVector v;
        float y = view->pos.v.y;

        ee_vsub_xyzw(v, &view->v70, target);
        v[1] = 0.0f;
        sceVu0Normalize(v, v);
        sceVu0ScaleVector(v, v, near);
        ee_vadd_xyzw(&view->pos, target, v);
        view->pos.v.y = y;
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
            ee_vsub_xyzw(w, target, &view->v70);
            b = ee_fabs_mask(norm_angle(a0 - ee_vu0_atan2(w[0], w[2])));
            ee_copy16(v, dir);
            if (a < 0.0f)
                v[1] = a0 - 1.5707964f;
            else
                v[1] = a0 + 1.5707964f;
            if (b < 1.5f)
                b = 0.35f;
            if (speed < 15.0f)
                move_rear_of_target(view, target, v, (near + far) * 0.5f, ee_div_s(b, 30.0f));
            else
                move_rear_of_target(view, target, v, (near + far) * 0.5f, ee_div_s(b, 30.0f));
            ee_copy16(&view->v80, v);
            view->f90 = b;
            view->i9c = 10;
            if (ee_fabs_mask(n0[1] - n1[1]) > 0.1f) {
                VuVector t;
                VuVector u;

                ee_copy16(t, target);
                ee_copy16(u, dir);
                ShiftOfView(t, u, -8.0f, -70.0f, 450.0f, 0.15384616f);
            }
            view_camera_matrix(view);
            RangeOfView_Target(view, target);
        }
    } else if (view->i9c) {
        if (speed < 15.0f)
            move_rear_of_target(view, target, view->v80.f, (near + far) * 0.5f, ee_div_s(view->f90, 30.0f));
        else
            move_rear_of_target(view, target, view->v80.f, (near + far) * 0.5f, ee_div_s(view->f90, 30.0f));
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
        target[1] += -120.0f - ee_div_s(-120.0f, near - 50.0f) * (dist - 50.0f);
    RangeOfView_Target(view, target);
    dist = ee_vu0_dist2d(&view->pos, target);
    {
        float t = 0.0f;

        if (dist < 500.0f)
            t = ee_div_s(500.0f - dist, 500.0f) * 25.0f;
        view->fov = t + 41.539f;
    }
    ee_copy16(&view->v70, target);
}
