#include "004_view.h"

extern void RangeOfView_TargetYZ(View *view, VuVector target);
extern void CheckColliOfView(View *view);

/* Body of CircleOfView_Target, expanded inline. */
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
    /* FAKEMATCH: the no-clobber vadd variant (MATCH-only rule in ee_macros.h): in the inline copies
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
static __inline__ int colli_check_transparent(VuVector from, VuVector to, VuVector pos, VuVector normal,
                                              int need_model)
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
        else if (need_model) {
            if (obj->model && !(obj->flags & 4))
                obj = 0;
        } else if (dist < 465.0f)
            obj = 0;
    }
    if (found && obj) {
        float field_dist = DistVector3D(from, hit0);
        float object_dist = DistVector3D(from, hit1);

        if (field_dist < object_dist) {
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
static VuVector zd = { 0.0f, 0.0f, 1.0f, 0.0f };
static VuVector yd = { 0.0f, 1.0f, 0.0f, 0.0f };

#define FINISH_VIEW_MATRIX(view, matrix) { \
    sceVu0ApplyMatrix((view)->zd.f, (matrix), zd); \
    sceVu0ApplyMatrix((view)->up.f, (matrix), yd); \
    sceVu0CameraMatrix(GsWVMATRIX, (view)->pos.f, (view)->zd.f, (view)->up.f); \
}

static __inline__ void view_camera_matrix(View *view)
{
    VuMatrix m;

    ee_unit_matrix(m);
    ee_vu0_rot_matrix_z(m, m, view->rot.v.z);
    ee_vu0_rot_matrix_x(m, m, view->rot.v.x);
    ee_vu0_rot_matrix_y(m, m, view->rot.v.y);
    FINISH_VIEW_MATRIX(view, m)
}

/* Rotation from position -> look-at; stores the yaw, returns the pitch. */
static __inline__ float view_atp2rt_pitch(View *view)
{
    VuVector d;
    float dx, dz, dist, rx;

    ee_vsub_xyzw(d, &view->at, &view->pos);
    dx = d[0];
    dz = d[2];
    dist = ee_vu0_sqrt(dx * dx + dz * dz);
    rx = -ee_vu0_atan2(d[1], dist);
    view->rot.v.y = ee_vu0_atan2(dx, dz);
    return rx;
}

int ShiftOfView(VuVector target, VuVector dir, float pitch, float height, float dist, float rate)
{
    View *view = &GameView;
    VuVector d;
    VuVector v;
    VuVector hit;
    VuVector normal;
    float h, cur, r, base, a, b, ny, hoff, t;
    int ret;
    int hitf;

    view->i9c = 0;
    view->ia0 = 0;
    if (ViewDebFlag)
        return 0;
    if (view->mode) {
        if (view->fac != 0.0f)
            circle_of_view_target(view, target, view->fb0);
        ee_copy16(&view->at, target);
        if (ColliSetTransparent(view, target, view->pos.f, hit, normal, 1)) {
            view->fb0 *= -0.5f;
            ee_copy16(&view->pos, &view->v50);
        }
        view_atp2rt(view);
        ee_copy16(&view->at, target);
        return 0;
    }
    ret = 0;
    h = ee_vu0_dist2d(target, &view->pos);
    r = (dist - h) * rate + h;
    ee_vsub_xyzw(d, &view->pos, target);
    base = ee_vu0_atan2(d[0], d[2]);
    a = dir[1] - base - 3.1415927f;
    if (ee_fabs_mask(a) > 6.2831855f)
        a -= (int)((a) / (6.2831855f)) * 6.2831855f;
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    b = a;
    if (ee_fabs_mask(b) < 0.031415928f)
        ret = 1;
    {
        float t = dir[1];
        v[0] = ee_vu0_sin(t);
        v[1] = 0.0f;
        v[2] = ee_vu0_cos(t);
        v[3] = 0.0f;
    }
    sceVu0ScaleVector(v, v, -dist);
    hoff = 0.0f;
    if (height < -200.0f) {
        v[1] += 5.0f;
        hoff = -5.0f;
    }
    ee_vadd_xyzw(v, target, v);
    hitf = colli_check_transparent(target, v, hit, normal, 1);
    if (hitf) {
        h = ee_vu0_dist2d(hit, v);
        r = dist - h;
        h *= 0.25f;
        hit[1] -= h;
        ny = hit[1] + height + hoff;
    } else
        ny = height + target[1];
    b *= rate;
    {
        float angle = b + base;
        view->pos.v.x = ee_vu0_sin(angle) * r + target[0];
        view->pos.v.z = ee_vu0_cos(angle) * r + target[2];
    }
    view->pos.v.y += (ny - view->pos.v.y) * rate;
    hitf = ColliSetTransparent(view, target, view->pos.f, hit, normal, 1);
    if (hitf) {
        hit[1] -= ee_vu0_dist2d(hit, &view->pos);
        ee_copy16(&view->pos, hit);
    }
    {
        float rx = view_atp2rt_pitch(view);

        pitch *= 0.017453292f;
        ee_vsub_xyzw(d, target, &view->pos);
        view->rot.v.x = rx + (pitch - rx) * rate;
    }
    t = ee_vu0_atan2(d[0], d[2]);
    if (t > 3.1415927f)
        t -= 6.2831855f;
    else if (t < -3.1415927f)
        t += 6.2831855f;
    view->rot.v.y = t;
    view_rt2atp(view);
    view_camera_matrix(view);
    CheckColliOfView(view);
    if (hoff != 0.0f) {
        if (ee_vu0_dist3d(target, &view->pos) < 400.0f)
            view->pos.v.y = view->v50.v.y - 1.0f;
        {
            VuMatrix m;
            float dz, distance, pitch_angle;

            ee_vsub_xyzw(m[0], &view->at, &view->pos);
            cur = m[0][0];
            dz = m[0][2];
            distance = ee_vu0_sqrt(cur * cur + dz * dz);
            pitch_angle = -ee_vu0_atan2(m[0][1], distance);
            view->rot.v.x = pitch_angle;
            cur = ee_vu0_atan2(cur, dz);
            view->rot.v.y = cur;
            ee_unit_matrix(m);
            ee_vu0_rot_matrix_z(m, m, view->rot.v.z);
            ee_vu0_rot_matrix_x(m, m, pitch_angle);
            ee_vu0_rot_matrix_y(m, m, cur);
            FINISH_VIEW_MATRIX(view, m)
        }
    }
    if (r < 80.0f)
        target[1] += -100.0f;
    else if (r < dist)
        target[1] += -100.0f - ((-100.0f) / (dist - 80.0f)) * (r - 80.0f);
    RangeOfView_TargetYZ(view, target);
    cur = ee_vu0_dist2d(&view->pos, target);
    t = 0.0f;
    if (cur < 500.0f)
        t = ((500.0f - cur) / (500.0f)) * 25.0f;
    view->fov = t + 41.539f;
    ee_copy16(&view->v70, target);
    return ret;
}
