#include "ee_macros.h"
#include "036_collisionf.h"

int CollisionDetectUnitLine(const float *start, const float *end, int mode)
{
    CVec4 delta, direction, step, up;
    int result = 0, i, count, x, z, lastx, lastz, hit;
    float px, pz;
    void **blocks, *block;

    if (!(start[0] > 0.0f && start[0] < 80000.0f && start[2] > 0.0f && start[2] < 80000.0f
          && end[0] > 0.0f && end[0] < 80000.0f && end[2] > 0.0f && end[2] < 80000.0f))
        return 0;
    ee_vsub_xyzw(delta, end, start);
    delta[1] = 0.0f;
    count = fptosi(((ee_vu0_sqrt(delta[0] * delta[0] + delta[2] * delta[2])) / (500.0f)) + 1.0f);
    lastz = 80;
    lastx = 80;
    sceVu0DivVector(step, delta, (float)count);
    if (count > 10)
        count = 10;
    sceVu0Normalize(direction, delta);
    up[1] = 1.0f;
    up[0] = 0.0f;
    sceVu0OuterProduct((CVector *)normalUL.v, (CVector *)direction, (CVector *)up);
    normalUL.v[1] = 0.0f;
    sceVu0Normalize(normalUL.v, normalUL.v);
    normalUL.v[3] = -ee_vdot3(&normalUL, start);
    px = start[0];
    pz = start[2];
    for (i = 0; i <= count; i++) {
        x = fptosi((((float)fptosi(px)) / (1000.0f)));
        z = fptosi((((float)fptosi(pz)) / (1000.0f)));
        if (lastx != x || lastz != z) {
            int cx = x / 5, ox = x % 5, cz = z / 5, oz;
            if ((unsigned int)x >= 80 || z < 0 || z >= 80)
                return 0;
            lastx = x;
            lastz = z;
            blocks = (&fieldObj[0][0] + cx + cz * 16)->uline;
            if (blocks) {
                oz = z % 5;
                block = *(void **)((char *)blocks + ((oz * 5 + ox) << 2));
            }
            if (blocks && block) {
                hit = DetectULineBlock(start, end, direction, ox, oz, block);
                if (hit) {
                    result |= hit;
                    if (hit & 2)
                        return result;
                    if (mode == 0 && (hit & 4))
                        return result;
                }
            }
        }
        px += step[0];
        pz += step[2];
    }
    return result;
}
