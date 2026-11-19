/* collisionf.c: polygon-plane collision with radius and open endpoint handling. */
#include "ee_macros.h"
#include "036_collisionf.h"

extern float acosf(float value);

static __inline__ int CrossPoint(CVector *result, const CVector *start,
                                 const CVector *direction, const float *normal,
                                 float distance)
{
    CVector offset;
    float dot = ee_vdot3(direction, normal);
    if (dot < 0.0f) {
        sceVu0ScaleVector(&offset, direction, -distance / dot);
        ee_vadd_xyzw(result, &offset, start);
        return 1;
    }
    return 0;
}

int CalcPolyVert(float *position, float *normal, const float *from, const float *to,
                 const float *direction, const void *plane_data, const void *vertices,
                 int count, int open)
{
    CVector cross, minimum, maximum, projection, radial, shifted_from, shifted_to;
    CVector outward[2], delta, expanded[2], edge[3], relative[3], face;
    const float *plane = plane_data;
    const CVector *vertex = (const CVector *)vertices;
    int i, j;
    float radius = 50.0f;
    float end_distance, dot, offset, from_dot, start_dot, distance;

    if (collAttr & 4)
        radius = 100.0f;
    ee_vscale_xyz(&radial, plane, -radius);
    ee_vadd_xyzw(&shifted_to, to, &radial);
    dot = ee_vdot3(&shifted_to, plane);
    offset = plane[3];
    end_distance = dot + offset;
    from_dot = ee_vdot3(from, plane);
    distance = from_dot + offset;
    if (!(distance >= 0.0f && end_distance <= 0.0f))
        return 0;
    ee_vadd_xyzw(&shifted_from, from, &radial);
    start_dot = ee_vdot3(&shifted_from, plane);
    distance = start_dot + offset;
    if (!CrossPoint(&cross, &shifted_from, (const CVector *)direction, plane, distance))
        return 0;
    ee_copy16(&minimum, vertex);
    ee_copy16(&maximum, vertex);
    for (i = 0; i < 3; i++) {
        for (j = 1; j < count; j++) {
            if (minimum.v[i] > vertex[j].v[i])
                minimum.v[i] = vertex[j].v[i];
            if (maximum.v[i] < vertex[j].v[i])
                maximum.v[i] = vertex[j].v[i];
        }
    }
    if (count != 2 && (minimum.v[1] > cross.v[1] || maximum.v[1] < cross.v[1]))
        return 0;
    sceVu0ScaleVector(&projection, (const CVector *)plane, -end_distance);
    ee_vadd_xyzw(&cross, &projection, &shifted_to);
    if ((plane[2] == 0.0f || (minimum.v[0] <= cross.v[0] && cross.v[0] <= maximum.v[0]))
        && (plane[0] == 0.0f || (minimum.v[2] <= cross.v[2] && cross.v[2] <= maximum.v[2]))) {
        ee_copy16(normal, plane);
        ee_vscale_xyz(&radial, plane, radius);
        ee_vadd_xyzw(position, &cross, &radial);
        if (count == 3) {
            for (i = 0; i < 2; i++) {
                ee_vsub_xyzw(&edge[i], &vertex[i + 1], &vertex[i]);
                ee_vsub_xyzw(&relative[i], &vertex[i], &cross);
            }
            ee_vsub_xyzw(&edge[2], &vertex[0], &vertex[2]);
            ee_vsub_xyzw(&relative[2], &vertex[2], &cross);
            for (i = 0; i < 3; i++) {
                sceVu0OuterProduct(&face, &relative[i], &edge[i]);
                sceVu0Normalize(face.v, face.v);
                if (ee_vdot3(&face, plane) < 0.0f)
                    return 0;
            }
        }
        return 1;
    }
    if (open) {
        ee_vsub_xyzw(&outward[0], &vertex[0], &vertex[1]);
        ee_vsub_xyzw(&outward[1], &vertex[1], &vertex[0]);
        for (i = 0; i < 2; i++) {
            outward[i].v[1] = 0.0f;
            sceVu0Normalize(outward[i].v, outward[i].v);
            ee_vscale_xyz(&outward[i], &outward[i], radius);
            ee_vadd_xyzw(&expanded[i], &vertex[i], &outward[i]);
        }
        {
            float normal_z = plane[2];
            for (j = 0; j < 2; j++) {
                ee_copy16(&minimum, &vertex[j]);
                ee_copy16(&maximum, &vertex[j]);
                for (i = 0; i < 3; i++) {
                    if (minimum.v[i] > expanded[j].v[i])
                        minimum.v[i] = expanded[j].v[i];
                    if (maximum.v[i] < expanded[j].v[i])
                        maximum.v[i] = expanded[j].v[i];
                }
                if ((normal_z == 0.0f || (minimum.v[0] <= cross.v[0] && cross.v[0] <= maximum.v[0]))
                    && (plane[0] == 0.0f || (minimum.v[2] <= cross.v[2] && cross.v[2] <= maximum.v[2]))) {
                    float distance;
                    ee_vsub_xyzw(&delta, &vertex[j], to);
                    delta.v[1] = 0.0f;
                    distance = ee_vu0_sqrt(ee_vdot3(&delta, &delta));
                    if (radius < distance && ee_vdot3(to, plane) + plane[3] > 0.0f)
                        return 0;
                    ee_copy16(normal, plane);
                    ee_vsub_xyzw(&delta, &vertex[j], &cross);
                    delta.v[1] = 0.0f;
                    distance = ee_vu0_sqrt(ee_vdot3(&delta, &delta));
                    ee_vscale_xyz(&radial, plane, radius * ee_vu0_sin(acosf(distance / radius)));
                    ee_vadd_xyzw(position, &cross, &radial);
                    if (j == 0)
                        return 2;
                    return 3;
                }
            }
        }
    }
    return 0;
}
